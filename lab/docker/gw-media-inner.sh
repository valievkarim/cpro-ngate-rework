#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
B=/opt/cprocsp/bin/aarch64
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
$S -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 >/dev/null 2>&1
for p in 75 80 81; do
  $S -ini "\cryptography\Defaults\Provider\P$p" -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
  $S -ini "\cryptography\Defaults\Provider\P$p" -add string 'Function Table Name' CPCSP_GetFunctionTable >/dev/null 2>&1
done
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Function Table Name' CPCSP_GetFunctionTable >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add long Type 80 >/dev/null 2>&1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
echo READERS
$S -hardware reader -view 2>&1 | head -n 20
echo MEDIA_TEST
for media in HDIMAGE FLASH REGISTRY; do
  echo "--- $media ---"
  $B/csptest -keyset -newkeyset -cont "\\.\$media\mctest1" -provtype 80 -silent 2>&1 | grep -E "Error|OK|error" | head -n 3
done
echo DONE
