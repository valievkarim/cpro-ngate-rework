#!/usr/bin/env python3
"""Manual WS handshake against the official front (debug)."""
import socket, ssl, base64, os, sys, urllib.request, urllib.parse, http.cookiejar
base = "https://192.168.2.28:8443"
cj = http.cookiejar.CookieJar()
ctx = ssl._create_unverified_context()
opener = urllib.request.build_opener(urllib.request.HTTPCookieProcessor(cj), urllib.request.HTTPSHandler(context=ctx))
r = opener.open(base + "/ng_login_and_cln_tunnels", data=b"username=&password=", timeout=10)
body = r.read()
ck = None
for c in cj:
    if c.name == "nginxauth":
        ck = c.value
print("cookie:", (ck or "")[:20], "status:", r.status)
key = base64.b64encode(os.urandom(16)).decode()
s = socket.create_connection(("192.168.2.28", 8443))
ss = ctx.wrap_socket(s, server_hostname="192.168.2.28")
ss.sendall(("GET /tunnel1/ HTTP/1.1\r\nHost: 192.168.2.28:8443\r\nUpgrade: websocket\r\n"
            "Connection: Upgrade\r\nSec-WebSocket-Key: %s\r\nSec-WebSocket-Version: 13\r\n"
            "Cookie: nginxauth=%s\r\n\r\n" % (key, ck)).encode())
print(ss.recv(4096).decode(errors="replace")[:600])
