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

  --tun opens a REAL TUN interface (Linux /dev/net/tun, macOS utun),
  configures the address/routes from the gateway JSON and pumps live kernel
  packets through the WebSocket (needs root; macOS path prepared, untested).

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
    def send_frame(self, opcode: int, data: bytes):
        mask = os.urandom(4)
        n = len(data)
        if n < 126:
            hdr = struct.pack("!BB", 0x80 | opcode, 0x80 | n)
        elif n < 65536:
            hdr = struct.pack("!BBH", 0x80 | opcode, 0x80 | 126, n)
        else:
            hdr = struct.pack("!BBQ", 0x80 | opcode, 0x80 | 127, n)
        self.ss.sendall(hdr + mask + bytes(b ^ mask[i % 4] for i, b in enumerate(data)))
    def send_binary(self, data: bytes):
        self.send_frame(0x2, data)
    def recv_frame(self, timeout=10):
        self.ss.settimeout(timeout)
        h = self._read(2)
        b1, b2 = h[0], h[1]
        op, ln = b1 & 0x0F, b2 & 0x7F
        if ln == 126:
            ln = struct.unpack("!H", self._read(2))[0]
        elif ln == 127:
            ln = struct.unpack("!Q", self._read(8))[0]
        return op, self._read(ln) if ln else b""
    def _read(self, n):
        b = b""
        while len(b) < n:
            b += self.ss.recv(n - len(b))
        return b
    def close(self):
        try:
            self.ss.close()
        except Exception:
            pass


# ---------------- real TUN mode (needs root) ----------------

def prefix_of_netmask(nm: str) -> int:
    import ipaddress
    return ipaddress.IPv4Network(f"0.0.0.0/{nm}").prefixlen

def sh(*args):
    import subprocess
    r = subprocess.run(list(args), capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"{' '.join(args)} failed: {r.stderr.strip() or r.stdout.strip()}")
    return r.stdout.strip()

def open_tun_linux(name="tun%d"):
    import fcntl
    TUNSETIFF = 0x400454ca
    IFF_TUN, IFF_NO_PI = 0x0001, 0x1000
    fd = os.open("/dev/net/tun", os.O_RDWR)
    ifr = struct.pack("16sH22s", name.encode()[:15], IFF_TUN | IFF_NO_PI, b"\x00" * 22)
    res = fcntl.ioctl(fd, TUNSETIFF, ifr)
    ifname = res[:16].split(b"\x00", 1)[0].decode()
    return fd, ifname, False  # (fd, ifname, macos_af_header)

def open_tun_macos():
    # macOS utun path (needs sudo).
    import fcntl
    PF_SYSTEM, SYSPROTO_CONTROL, AF_SYSTEM = 32, 2, 32
    CTLIOCGINFO = 0xC0644E03
    UTUN_OPT_IFNAME = 2
    s = socket.socket(PF_SYSTEM, socket.SOCK_DGRAM, SYSPROTO_CONTROL)
    ctl = struct.pack("I96s", 0, b"com.apple.net.utun_control")
    ctl = fcntl.ioctl(s.fileno(), CTLIOCGINFO, ctl)
    ctl_id = struct.unpack("I", ctl[:4])[0]
    # PF_SYSTEM connect takes an (id, unit) pair; unit 0 lets the kernel pick utunN.
    s.connect((ctl_id, 0))
    raw = s.getsockopt(SYSPROTO_CONTROL, UTUN_OPT_IFNAME, 32)
    ifname = raw.split(b"\x00", 1)[0].decode()
    # The utun interface dies with its control socket. The socket object
    # goes out of scope on return, so hand back a dup()ed fd that keeps
    # the interface alive until we close it.
    return os.dup(s.fileno()), ifname, True

def teardown_routes_linux(ifname, tun):
    for sub in tun.get("Subnets", []):
        sp = prefix_of_netmask(sub["Netmask"])
        try:
            sh("ip", "route", "del", f"{sub['Network']}/{sp}", "dev", ifname)
        except RuntimeError:
            pass

def setup_routes_macos(ifname, tun):
    prefix = prefix_of_netmask(tun["Netmask"])
    sh("ifconfig", ifname, "inet",
       f"{tun['ClientAddress']}/{prefix}", tun["GatewayAddress"], "mtu",
       str(tun.get("MTU") or 1400), "up")
    for sub in tun.get("Subnets", []):
        sp = prefix_of_netmask(sub["Netmask"])
        sh("route", "add", "-net", f"{sub['Network']}/{sp}",
           "-interface", ifname)

