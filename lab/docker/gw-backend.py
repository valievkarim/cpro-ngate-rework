#!/usr/bin/env python3
"""PoC backend implementing the REAL NGate session API (as called by the
official nginx+Lua frontend and the official ipws data plane):

  POST /ng_create_session              USER_LDAP login (-> 200 cookie | 302 extra | 401 | 200+pwd-change)
  POST /ng_create_anonymous_session    anonymous login (-> 200 cookie)
  GET  /ng_list_cln_tunnels_external   tunnel JSON for the client (Cookie auth)
  GET  /ng_list_cln_tunnels            same JSON for ipws (Cookie auth)
  POST /ng_upgrade_session             complete extra-auth (-> 200 cookie)
  GET  /ng_refresh_tunnel_session      rotate cookie (-> 200 raw new cookie)
  POST /ng_change_password             password change (-> 200)
  POST /ng_park_session                park on WS close (-> 200)
  POST /ng_abort_session               logout (-> 200)

Wire-compatible with the Lua in gate-src/ngate/ng-lua/*.lua.
GOST-native: SessionId = base64(Streebog-256(cookie)) via gostcrypto, no fallbacks.
"""
import argparse, asyncio, base64, json, ssl, sys
from urllib.parse import unquote_plus

try:
    import gostcrypto.gosthash as _gh
except ImportError:
    print("FATAL: gostcrypto is required (no fallback hash allowed).", flush=True)
    sys.exit(1)

def session_id(cookie_value: bytes) -> str:
    h = _gh.new('streebog256')
    h.update(cookie_value)
    return base64.b64encode(h.digest()).decode()

USERS = {
    "test":    {"password": "test",    "state": "ok"},
    "otpuser": {"password": "otppass", "state": "ok", "otp_pin": "1111", "otp": "222222"},
    "extra":   {"password": "test",    "state": "extra"},
    "expired": {"password": "test",    "state": "expired", "new_password": "newpass1"},
    "locked":  {"password": "test",    "state": "locked"},
}

_next_cookie = [0]
def fresh_cookie() -> str:
    import os
    _next_cookie[0] += 1
    raw = ("gw-cookie-%d-%d" % (os.getpid(), _next_cookie[0])).encode()
    h = _gh.new('streebog256'); h.update(raw)
    return base64.b64encode(h.digest(), altchars=b"-_").decode().rstrip("=")[:32]

_next_ip = [2]
SESSIONS = {}
ALLOW_ANON = [False]

def build_tunnels(host, port, client_ip, front_port=443, name="tunnel1"):
    tun = {
        "ClientAddress": client_ip,
        "Netmask": "255.255.255.0",
        "GatewayAddress": "10.10.10.1",
        "RemoteURI": (f"wss://{host}/{name}/" if int(front_port) == 443 else f"wss://{host}:{front_port}/{name}/"),
        "MTU": 1400,
        "Metric": {"Interface": {"Linux": 100}, "Route": {"Linux": 100}},
        "DNSs": ["8.8.8.8"],
        "Subnets": [{"Network": "192.168.100.0", "Netmask": "255.255.255.0"}],
        "Name": name,
        "Description": name,
    }
    return {"Version": "1", "TCPTunnels": [], "IPTunnels": [tun], "GateAddresses": []}

def parse_form(body: bytes) -> dict:
    out = {}
    for pair in body.decode("latin1").split("&"):
        if "=" in pair:
            k, v = pair.split("=", 1)
            out[unquote_plus(k)] = unquote_plus(v)
    return out

def cookie_of(headers: dict) -> str:
    for part in headers.get("cookie", "").split(";"):
        part = part.strip()
        if part.startswith("nginxauth="):
            return part.split("=", 1)[1]
    return ""

