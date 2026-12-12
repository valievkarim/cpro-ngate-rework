#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
cp -r /gsys/cprocsp /opt/cprocsp 2>/dev/null || true
mkdir -p /etc/opt/cprocsp /var/opt/cprocsp/keys /var/opt/cprocsp/tmp
echo "=== ldd libcsp ==="
ldd /opt/cprocsp/lib/aarch64/libcsp.so 2>&1 | grep -i "not found" | head
echo "=== ldd csptestf ==="
ldd /opt/cprocsp/bin/aarch64/csptestf 2>&1 | grep -i "not found" | head
echo "=== do minimal reg then dump config files ==="
/opt/cprocsp/sbin/aarch64/cpconfig -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
find /etc/opt/cprocsp /root -newer /etc/hostname -type f 2>/dev/null | head -n 20
find / -maxdepth 4 -name "*.ini" -newer /etc/hostname 2>/dev/null | grep -iv proc | head -n 20
