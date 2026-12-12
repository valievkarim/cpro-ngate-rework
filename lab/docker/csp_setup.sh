#!/bin/bash
# CSP 5.0 aarch64 registration in a clean container (from linuxbuh postinst + gate defaults)
set -x
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
cp -r /gsys/cprocsp /opt/cprocsp 2>/dev/null || true
mkdir -p /etc/opt/cprocsp /var/opt/cprocsp/keys /var/opt/cprocsp/tmp /var/opt/cprocsp/dsrf/db1 /var/opt/cprocsp/dsrf/db2 /var/opt/cprocsp/users
$S -hardware reader -add hdimage -name 'HDD key storage' 2>&1 | tail -n 1
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 2>&1 | tail -n 1
$S -ini '\config\apppath' -add string libcsp.so /opt/cprocsp/lib/aarch64/libcsp.so 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Function Table Name' CPCSP_GetFunctionTable 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add long Type 80 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider Types\Type 080' -add string 'TypeName' 'GOST R 34.10-2012 (256) Signature with Diffie-Hellman Key Exchange' 2>&1 | tail -n 1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' 2>&1 | tail -n 1
$S -defprov -view -provtype 80 2>&1 | tail -n 6
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA 2>&1 | tail -n 2
$S -license -view 2>&1 | tail -n 6
echo "=== keygen GOST 2012-256 container ==="
B=/opt/cprocsp/bin/aarch64
$B/csptestf -keyset -newkeyset -cont '\\.\HDIMAGE\gatetest' -provtype 80 2>&1 | tail -n 8
echo "=== cryptcp creatcert help ==="
$B/cryptcp -creatcert -h 2>&1 | head -n 60
