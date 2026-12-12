#!/usr/bin/env python3
"""Probe which key blob the CSP will import (no keyset needed, VERIFYCONTEXT)."""
import ctypes, struct, os
capi = ctypes.CDLL("libcapi10.so.4")
CRYPT_VERIFYCONTEXT = 0xF0000000
def acquire(provtype=80, name=None):
    prov = ctypes.c_ulong()
    ok = capi.CryptAcquireContextA(ctypes.byref(prov),
        None, name.encode() if name else None, provtype, CRYPT_VERIFYCONTEXT)
    return ok, prov.value
def imp(hprov, blob):
    key = ctypes.c_ulong()
    ok = capi.CryptImportKey(hprov, blob, len(blob), 0, 0, ctypes.byref(key))
    if ok:
        capi.CryptDestroyKey(key)
    return bool(ok)
ok, hp = acquire()
print("acquire:", ok, hex(hp) if ok else "")
if not ok:
    raise SystemExit
def pt(alg, n, ver=2, btype=8):
    return struct.pack("<BBBBII", btype, ver, 0, 0, alg, n) + os.urandom(n)
algs = {"660E":0x660E,"661E":0x661E,"8021":0x8021,"8009":0x8009,"800C":0x800C,
        "8034":0x8034,"801F":0x801F,"803C":0x803C,"803D":0x803D,
        "6630":0x6630,"6631":0x6631,"0000":0x0,"2E49":0x2E49,"660F":0x660F}
for aname, alg in algs.items():
    for ln in (16, 32, 64):
        try:
            r = imp(hp, pt(alg, ln))
        except Exception as e:
            r = "exc %s" % e
        print("PLAINTEXT alg=%s len=%d -> %s" % (aname, ln, r), flush=True)
for ver in (1, 0):
    print("PLAINTEXT alg=8034 v=%d -> %s" % (ver, imp(hp, pt(0x8034, 32, ver=ver))), flush=True)
print("PROBE_DONE")

for btype, aname, ln in [(9,"661E",32),(9,"8034",32),(9,"8021",32),(9,"660E",32),(9,"660E",64),(8,"8034",48),(8,"661E",40)]:
    alg = {"661E":0x661E,"8034":0x8034,"8021":0x8021,"660E":0x660E}[aname]
    blob = struct.pack("<BBBBII", btype, 2, 0, 0, alg, ln) + os.urandom(ln)
    kk = ctypes.c_ulong()
    print("blob t=%d a=%s len=%d -> %s" % (btype, aname, ln, bool(capi.CryptImportKey(hp, blob, len(blob), 0, 0, ctypes.byref(kk)))), flush=True)
print("PROBE2_DONE", flush=True)