async def handle_conn(reader, writer, args):
    peer = writer.get_extra_info("peername")
    try:
        data = b""
        while b"\r\n\r\n" not in data:
            chunk = await asyncio.wait_for(reader.read(4096), timeout=15)
            if not chunk:
                return
            data += chunk
            if len(data) > 65536:
                return
        head, _, rest = data.partition(b"\r\n\r\n")
        lines = head.decode("latin1").split("\r\n")
        method, path = (lines[0].split() + ["", ""])[:2]
        headers = {}
        for ln in lines[1:]:
            if ":" in ln:
                k, v = ln.split(":", 1)
                headers[k.strip().lower()] = v.strip()
        clen = int(headers.get("content-length", "0") or "0")
        body = rest
        while len(body) < clen:
            body += await reader.read(clen - len(body))
        form = parse_form(body) if body else {}
        print(f"[be] {method} {path} user={form.get('username','')!r} keys={sorted(form)}", flush=True)

        def reply(status, rheaders, rbody=b""):
            h = f"HTTP/1.1 {status}\r\nConnection: close\r\n"
            for k, v in rheaders.items():
                h += f"{k}: {v}\r\n"
            h += f"Content-Length: {len(rbody)}\r\n\r\n"
            return h.encode() + rbody

        async def send(b: bytes):
            writer.write(b); await writer.drain()

        if path == "/ng_create_session" and method == "POST":
            u, p = form.get("username", ""), form.get("password", "")
            rec = USERS.get(u)
            if not rec or rec["password"] != p:
                await send(reply("401 Unauthorized", {"X-NG-Auth-Error-Code": "10",
                    "X-NG-Auth-Error-Msg": "bad credentials"}, b"bad credentials"))
                print(f"[be] refused user={u!r}", flush=True)
                return
            st = rec["state"]
            if st == "locked":
                await send(reply("401 Unauthorized", {"X-NG-Auth-Error-Code": "11",
                    "X-NG-Auth-Error-Msg": "account locked"}, b"locked"))
                return
            if st == "expired":
                await send(reply("200 OK", {"X-NG-Password-Change": "required"},
                                 b"password change required"))
                print(f"[be] password change required user={u!r}", flush=True)
                return
            if st == "extra":
                tmp = fresh_cookie()
                SESSIONS[tmp] = {"user": u, "authed": False, "ip": None}
                await send(reply("302 Found", {"Location": "/ng_upgrade_session",
                    "X-NG-Extra-Auth-Type": "otp", "X-NG-Extra-Auth-Message": "enter-otp"},
                    tmp.encode()))
                print(f"[be] extra-auth challenge user={u!r}", flush=True)
                return
            if "otp_pin" in rec or "otp" in rec:
                if form.get("otppin", "") != rec.get("otp_pin", "") or \
                   form.get("otp", "") != rec.get("otp", ""):
                    await send(reply("401 Unauthorized", {"X-NG-Request-OTP-PIN": "1",
                        "X-NG-Request-OTP": "1", "X-NG-Auth-Error-Code": "12",
                        "X-NG-Auth-Error-Msg": "bad otp"}, b"bad otp"))
                    return
            ck = fresh_cookie()
            ip = "10.10.10.%d" % _next_ip[0]; _next_ip[0] += 1
            SESSIONS[ck] = {"user": u, "authed": True, "ip": ip}
            await send(reply("200 OK", {}, ck.encode()))
            print(f"[be] login OK user={u!r} sid={session_id(ck.encode())} ip={ip}", flush=True)
            return

        if path == "/ng_create_anonymous_session" and method == "POST":
            if not ALLOW_ANON[0]:
                await send(reply("403 Forbidden", {}, b"anon disabled"))
                return
            ck = fresh_cookie()
            ip = "10.10.10.%d" % _next_ip[0]; _next_ip[0] += 1
            SESSIONS[ck] = {"user": "anonymous", "authed": True, "ip": ip}
            await send(reply("200 OK", {}, ck.encode()))
            print(f"[be] anonymous login OK ip={ip}", flush=True)
            return

        if path in ("/ng_list_cln_tunnels_external", "/ng_list_cln_tunnels") and method == "GET":
            ck = cookie_of(headers)
            sess = SESSIONS.get(ck)
            if not sess or not sess["authed"]:
                await send(reply("401 Unauthorized", {}, b"no session"))
                return
            cfg = build_tunnels(args.host_pub, args.port, sess["ip"], getattr(args, 'front_port', 443))
            cfg["AuthCookie"] = ck
            await send(reply("200 OK", {"Content-Type": "application/json"},
                             json.dumps(cfg).encode()))
            print(f"[be] tunnels for user={sess['user']} ip={sess['ip']}", flush=True)
            return

        if path == "/ng_upgrade_session" and method == "POST":
            ck = cookie_of(headers)
            sess = SESSIONS.get(ck)
            if not sess or sess.get("authed"):
                await send(reply("401 Unauthorized", {}, b"no pending extra-auth"))
                return
            if form.get("otp", "") == USERS.get(sess["user"], {}).get("otp_pin", "1111") or \
               form.get("otp", "") == "222222":
                sess["authed"] = True
                sess["ip"] = "10.10.10.%d" % _next_ip[0]; _next_ip[0] += 1
                await send(reply("200 OK", {}, ck.encode()))
                print(f"[be] extra-auth OK user={sess['user']} ip={sess['ip']}", flush=True)
            else:
                await send(reply("401 Unauthorized", {"X-NG-Auth-Error-Code": "13",
                    "X-NG-Auth-Error-Msg": "bad extra-auth otp"}, b"bad otp"))
            return

        if path == "/ng_refresh_tunnel_session" and method == "GET":
            ck = cookie_of(headers)
            if ck not in SESSIONS or not SESSIONS[ck]["authed"]:
                await send(reply("401 Unauthorized", {}, b"no session"))
                return
            new = fresh_cookie()
            SESSIONS[new] = SESSIONS.pop(ck)
            await send(reply("200 OK", {}, new.encode()))
            print(f"[be] refresh {SESSIONS[new]['user']} sid={session_id(new.encode())}", flush=True)
            return

        if path in ("/ng_abort_session", "/ng_tunnel_logout"):
            ck = cookie_of(headers)
            user = SESSIONS.pop(ck, {}).get("user", "?") if ck else "?"
            if method == "POST":
                ck = ck or form.get("nginxauth", "")
                user = SESSIONS.pop(ck, {}).get("user", user)
            await send(reply("200 OK", {}, b""))
            print(f"[be] logout user={user}", flush=True)
            return

        if path == "/ng_park_session":
            print("[be] park (ignored)", flush=True)
            await send(reply("200 OK", {}, b""))
            return

        if path == "/ng_change_password" and method == "POST":
            u = form.get("username", "expired")
            rec = USERS.get(u)
            if not rec or form.get("oldpassword", "") != rec["password"]:
                await send(reply("401 Unauthorized", {}, b"bad old password"))
                return
            if form.get("newpassword", "") != form.get("newpasswordconfirmation", "") or \
               len(form.get("newpassword", "")) < 4:
                await send(reply("400 Bad Request", {}, b"bad new password"))
                return
            rec["password"] = form["newpassword"]
            if rec["state"] == "expired":
                rec["state"] = "ok"
            await send(reply("200 OK", {}, b"password changed"))
            print(f"[be] password changed user={u!r}", flush=True)
            return

        await send(reply("404 Not Found", {}, b"gw-backend"))
    except Exception as e:
        print(f"[be-err] {e}", flush=True)
    finally:
        try:
            writer.close()
        except Exception:
            pass

async def amain():
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--host-pub", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=8080)
    ap.add_argument("--front-port", type=int, default=443)
    ap.add_argument("--allow-anon", action="store_true")
    ap.add_argument("--plain", action="store_true", help="plain HTTP (behind TLS terminator)")
    ap.add_argument("--cert", default=None)
    ap.add_argument("--key", default=None)
    args = ap.parse_args()
    ALLOW_ANON[0] = args.allow_anon
    ssl_ctx = None
    srv = await asyncio.start_server(lambda r, w: handle_conn(r, w, args),
                                     args.host, args.port, ssl=ssl_ctx)
    print(f"[up] gw-backend (official-API) on {args.host}:{args.port} allow_anon={args.allow_anon}", flush=True)
    async with srv:
        await srv.serve_forever()

if __name__ == "__main__":
    asyncio.run(amain())
