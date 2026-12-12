#!/usr/bin/env python3
"""NGate POC client (stdlib + gostcrypto, no fallbacks).

Covers every auth method the real gateway offers
(gate-src/ngate/ng-lua/login_and_cln_tunnels.lua):
  user/pass      USER_LDAP            --username/--password
  + OTP          USER_LDAP + otppin   --otppin/--otp (+ missing-OTP negative test)
  extra-auth     302 + X-NG-Extra-*    automatic follow-up POST
  expired        password change flow  --change-password
  cert           CERT_OOU (mutual TLS) --cert/--key
  anon           anonymous (server --allow-anon)
plus refresh, logout, WS data-plane ping, all with real GOST SessionId.

SessionId = base64(Streebog-256(auth_cookie)) via gostcrypto.
No SHA256 fallback: missing gostcrypto is a hard error.

  python3 poc_client.py --url https://127.0.0.1:8443 --insecure --ping-test --logout
"""
import argparse, base64, json, os, socket, ssl, struct, sys

try:
    import gostcrypto.gosthash as _gh
except ImportError:
    print("FATAL: gostcrypto is required (no fallback hash allowed).", flush=True)
    sys.exit(2)

def session_id(cookie_value: bytes) -> str:
    h = _gh.new('streebog256')
    h.update(cookie_value)
    return base64.b64encode(h.digest()).decode()

def ip_checksum(d: bytes) -> int:
    if len(d) % 2: d += b"\x00"
    s = sum(struct.unpack(f"!{len(d)//2}H", d))
    s = (s >> 16) + (s & 0xFFFF); s += s >> 16
    return (~s) & 0xFFFF

def build_icmp_echo(src, dst, ident=0x4321, seq=1, payload=b"poc-ping"):
    import socket as _so
    s, d = _so.inet_aton(src), _so.inet_aton(dst)
    icmp = struct.pack("!BBHHH", 8, 0, 0, ident, seq) + payload
    icmp = struct.pack("!BBHHH", 8, 0, ip_checksum(icmp), ident, seq) + payload
    ip = bytearray([0x45, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0]) + s + d
    ip[2:4] = struct.pack("!H", 20 + len(icmp))
    ip[10:12] = struct.pack("!H", ip_checksum(bytes(ip)))
    return bytes(ip) + icmp

