#!/usr/bin/env python3
import ctypes, struct
capi = ctypes.CDLL('libcapi10.so.4')
CRYPT_VERIFYCONTEXT = 0xF0000000
hp = ctypes.c_ulong()
assert capi.CryptAcquireContextA(ctypes.byref(hp), None, None, 80, CRYPT_VERIFYCONTEXT)
kk = ctypes.c_ulong()
assert capi.CryptGenKey(hp, 0x660E, 0, ctypes.byref(kk)), 'genkey failed'
print('genkey ok', flush=True)
ln = ctypes.c_ulong(0)
ok = capi.CryptExportKey(kk, 0, 1, 0, None, ctypes.byref(ln))
print('export-size', bool(ok), ln.value, flush=True)
buf = ctypes.create_string_buffer(ln.value if ok else 64)
ok = capi.CryptExportKey(kk, 0, 1, 0, buf, ctypes.byref(ln)) if ok else False
print('export', bool(ok), flush=True)
open('/tmp/plain.blob','wb').write(bytes(buf.raw[:ln.value]) if ok else b'')
print('wrote', ln.value if ok else 0, flush=True)
