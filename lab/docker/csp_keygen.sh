#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
B=/opt/cprocsp/bin/aarch64
cp -r /gsys/cprocsp /opt/cprocsp 2>/dev/null || true
mkdir -p /etc/opt/cprocsp /var/opt/cprocsp/keys /var Diplomat 2>/dev/null; mkdir -p /var/opt/cprocsp/tmp
# re-register quickly (fresh container each run)
/opt/cprocsp/sbin/aarch64/cpconfig -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
/opt/cprocsp/sbin/aarch64/cpconfig -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt://cprocsp 2>/dev/null; true
