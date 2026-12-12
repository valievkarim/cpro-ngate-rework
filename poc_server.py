#!/usr/bin/env python3
"""NGate POC gateway server (Python stdlib + gostcrypto for SessionId).

Implements the observable wire behavior of the real gateway
(gate-src/ngate/ng-lua/*.lua + backend session API):
  POST /ng_login_and_cln_tunnels        -> cookie + tunnel JSON (or 302 extra-auth)
  POST /ng_extra_auth_and_cln_tunnels   -> completes extra-auth login
  GET  /ng_refresh_tunnel_session       -> new cookie value (body)
  GET  /ng_tunnel_logout               -> logout
  POST /ng_change_password             -> password change
  wss://<host>:<port>/tunnel           -> binary WS frames = raw IPv4 packets

Auth matrix (mirrors ng_auth_type in login_and_cln_tunnels.lua):
  test/test            USER_LDAP plain OK
  otpuser/otppass      USER_LDAP + OTP (otppin=1111, otp=222222)
  extra/test           extra-auth required (302 + X-NG-Extra-Auth-*)
  expired/test         password change required
  locked/test          always refused
  <client TLS cert>    CERT_OOU accepted (any client cert)
  (empty creds)        anonymous only with --allow-anon

SessionId = base64(Streebog-256(auth_cookie)) via gostcrypto. No fallback:
server refuses to start without gostcrypto installed.

  python3 poc_server.py --host 0.0.0.0 --port 8443 --cert server.crt --key server.key
"""
import argparse, asyncio, base64, hashlib, json, os, socket, ssl, struct, sys

try:
    import gostcrypto.gosthash as _gh
except ImportError:
    print("FATAL: gostcrypto is required (no fallback hash allowed). "
          "Install it: pip install gostcrypto", flush=True)
    sys.exit(1)

def session_id(cookie_value: bytes) -> str:
    h = _gh.new('streebog256')
    h.update(cookie_value)
    return base64.b64encode(h.digest()).decode()

AUTH_COOKIE_NAME = "nginxauth"

# user db: username -> dict(password, otp_pin, otp, state)
USERS = {
    "test":    {"password": "test",    "state": "ok"},
    "otpuser": {"password": "otppass", "state": "ok", "otp_pin": "1111", "otp": "222222"},
    "extra":   {"password": "test",    "state": "extra"},
    "expired": {"password": "test",    "state": "expired", "new_password": "newpass1"},
    "locked":  {"password": "test",    "state": "locked"},
}

_next_cookie = [0]
def fresh_cookie() -> str:
    _next_cookie[0] += 1
    raw = f"poc-cookie-{os.getpid()}-{_next_cookie[0]}".encode()
    h = _gh.new('streebog256'); h.update(raw)
    return base64.b64encode(h.digest(), altchars=b"-_").decode().rstrip("=")[:32]

SESSIONS = {}   # cookie -> {"user":..., "authed": bool}

def build_config(host, port):
    return {
        "Version": "1",
        "TCPTunnels": [],
        "IPTunnels": [{
            "ClientAddress": "10.10.10.2",
            "Netmask": "255.255.255.0",
            "GatewayAddress": "10.10.10.1",
            "RemoteURI": f"wss://{host}:{port}/tunnel",
            "MTU": 1400,
            "Metric": {"Interface": {"Linux": 100}, "Route": {"Linux": 100}},
            "DNSs": ["8.8.8.8"],
            "Subnets": [{"Network": "192.168.100.0", "Netmask": "255.255.255.0"}],
        }],
    }

def ip_checksum(d: bytes) -> int:
    if len(d) % 2: d += b"\x00"
    s = sum(struct.unpack(f"!{len(d)//2}H", d))
    s = (s >> 16) + (s & 0xFFFF); s += s >> 16
    return (~s) & 0xFFFF

def handle_ipv4_packet(pkt: bytes):
    if len(pkt) < 20 or pkt[0] >> 4 != 4:
        return None
    ihl = (pkt[0] & 0x0F) * 4
    if len(pkt) < ihl + 8 or pkt[9] != 1:
        return None
    src, dst = pkt[12:16], pkt[16:20]
    icmp = pkt[ihl:]
    if len(icmp) < 8 or icmp[0] != 8:
        return None
    ip_hdr = bytearray(pkt[:ihl])
    ip_hdr[12:16], ip_hdr[16:20] = dst, src
    ip_hdr[10:12] = b"\x00\x00"
    ip_hdr[10:12] = struct.pack("!H", ip_checksum(bytes(ip_hdr)))
    rep = bytearray(icmp); rep[0] = 0; rep[2:4] = b"\x00\x00"
    rep[2:4] = struct.pack("!H", ip_checksum(bytes(rep)))
    return bytes(ip_hdr) + bytes(rep)

