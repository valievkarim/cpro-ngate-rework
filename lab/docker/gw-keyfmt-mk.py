#!/usr/bin/env python3
import sys, json, base64, os, struct
v = sys.argv[1]
os.makedirs("/tmp/k", exist_ok=True)
key32 = os.urandom(32)
key64 = os.urandom(64)
def pt(alg, key):
    return base64.b64encode(struct.pack("<BBBBII", 8, 2, 0, 0, alg, len(key)) + key).decode()
def rawhex(k):
    return k.hex()
def rawb64(k):
    return base64.b64encode(k).decode()
table = {
  "pt660E32": pt(0x660E, key32),
  "pt661E_32": pt(0x661E, key32),
  "pt8034_32": pt(0x8034, key32),
  "pt801F_32": pt(0x801F, key32),
  "pt8021_32": pt(0x8021, key32),
  "pt8009_32": pt(0x8009, key32),
  "pt800C32": pt(0x800C, key32),
  "pt660E64": pt(0x660E, key64),
  "raw32hex": rawhex(key32),
  "raw32b64": rawb64(key32),
  "raw64b64": rawb64(key64),
}
val = table[v]
json.dump({"Key": val, "ExpKey": val}, open("/tmp/k/cookie.json", "w"))
print("variant", v, "written", len(val))
