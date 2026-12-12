#!/usr/bin/env python3
"""Probe remaining alg IDs for PLAINTEXT import."""
import ctypes, struct, os
capi = ctypes.CDLL("libcapi10.so")
CRYPT_VERIFYCONTEXT = 0xF0000000
hp = ctypes.c_ulong()
assert capi.CryptAcquireContextA(ctypes.byref(hp), None, None, 80, CRYPT_VERIFYCONTEXT)
print("acquire ok", flush=True)
def pt(alg, ln):
    return struct.pack("<BBBBII", 8, 2, 0, 0, alg, ln) + os.urandom(ln)
algs = {"AA46":0xAA46,"AA47":0xAA47,"6601":0x6601,"6602":0x6602,"6603":0x6603,"6609":0x6609,"6801":0x6801,"660D":0x660D,"801E":0x801E,"800E":0x800E,"8003":0x8003,"8004":0x8004}
for name, alg in algs.items():
    kk = ctypes.c_ulong()
    b = pt(alg, 32)
    r = bool(capi.CryptImportKey(hp, b, len(b), 0, 0, ctypes.byref(kk)))
    print("%s -> %s" % (name, r), flush=True)
print("PROBE2_DONE", flush=True)
