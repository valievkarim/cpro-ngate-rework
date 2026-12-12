#!/usr/bin/env python3
"""Cookie format round 2: colon-separated shapes."""
import socket, ssl, base64, os, sys
HOST = sys.argv[1] if len(sys.argv) > 1 else "192.168.2.28"
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 8443
def try_cookie(tag, ck):
    ctx = ssl._create_unverified_context()
    s = socket.create_connection((HOST, PORT))
    ss = ctx.wrap_socket(s, server_hostname="x")
    key = base64.b64encode(os.urandom(16)).decode()
    lines = [
        "GET /tunnel1/ HTTP/1.1",
        "Host: %s:%d" % (HOST, PORT),
        "Upgrade: websocket",
        "Connection: Upgrade",
        "Sec-WebSocket-Key: " + key,
        "Sec-WebSocket-Version: 13",
        "Cookie: FMT2%s=x; nginxauth=%s" % (tag, ck),
        "", "",
    ]
    ss.sendall("\r\n".join(lines).encode())
    data = ss.recv(300).decode(errors="replace")
    line0 = data.splitlines()[0] if data else "EMPTY"
    print("%-14s -> %s" % (tag, line0), flush=True)
    ss.close()
r = os.urandom
h = lambda n: r(n).hex()
b = lambda n: base64.b64encode(r(n)).decode().rstrip("=")
cands = [
    ("c2seg", "aaaa:bbbb"),
    ("c3seg", "aaaa:bbbb:cccc"),
    ("c4seg", "a:b:c:d"),
    ("c3hex", "%s:%s:%s" % (h(8), h(8), h(8))),
    ("c3b64", "%s:%s:%s" % (b(16), b(16), b(16))),
    ("c3mix", "sessionpart:" + h(16) + ":" + b(16)),
    ("c2long", h(16) + ":" + h(32)),
    ("c3empty", "a::c"),
    ("trailcolon", "aaaa:"),
    ("leadcolon", ":bbbb"),
]
for tag, ck in cands:
    try:
        try_cookie(tag, ck)
    except Exception as e:
        print("%-14s -> ERROR %s" % (tag, e), flush=True)
print("FMT2_DONE", flush=True)
