#!/usr/bin/env python3
"""Round-trip: GenKey -> ExportKey(PLAINTEXT) -> ImportKey. Tests if the CSP
accepts its own exported blobs (proves/disproves an import-side block)."""
import ctypes, struct
capi = ctypes.CDLL("libcapi10.so")
CRYPT_VERIFYCONTEXT = 0xF0000000
PLAINTEXTKEYBLOB = 8
hp = ctypes.c_ulong()
assert capi.CryptAcquireContextA(ctypes.byref(hp), None, None, 80, CRYPT_VERIFYCONTEXT)
print("acquire ok", flush=True)
kk = ctypes.c_ulong()
assert capi.CryptGenKey(hp, 0x660E, 0, ctypes.byref(kk)), "genkey failed"
print("genkey ok", flush=True)
ln = ctypes.c_ulong(0)
ok = capi.CryptExportKey(kk, 0, PLAINTEXTKEYBLOB, 0, None, ctypes.byref(ln))
print("export-size", bool(ok), ln.value, flush=True)
buf = ctypes.create_string_buffer(ln.value if ok else 1)
ok2 = capi.CryptExportKey(kk, 0, PLAINTEXTKEYBLOB, 0, buf, ctypes.byref(ln)) if ok else False
print("export", bool(ok2), flush=True)
blob = bytes(buf.raw[:ln.value]) if ok2 else b""
print("blob_head", blob[:16].hex() if blob else "none", flush=True)
kk2 = ctypes.c_ulong()
ok3 = capi.CryptImportKey(hp, blob, len(blob), 0, 0, ctypes.byref(kk2)) if blob else False
print("reimport", bool(ok3), flush=True)
print("ROUNDTRIP_DONE", flush=True)
