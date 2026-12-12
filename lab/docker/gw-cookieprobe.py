#!/usr/bin/env python3
"""Probe check_cookie with different cookie shapes (direct, no login)."""
import socket, ssl
def try_cookie(ck, path="/tunnel1/"):
    ctx = ssl._create_unverified_context()
    s = socket.create_connection(('192.168.2.28', 8443))
    ss = ctx.wrap_socket(s, server_hostname='x')
    import base64
    key = base64.b64encode(b'0123456789abcdef').decode()
    req = ('GET %s HTTP/1.1\r\nHost: 192.168.2.28:8443\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: %s\r\nSec-WebSocket-Version: 13\r\nCookie: nginxauth=%s\r\n\r\n' % (path, key, ck))
    ss.sendall(req.encode())
    data = ss.recv(600).decode(errors='replace')
    line0 = data.splitlines()[0] if data else 'EMPTY'
    loc = [l for l in data.splitlines() if 'location' in l.lower()]
    print('cookielen=%d -> %s %s' % (len(ck), line0, loc[0] if loc else ''), flush=True)
    ss.close()
import base64, os
real = 'QRIEGyx1FSDlOC'+'K_fake_padding_xx'
try_cookie('')
try_cookie('A')
try_cookie('QUJD')
try_cookie(os.urandom(16).hex())
try_cookie(base64.b64encode(os.urandom(24)).decode())
try_cookie(base64.b64encode(os.urandom(32)).decode())
try_cookie(base64.b64encode(os.urandom(48)).decode())
try_cookie(os.urandom(24).hex())
try_cookie('part1.part2.part3')
print('PROBE_DONE', flush=True)