def ws_accept(key: str) -> str:
    import hashlib as _hl
    GUID = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"
    return base64.b64encode(_hl.sha1((key + GUID).encode()).digest()).decode()

def parse_form(body: bytes) -> dict:
    out = {}
    for pair in body.decode("latin1").split("&"):
        if "=" in pair:
            k, v = pair.split("=", 1)
            from urllib.parse import unquote_plus
            out[unquote_plus(k)] = unquote_plus(v)
    return out

def cookie_of(headers: dict) -> str:
    for part in headers.get("cookie", "").split(";"):
        part = part.strip()
        if part.startswith(AUTH_COOKIE_NAME + "="):
            return part.split("=", 1)[1]
    return ""

async def send_ws(writer, opcode: int, payload: bytes):
    hdr = struct.pack("!BB", 0x80 | opcode, len(payload)) if len(payload) < 126 else \
          struct.pack("!BBH", 0x80 | opcode, 126, len(payload))
    writer.write(hdr + payload)
    await writer.drain()

async def ws_loop(reader, writer, peer, user):
    print(f"[ws] tunnel up for {peer} user={user}", flush=True)
    async def pinger():
        try:
            while True:
                await asyncio.sleep(20)
                await send_ws(writer, 0x9, b"ngate-ping")
        except (asyncio.CancelledError, ConnectionResetError, BrokenPipeError):
            pass
    pt = asyncio.create_task(pinger())
    try:
        while True:
            hdr = await reader.readexactly(2)
            b1, b2 = hdr[0], hdr[1]
            op, ln = b1 & 0x0F, b2 & 0x7F
            if ln == 126:
                ln = struct.unpack("!H", await reader.readexactly(2))[0]
            elif ln == 127:
                ln = struct.unpack("!Q", await reader.readexactly(8))[0]
            mask = await reader.readexactly(4) if b2 & 0x80 else None
            pl = await reader.readexactly(ln) if ln else b""
            if mask:
                pl = bytes(c ^ mask[i % 4] for i, c in enumerate(pl))
            if op == 0x8:
                await send_ws(writer, 0x8, b"")
                break
            elif op == 0x9:
                await send_ws(writer, 0xA, pl)
            elif op == 0x2:
                print(f"[ws] IP pkt user={user} len={len(pl)}", flush=True)
                rep = handle_ipv4_packet(pl)
                if rep:
                    await send_ws(writer, 0x2, rep)
    except (asyncio.IncompleteReadError, ConnectionResetError):
        pass
    finally:
        pt.cancel()
        print(f"[ws] tunnel down for {peer}", flush=True)

def config_response(host_pub, port):
    return json.dumps(build_config(host_pub, port)).encode()

