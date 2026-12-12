#!/usr/bin/env python3
"""Format-probe check_cookie: many cookie shapes, report HTTP status each."""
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
        "Cookie: FMTPR0BE%s=x; nginxauth=%s" % (tag, ck),
        "", "",
    ]
    ss.sendall("\r\n".join(lines).encode())
    data = ss.recv(300).decode(errors="replace")
    line0 = data.splitlines()[0] if data else "EMPTY"
    print("%-14s -> %s" % (tag, line0), flush=True)
    ss.close()

r = os.urandom
cands = [
    ("hex16", r(16).hex()),
    ("hex24", r(24).hex()),
    ("hex32", r(32).hex()),
    ("b64_16np", base64.b64encode(r(16)).decode().rstrip("=")),
    ("b64_24np", base64.b64encode(r(24)).decode().rstrip("=")),
    ("b64_32pad", base64.b64encode(r(32)).decode()),
    ("b64_32np", base64.b64encode(r(32)).decode().rstrip("=")),
    ("b64_48pad", base64.b64encode(r(48)).decode()),
    ("b64u_32np", base64.urlsafe_b64encode(r(32)).decode().rstrip("=")),
    ("std32", base64.b64encode(b"0123456789abcdefghijklmnopqrstuv").decode()),
    ("dots", "part1.part2.part3"),
    ("colon", "aaaa:bbbb:cccc"),
    ("dash", "aaaa-bbbb-cccc-dddd"),
    ("long", "x" * 128),
]
for tag, ck in cands:
    try:
        try_cookie(tag, ck)
    except Exception as e:
        print("%-14s -> ERROR %s" % (tag, e), flush=True)
print("FMT_DONE", flush=True)
