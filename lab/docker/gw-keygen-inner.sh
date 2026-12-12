#!/bin/bash
# Try real CryptoPro key diversification inside the gateway image.
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
B=/opt/cprocsp/bin/aarch64
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
$S -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 >/dev/null 2>&1
$S -ini '\config\apppath' -add string libcsp.so /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Function Table Name' CPCSP_GetFunctionTable >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add long Type 80 >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider Types\Type 080' -add string 'TypeName' 'GOST' >/dev/null 2>&1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA 2>&1 | tail -n 1
echo TRY_KEYGEN
$B/csptest -keyset -newkeyset -cont '\\.\HDIMAGE\mctest' -provtype 80 -silent 2>&1 | tail -n 5
echo TRY_CERTOOL_KEYGEN
/opt/cprocsp/bin/aarch64/csptest -keyset -newkeyset -cont '\\.\HDIMAGE\mc_cookie' -provtype 80 -silent 2>&1 | tail -n 5
echo DONE