async def handle_conn(reader, writer, args, ssl_ctx):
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
        peer_cert = writer.get_extra_info("peercert")

        def reply(status, rheaders, rbody=b""):
            h = f"HTTP/1.1 {status}\r\nConnection: close\r\n"
            for k, v in rheaders.items():
                if isinstance(v, list):
                    for x in v:
                        h += f"{k}: {x}\r\n"
                else:
                    h += f"{k}: {v}\r\n"
            h += f"Content-Length: {len(rbody)}\r\n\r\n"
            return h.encode() + rbody

        # --- WebSocket data plane ---
        if headers.get("upgrade", "").lower() == "websocket":
            ck = cookie_of(headers)
            if ck not in SESSIONS:
                writer.write(reply("403 Forbidden", {}, b"bad cookie"))
                await writer.drain()
                print(f"[ws] rejected {peer} (no session)", flush=True)
                return
            key = headers.get("sec-websocket-key", "")
            writer.write(f"HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\n"
                         f"Connection: Upgrade\r\nSec-WebSocket-Accept: {ws_accept(key)}\r\n\r\n".encode())
            await writer.drain()
            await ws_loop(reader, writer, peer, SESSIONS[ck]["user"])
            return

        # --- control plane ---
        if path == "/ng_login_and_cln_tunnels" and method in ("POST", "GET"):
            # Real gateway answers the client's unauthenticated capability-probe GET
            # with 401 + X-NG-Request-Password (never 404); empty creds fall through
            # to the same 401 path as a bad POST.
            print(f"[auth] login attempt from {peer} user={form.get('username', '')!r} "
                  f"cert={'yes' if peer_cert else 'no'} body_keys={sorted(form)}", flush=True)
            # CERT_OOU: mutual-TLS client cert present -> accept
            if peer_cert:
                ck = fresh_cookie()
                SESSIONS[ck] = {"user": "cert-user", "authed": True}
                cfg = config_response(args.host_pub, args.port)
                writer.write(reply("200 OK", {"Content-Type": "application/json",
                    "Set-Cookie": f"{AUTH_COOKIE_NAME}={ck}; Path=/; HttpOnly",
                    "X-NG-Request-Password": "0"}, cfg))
                await writer.drain()
                print(f"[auth] CERT_OOU login OK sid={session_id(ck.encode())}", flush=True)
                return
            u, p = form.get("username", ""), form.get("password", "")
            rec = USERS.get(u)
            if args.allow_anon and not u and not p:
                ck = fresh_cookie()
                SESSIONS[ck] = {"user": "anonymous", "authed": True}
                writer.write(reply("200 OK", {"Content-Type": "application/json",
                    "Set-Cookie": f"{AUTH_COOKIE_NAME}={ck}; Path=/; HttpOnly",
                    "X-NG-Request-Password": "0"}, config_response(args.host_pub, args.port)))
                await writer.drain()
                print("[auth] anonymous login OK", flush=True)
                return
            if not rec or rec["password"] != p:
                writer.write(reply("401 Unauthorized", {"X-NG-Request-Password": "1",
                    "X-NG-Auth-Error-Code": "10", "X-NG-Auth-Error-Msg": "bad credentials"},
                    b"bad credentials"))
                await writer.drain()
                print(f"[auth] login refused user={u!r}", flush=True)
                return
            st = rec["state"]
            if st == "locked":
                writer.write(reply("401 Unauthorized", {"X-NG-Auth-Error-Code": "11",
                    "X-NG-Auth-Error-Msg": "account locked"}, b"account locked"))
                await writer.drain()
                print(f"[auth] locked user={u!r}", flush=True)
                return
            if st == "expired":
                writer.write(reply("200 OK", {"X-NG-Password-Change": "required"},
                                   b"password change required"))
                await writer.drain()
                print(f"[auth] password change required user={u!r}", flush=True)
                return
            if st == "extra":
                tmp = fresh_cookie()
                SESSIONS[tmp] = {"user": u, "authed": False}
                writer.write(reply("302 Found", {"Location": "/ng_extra_auth_and_cln_tunnels",
                    "Set-Cookie": [f"{AUTH_COOKIE_NAME}={tmp}; Path=/; HttpOnly",
                                   "ngExtraAuthMessage=enter-otp; httponly"],
                    "X-NG-Extra-Auth-Type": "otp", "X-NG-Extra-Auth-Message": "enter-otp"},
                    b"extra auth required"))
                await writer.drain()
                print(f"[auth] extra-auth challenge user={u!r}", flush=True)
                return
            # USER_LDAP + optional OTP
            if "otp_pin" in rec or "otp" in rec:
                if form.get("otppin", "") != rec.get("otp_pin", "") or \
                   form.get("otp", "") != rec.get("otp", ""):
                    writer.write(reply("401 Unauthorized", {"X-NG-Request-Password": "1",
                        "X-NG-Request-OTP-PIN": "1", "X-NG-Request-OTP": "1",
                        "X-NG-Auth-Error-Code": "12", "X-NG-Auth-Error-Msg": "bad otp"},
                        b"bad otp"))
                    await writer.drain()
                    print(f"[auth] bad otp user={u!r}", flush=True)
                    return
            ck = fresh_cookie()
            SESSIONS[ck] = {"user": u, "authed": True}
            writer.write(reply("200 OK", {"Content-Type": "application/json",
                "Set-Cookie": f"{AUTH_COOKIE_NAME}={ck}; Path=/; HttpOnly",
                "X-NG-Request-Password": "0"}, config_response(args.host_pub, args.port)))
            await writer.drain()
            print(f"[auth] login OK user={u!r} sid={session_id(ck.encode())}", flush=True)
            return

        if path == "/ng_extra_auth_and_cln_tunnels" and method == "POST":
            ck = cookie_of(headers)
            sess = SESSIONS.get(ck)
            if not sess or sess["authed"]:
                writer.write(reply("401 Unauthorized", {}, b"no pending extra-auth"))
                await writer.drain()
                return
            if form.get("otp", "") == USERS.get(sess["user"], {}).get("otp_pin", "1111") or \
               form.get("otp", "") == "222222":
                sess["authed"] = True
                writer.write(reply("200 OK", {"Content-Type": "application/json",
                    "Set-Cookie": f"{AUTH_COOKIE_NAME}={ck}; Path=/; HttpOnly"},
                    config_response(args.host_pub, args.port)))
                await writer.drain()
                print(f"[auth] extra-auth OK user={sess['user']!r}", flush=True)
            else:
                writer.write(reply("401 Unauthorized", {"X-NG-Auth-Error-Code": "13",
                    "X-NG-Auth-Error-Msg": "bad extra-auth otp"}, b"bad extra-auth otp"))
                await writer.drain()
            return

        if path == "/ng_refresh_tunnel_session":
            ck = cookie_of(headers)
            if ck not in SESSIONS or not SESSIONS[ck]["authed"]:
                writer.write(reply("401 Unauthorized", {}, b"no session"))
                await writer.drain()
                return
            new = fresh_cookie()
            SESSIONS[new] = SESSIONS.pop(ck)
            writer.write(reply("200 OK", {"Content-Type": "application/json",
                "Set-Cookie": f"{AUTH_COOKIE_NAME}={new}; Path=/; HttpOnly"},
                json.dumps({"AuthCookie": new}).encode()))
            await writer.drain()
            print(f"[auth] refresh {SESSIONS[new]['user']} sid={session_id(new.encode())}", flush=True)
            return

        if path == "/ng_tunnel_logout":
            ck = cookie_of(headers)
            user = SESSIONS.pop(ck, {}).get("user", "?")
            writer.write(reply("200 OK", {"Set-Cookie":
                f"{AUTH_COOKIE_NAME}={ck}; httponly; expires=" + "Thu, 01 Jan 1970 00:00:00 GMT"}, b""))
            await writer.drain()
            print(f"[auth] logout user={user}", flush=True)
            return

        if path == "/ng_change_password" and method == "POST":
            u = form.get("username", "expired")
            rec = USERS.get(u)
            if not rec or form.get("oldpassword", "") != rec["password"]:
                writer.write(reply("401 Unauthorized", {}, b"wrong current password"))
                await writer.drain()
                return
            if form.get("newpassword", "") != form.get("newpasswordconfirmation", "") or \
               len(form.get("newpassword", "")) < 4:
                writer.write(reply("400 Bad Request", {}, b"bad new password"))
                await writer.drain()
                return
            rec["password"] = form["newpassword"]
            if rec["state"] == "expired":
                rec["state"] = "ok"
            writer.write(reply("200 OK", {}, b"password changed"))
            await writer.drain()
            print(f"[auth] password changed user={u!r}", flush=True)
            return

        writer.write(reply("404 Not Found", {}, b"ngate-poc-server"))
        await writer.drain()
    except Exception as e:
        print(f"[err] {peer}: {e}", flush=True)
    finally:
        try:
            writer.close()
        except Exception:
            pass

async def main():
    import argparse as _ap
    ap = _ap.ArgumentParser()
    ap.add_argument("--host", default="0.0.0.0")
    ap.add_argument("--host-pub", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=8443)
    ap.add_argument("--cert", default="server.crt")
    ap.add_argument("--key", default="server.key")
    ap.add_argument("--client-ca", default=None, help="CA file to verify client certs (mutual TLS)")
    ap.add_argument("--allow-anon", action="store_true")
    args = ap.parse_args()
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    ctx.load_cert_chain(args.cert, args.key)
    if args.client_ca:
        ctx.verify_mode = ssl.CERT_OPTIONAL
        ctx.load_verify_locations(args.client_ca)
    async def on_conn(r, w):
        await handle_conn(r, w, args, ctx)
    srv = await asyncio.start_server(on_conn, args.host, args.port, ssl=ctx)
    print(f"[up] ngate-poc-server GOST-native on {args.host}:{args.port} "
          f"(RemoteURI host={args.host_pub}) allow_anon={args.allow_anon}", flush=True)
    async with srv:
        await srv.serve_forever()

if __name__ == "__main__":
    asyncio.run(main())
