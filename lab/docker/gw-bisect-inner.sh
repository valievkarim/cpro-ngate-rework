#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
B=/opt/cprocsp/bin/aarch64
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
echo CASE_A_bare
/usr/bin/python3 -c "import ctypes; c=ctypes.CDLL('libcapi10.so.4'); h=ctypes.c_ulong(); r=c.CryptAcquireContextA(ctypes.byref(h),None,None,80,0xF0000000); k=ctypes.c_ulong(); print('genkey:', bool(c.CryptGenKey(h,0x660E,0,ctypes.byref(k))))"
echo CASE_B_seededconfig
cp /etc/opt/ngate.orig/cprocsp/config64.ini /data/config/cprocsp/config64.ini
/usr/bin/python3 -c "import ctypes; c=ctypes.CDLL('libcapi10.so.4'); h=ctypes.c_ulong(); r=c.CryptAcquireContextA(ctypes.byref(h),None,None,80,0xF0000000); k=ctypes.c_ulong(); print('genkey:', bool(c.CryptGenKey(h,0x660E,0,ctypes.byref(k))))"
echo CASE_C_seeded_plus_reader
$S -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
/usr/bin/python3 -c "import ctypes; c=ctypes.CDLL('libcapi10.so.4'); h=ctypes.c_ulong(); r=c.CryptAcquireContextA(ctypes.byref(h),None,None,80,0xF0000000); k=ctypes.c_ulong(); print('genkey:', bool(c.CryptGenKey(h,0x660E,0,ctypes.byref(k))))"
echo BISECT_DONE
