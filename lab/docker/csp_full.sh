#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
B=/opt/cprocsp/bin/aarch64
cp -r /gsys/cprocsp /opt/cprocsp 2>/dev/null || true
mkdir -p /etc/opt/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/keys/Administrator /var/opt/cprocsp/tmp
chmod 1777 /var/opt/cprocsp/keys
mkdir -p /var/opt/cprocsp/users
chmod 1777 /var/opt/cprocsp/users
$S -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 >/dev/null 2>&1
reg() {
  $S -ini "\\cryptography\\Defaults\\provider\\$1" -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
  $S -ini "\\cryptography\\Defaults\\provider\\$1" -add string 'Function Table Name' CPCSP_GetFunctionTable >/dev/null 2>&1
  $S -ini "\\cryptography\\Defaults\\provider\\$1" -add long Type $2 >/dev/null 2>&1
  $S -defprov -setdef -provtype $2 -provname "$1" >/dev/null 2>&1
}
reg 'Crypto-Pro GOST R 34.10-2001 KC1 CSP' 75
reg 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' 80
reg 'Crypto-Pro GOST R 34.10-2012 KC1 Strong CSP' 81
$S -ini '\cryptography\Defaults\Provider Types\Type 075' -add string 'TypeName' 'GOST R 34.10-2001 Signature with Diffie-Hellman Key Exchange' >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider Types\Type 080' -add string 'TypeName' 'GOST R 34.10-2012 (256) Signature with Diffie-Hellman Key Exchange' >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider Types\Type 081' -add string 'TypeName' 'GOST R 34.10-2012 (512) Signature with Diffie-Hellman Key Exchange' >/dev/null 2>&1
$S -ini '\config\apppath' -add string 'libcapi10.so' /opt/cprocsp/lib/aarch64/libcapi10.so >/dev/null 2>&1
$S -ini '\config\apppath' -add string 'librdrfat12.so' /opt/cprocsp/lib/aarch64/librdrfat12.so >/dev/null 2>&1
$S -ini '\config\apppath' -add string 'librdrdsrf.so' /opt/cprocsp/lib/aarch64/librdrdsrf.so >/dev/null 2>&1
$S -ini '\config\apppath' -add string 'libcpui.so' /opt/cprocsp/lib/aarch64/libcpui.so >/dev/null 2>&1
$S -ini '\config\apppath' -add string 'librdrrndmbio_tui.so' /opt/cprocsp/lib/aarch64/librdrrndmbio_tui.so >/dev/null 2>&1
$S -ini '\config\apppath' -add string 'libcsp.so' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\config\apppath' -add string 'libcapi20.so' /opt/cprocsp/lib/aarch64/libcapi20.so >/dev/null 2>&1
$S -ini '\config\Random\Bio_tui' -add string DLL librdrrndmbio_tui.so >/dev/null 2>&1
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
$S -defprov -view -provtype 75 2>&1 | tail -n 4
$S -defprov -view -provtype 80 2>&1 | tail -n 4
echo '=== keygen 2012-256 ==='
$B/csptestf -keyset -newkeyset -cont '\\.\HDIMAGE\gatetest' -provtype 80 -silent 2>&1 | tail -n 8
echo '=== minica help ==='
$B/csptest -minica 2>&1 | head -n 30
