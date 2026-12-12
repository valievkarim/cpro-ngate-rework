#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
cp /etc/opt/ngate.orig/cprocsp/config64.ini /data/config/cprocsp/config64.ini
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
$S -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
$S -ini '\config\apppath' -add string librdrrndmbio_tui.so /opt/cprocsp/lib/aarch64/librdrrndmbio_tui.so >/dev/null 2>&1
$S -ini '\config\Random\Bio_tui' -add string DLL librdrrndmbio_tui.so >/dev/null 2>&1
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 2>&1 | tail -n 2
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
/usr/bin/python3 /probe/expkey.py
echo EXP_DONE
xxd /tmp/plain.blob | head -n 5 || od -A x -t x1z /tmp/plain.blob | head -n 5