class RawWS:
    def __init__(self, host, port, path, cookie, ctx):
        s = socket.create_connection((host, port))
        self.ss = ctx.wrap_socket(s, server_hostname=host)
        key = base64.b64encode(os.urandom(16)).decode()
        self.ss.sendall(
            f"GET {path} HTTP/1.1\r\nHost: {host}:{port}\r\nUpgrade: websocket\r\n"
            f"Connection: Upgrade\r\nSec-WebSocket-Key: {key}\r\nSec-WebSocket-Version: 13\r\n"
            f"Cookie: nginxauth={cookie}\r\n\r\n".encode())
        if b"101" not in self.ss.recv(4096):
            raise RuntimeError("WS handshake failed")
    def send_binary(self, data: bytes):
        mask = os.urandom(4)
        n = len(data)
        hdr = struct.pack("!BB", 0x82, 0x80 | n) if n < 126 else struct.pack("!BBH", 0x82, 0x80 | 126, n)
        self.ss.sendall(hdr + mask + bytes(b ^ mask[i % 4] for i, b in enumerate(data)))
    def recv_frame(self, timeout=10):
        self.ss.settimeout(timeout)
        h = self.ss.recv(2)
        b1, b2 = h[0], h[1]
        op, ln = b1 & 0x0F, b2 & 0x7F
        if ln == 126:
            ln = struct.unpack("!H", self._read(2))[0]
        return op, self._read(ln) if ln else b""
    def _read(self, n):
        b = b""
        while len(b) < n:
            b += self.ss.recv(n - len(b))
        return b

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--url", default="https://127.0.0.1:8443")
    ap.add_argument("--username", default="test")
    ap.add_argument("--password", default="test")
    ap.add_argument("--otppin", default=None)
    ap.add_argument("--otp", default=None)
    ap.add_argument("--cert", default=None, help="client cert PEM (CERT_OOU)")
    ap.add_argument("--key", default=None, help="client key PEM")
    ap.add_argument("--change-password", default=None, metavar="NEW",
                    help="run password-change flow then login with NEW")
    ap.add_argument("--insecure", action="store_true")
    ap.add_argument("--ping-test", action="store_true")
    ap.add_argument("--refresh", action="store_true")
    ap.add_argument("--logout", action="store_true")
    ap.add_argument("--expect-fail", action="store_true",
                    help="a 401 from the server counts as PASS (negative tests)")
    a = ap.parse_args()

    import urllib.request, urllib.parse, http.cookiejar
    cj = http.cookiejar.CookieJar()
    ctx = ssl.create_default_context()
    if a.insecure:
        ctx.check_hostname = False; ctx.verify_mode = ssl.CERT_NONE
    if a.cert:
        ctx.load_cert_chain(a.cert, a.key)
    # do NOT follow redirects automatically: extra-auth 302 must be handled manually
    class NoRedir(urllib.request.HTTPRedirectHandler):
        def redirect_request(self, req, fp, code, msg, headers, newurl):
            return None
    opener = urllib.request.build_opener(urllib.request.HTTPCookieProcessor(cj),
                                         urllib.request.HTTPSHandler(context=ctx), NoRedir)
    base = a.url.rstrip("/")

    def cookie():
        for c in cj:
            if c.name == "nginxauth":
                return c.value
        return None

    def post(path, fields):
        data = urllib.parse.urlencode(fields).encode()
        req = urllib.request.Request(base + path, data=data,
            headers={"Content-Type": "application/x-www-form-urlencoded",
                     "User-Agent": "ngate-poc-client/1.0"})
        try:
            with opener.open(req, timeout=15) as r:
                return r.status, dict(r.headers), r.read()
        except urllib.error.HTTPError as e:
            return e.code, dict(e.headers), e.read()

    if a.change_password:
        st, hd, body = post("/ng_change_password",
            {"username": a.username, "oldpassword": a.password,
             "newpassword": a.change_password, "newpasswordconfirmation": a.change_password})
        print(f"[change] status={st} body={body[:80]!r}", flush=True)
        if st != 200:
            print("CHANGE FAIL"); sys.exit(1)
        a.password = a.change_password

    fields = {"username": a.username, "password": a.password}
    if a.otppin is not None: fields["otppin"] = a.otppin
    if a.otp is not None: fields["otp"] = a.otp
    st, hd, body = post("/ng_login_and_cln_tunnels", fields)
    print(f"[auth] login status={st} hdrs={{{', '.join(k for k in hd if 'NG-' in k or 'uth' in k)}}}", flush=True)
    if st == 302 and "/ng_extra_auth" in hd.get("Location", ""):
        print(f"[auth] extra-auth challenge type={hd.get('X-NG-Extra-Auth-Type')} "
              f"msg={hd.get('X-NG-Extra-Auth-Message')}", flush=True)
        st, hd, body = post("/ng_extra_auth_and_cln_tunnels", {"otp": a.otp or ""})
        print(f"[auth] extra-auth result status={st}", flush=True)
    if st == 401:
        print(f"[auth] refused body={body[:120]!r}", flush=True)
        if a.expect_fail:
            print("NEGATIVE TEST PASS (refused as expected)"); return
        print("AUTH FAIL"); sys.exit(1)
    if st != 200:
        print(f"AUTH FAIL status={st} body={body[:200]!r}"); sys.exit(1)
    ck = cookie()
    if not ck:
        print("AUTH FAIL: no nginxauth cookie"); sys.exit(1)
    print(f"[auth] OK sid(GOST)={session_id(ck.encode())}", flush=True)
    cfg = json.loads(body.decode())
    tun = cfg["IPTunnels"][0]
    print(f"[cfg] {tun['ClientAddress']}/{tun['Netmask']} gw={tun['GatewayAddress']} "
          f"uri={tun['RemoteURI']}", flush=True)

    if a.ping_test:
        uri = tun["RemoteURI"]
        assert uri.startswith("wss://")
        hostport, _, path = uri[6:].partition("/")
        host, _, port = hostport.partition(":")
        ws = RawWS(host, int(port or "443"), "/" + path, ck, ctx)
        print("[ws] established (101)", flush=True)
        dst = tun["Subnets"][0]["Network"].rsplit(".", 1)[0] + ".1"
        ws.send_binary(build_icmp_echo(tun["ClientAddress"], dst))
        print(f"[tun] echo {tun['ClientAddress']} -> {dst} sent", flush=True)
        for _ in range(5):
            op, pl = ws.recv_frame(timeout=10)
            if op == 0x2 and len(pl) >= 20 and pl[9] == 1 and pl[20] == 0:
                print(f"[tun] echo-reply OK ({len(pl)}B)", flush=True)
                break
        else:
            print("[tun] FAIL: no echo reply"); sys.exit(1)

    if a.refresh:
        req = urllib.request.Request(base + "/ng_refresh_tunnel_session",
                                     headers={"Cookie": f"nginxauth={ck}"})
        with opener.open(req, timeout=15) as r:
            rb = r.read()
        print(f"[refresh] OK body={rb[:80]!r}", flush=True)
        ck = cookie() or ck
        print(f"[refresh] rotated sid(GOST)={session_id(ck.encode())}", flush=True)

    if a.logout:
        req = urllib.request.Request(base + "/ng_tunnel_logout",
                                     headers={"Cookie": f"nginxauth={ck}"})
        with opener.open(req, timeout=15) as r:
            r.read()
        print("[auth] logged out", flush=True)
    print("POC CLIENT OK", flush=True)

if __name__ == "__main__":
    main()
