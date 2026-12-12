#!/bin/bash
# Brute-force cookie key blob format against --config-check-only.
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
$S -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 >/dev/null 2>&1
$S -ini '\config\apppath' -add string libcsp.so /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Function Table Name' CPCSP_GetFunctionTable >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add long Type 80 >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider Types\Type 080' -add string 'TypeName' 'GOST' >/dev/null 2>&1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
cp /gwconf/configuration.json /etc/opt/ngate/ngconfig/current/configuration/configuration.json 2>/dev/null || (mkdir -p /etc/opt/ngate/ngconfig/current/configuration && cp /gwconf/configuration.json /etc/opt/ngate/ngconfig/current/configuration/configuration.json)
mkdir -p /tmp/k
for v in pt660E32 pt661E_32 pt8034_32 pt801F_32 pt8021_32 pt660E64 raw32b64; do
  /usr/bin/python3 /mk.py "$v" 2>/dev/null
  cp /tmp/k/cookie.json /tmp/k/session.json /tmp/k/header.json 2>/dev/null || true
  mkdir -p /etc/opt/ngate/ng-config-data
  cp /tmp/k/*.json /etc/opt/ngate/ng-config-data/ 2>/dev/null
  echo "=== $v ==="
  /opt/ngate/sbin/ng-directory-service --config-check-only -C /gwconf/configuration.json --cookie-key-file /tmp/k/cookie.json 2>&1 | grep -E "fatal|Fatal|error|Error" | head -n 3
done
echo KEYFMT_DONE
