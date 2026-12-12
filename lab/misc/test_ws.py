import socket, ssl, hashlib, base64, struct, os
ctx = ssl.create_default_context()
ctx.check_hostname = False
ctx.verify_mode = ssl.CERT_NONE
s = socket.create_connection(("127.0.0.1", 8443))
ss = ctx.wrap_socket(s, server_hostname="127.0.0.1")
key = base64.b64encode(os.urandom(16)).decode()
req = (f"GET /tunnel HTTP/1.1\r\nHost: 127.0.0.1:8443\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: {key}\r\nSec-WebSocket-Version: 13\r\nCookie: nginxauth=poc-test-cookie-12345\r\n\r\n").encode()
ss.sendall(req)
resp = ss.recv(4096)
print(resp.decode(errors="ignore")[:300])
assert b"101" in resp, "no 101"
# send binary ICMP echo
def cksum(d):
    import struct as st
    if len(d)%2: d+=b"\x00"
    s=sum(st.unpack(f"!{len(d)//2}H",d)); s=(s>>16)+(s&0xFFFF); s+=s>>16; return (~s)&0xFFFF
src=bytes([10,10,10,2]); dst=bytes([192,168,100,1])
icmp=struct.pack("!BBHHH",8,0,0,4321,9)+b"poc-ping"
icmp=struct.pack("!BBHHH",8,0,cksum(icmp),4321,9)+b"poc-ping"
ip=bytearray([0x45,0,0,0,0,0,0,0,64,1,0,0])+src+dst
ip[2:4]=struct.pack("!H",20+len(icmp)); ip[10:12]=struct.pack("!H",cksum(bytes(ip)))
pkt=bytes(ip)+icmp
mask=os.urandom(4)
masked=bytes(b^mask[i%4] for i,b in enumerate(pkt))
ss.sendall(struct.pack("!BB",0x82,0x80|len(pkt))+mask+masked)
print("sent binary", len(pkt))
# read frames
ss.settimeout(5)
data=b""
try:
    while True:
        h=ss.recv(2)
        if not h: break
        b1,b2=h[0],h[1]; op=b1&0xF; ln=b2&0x7F
        if ln==126: ln=struct.unpack("!H",ss.recv(2))[0]
        pl=b""
        while len(pl)<ln: pl+=ss.recv(ln-len(pl))
        print(f"frame op={op:#x} len={ln}")
        if op==0x2:
            print("got binary reply, icmp type:", pl[20] if len(pl)>20 else None)
            break
        if op==0x9:
            ss.sendall(struct.pack("!BB",0x8A,len(pl))+pl)
except Exception as e:
    print("err",e)