def tun_pump(fd, af_header, ws, stats=None):
    """Forward live packets between the TUN fd and the WebSocket."""
    import select
    if stats is None:
        stats = {"up": 0, "down": 0}
    up = down = 0
    ws.ss.settimeout(5)
    print(f"[tun] forwarding live packets (AF-header={af_header}) — Ctrl-C to stop", flush=True)
    while True:
        r, _, _ = select.select([fd, ws.ss], [], [], 5)
        if fd in r:
            pkt = os.read(fd, 65535)
            if af_header:
                if len(pkt) < 4:
                    continue
                pkt = pkt[4:]
            if pkt:
                ws.send_binary(pkt)
                up += 1
        if ws.ss in r or ws.ss.pending():
            try:
                op, pl = ws.recv_frame(timeout=5)
            except socket.timeout:
                continue
            if op == 0x2 and pl:
                if af_header:
                    pl = struct.pack(">I", socket.AF_INET) + pl
                os.write(fd, pl)
                down += 1
            elif op == 0x9:
                ws.send_frame(0xA, pl)
            elif op == 0x8:
                ws.send_frame(0x8, b"")
                break
    stats["up"], stats["down"] = up, down
    return up, down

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
    ap.add_argument("--tun", action="store_true",
                    help="bring up a REAL TUN interface and pump live packets (needs root)")
    ap.add_argument("--tun-name", default=None,
                    help="interface name pattern (Linux, e.g. tun9); default kernel pick")
    ap.add_argument("--no-routes", action="store_true",
                    help="with --tun: skip installing subnet routes")
    ap.add_argument("--ws-connect", default=None, metavar="HOST:PORT",
                    help="override the WS dial target (default: RemoteURI host:port); use when TLS is terminated by a local redir/proxy")
    a = ap.parse_args()

    if a.tun:
        import signal as _sig
        def _term(_s, _f):
            raise KeyboardInterrupt
        _sig.signal(_sig.SIGTERM, _term)

    import urllib.request, urllib.parse, http.cookiejar
    cj = http.cookiejar.CookieJar()
    ctx = ssl.create_default_context()
    if a.insecure:
        ctx.check_hostname = False; ctx.verify_mode = ssl.CERT_NONE
    if a.cert:
        ctx.load_cert_chain(a.cert, a.key)
    import os as _os
    _ciphers = _os.environ.get("POC_GOST_CIPHERS")
    if _ciphers:  # e.g. GOST2012-GOST8912-GOST8912 with gost-engine loaded
        ctx.set_ciphers(_ciphers)
        # The ENGINE path implements TLS 1.2 GOST (RFC 9189) only; offering
        # 1.3 makes the server fail with "no suitable signature algorithm".
        ctx.maximum_version = ssl.TLSVersion.TLSv1_2
    _ca = _os.environ.get("POC_GOST_CAFILE")
    if _ca and not a.insecure:
        ctx.load_verify_locations(cafile=_ca)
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

    if a.tun:
        if os.geteuid() != 0:
            print("FATAL: --tun needs root (TUN device + routes). Re-run with sudo.", flush=True)
            sys.exit(2)
        uri = tun["RemoteURI"]
        assert uri.startswith("wss://")
        hostport, _, path = uri[6:].partition("/")
        if a.ws_connect:
            hostport = a.ws_connect
            print(f"[ws] dial override -> {hostport}", flush=True)
        host, _, port = hostport.partition(":")
        ws = RawWS(host, int(port or "443"), "/" + path, ck, ctx)
        print("[ws] established (101)", flush=True)
        ismac = sys.platform == "darwin"
        fd, ifname, afhdr = open_tun_macos() if ismac else open_tun_linux(a.tun_name or "tun%d")
        try:
            if ismac:
                setup_routes_macos(ifname, tun)
            else:
                sh("ip", "link", "set", ifname, "up",
                   "mtu", str(tun.get("MTU") or 1400))
                sh("ip", "addr", "add",
                   f"{tun['ClientAddress']}/{prefix_of_netmask(tun['Netmask'])}",
                   "dev", ifname)
                if not a.no_routes:
                    for sub in tun.get("Subnets", []):
                        sp = prefix_of_netmask(sub["Netmask"])
                        sh("ip", "route", "add", f"{sub['Network']}/{sp}", "dev", ifname)
            print(f"[tun] up {ifname} {tun['ClientAddress']}/{prefix_of_netmask(tun['Netmask'])} "
                  f"mtu={tun.get('MTU') or 1400}", flush=True)
            if not a.no_routes:
                for sub in tun.get("Subnets", []):
                    print(f"[tun] route {sub['Network']}/{prefix_of_netmask(sub['Netmask'])} dev {ifname}", flush=True)
            stats = {"up": 0, "down": 0}
            try:
                up, down = tun_pump(fd, afhdr, ws, stats)
            except KeyboardInterrupt:
                up, down = stats["up"], stats["down"]
                print("", flush=True)
                try:
                    ws.send_frame(0x8, b"")
                    print("[tun] WS close sent", flush=True)
                except Exception as e:
                    print(f"[tun] WS close failed: {e}", flush=True)
            print(f"[tun] forwarded up={up} down={down}", flush=True)
        finally:
            try:
                if not ismac and not a.no_routes:
                    teardown_routes_linux(ifname, tun)
            except Exception as e:
                print(f"[tun] route cleanup: {e}", flush=True)
            try:
                os.close(fd)
            except Exception:
                pass
            try:
                ws.close()
            except Exception:
                pass
            print(f"[tun] {ifname} closed", flush=True)

    if a.ping_test and not a.tun:
        uri = tun["RemoteURI"]
        assert uri.startswith("wss://")
        hostport, _, path = uri[6:].partition("/")
        if a.ws_connect:
            hostport = a.ws_connect
            print(f"[ws] dial override -> {hostport}", flush=True)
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
