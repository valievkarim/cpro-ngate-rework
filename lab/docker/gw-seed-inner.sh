#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
B=/opt/cprocsp/bin/aarch64
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
cp /etc/opt/ngate.orig/cprocsp/config64.ini /data/config/cprocsp/config64.ini
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
$S -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
$S -ini '\config\apppath' -add string librdrrndmbio_tui.so /opt/cprocsp/lib/aarch64/librdrrndmbio_tui.so >/dev/null 2>&1
$S -ini '\config\Random\Bio_tui' -add string DLL librdrrndmbio_tui.so >/dev/null 2>&1
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 2>&1 | tail -n 2
echo FULL_KEYGEN
$B/csptest -keyset -newkeyset -cont '\\.\HDIMAGE\seedtest' -provtype 80 2>&1 | head -n 30
echo KEYS_DIR
ls -la /var/opt/cprocsp/keys/root/ 2>&1 | head
echo DONE
