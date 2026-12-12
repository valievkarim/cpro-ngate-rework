#!/bin/bash
# CSP registration with the appliance's real /data layout.
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys /var/opt/cprocsp/tmp /var/opt/cprocsp/dsrf/db1 /var/opt/cprocsp/dsrf/db2 /var/opt/cprocsp/users
$S -hardware reader -add hdimage -name 'HDD key storage' 2>&1 | tail -n 2
$S -hardware rndm -add bio_tui -name 'Text bio random' -level 5 2>&1 | tail -n 2
$S -ini '\config\apppath' -add string libcsp.so /opt/cprocsp/lib/aarch64/libcsp.so 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Function Table Name' CPCSP_GetFunctionTable 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add long Type 80 2>&1 | tail -n 1
$S -ini '\cryptography\Defaults\Provider Types\Type 080' -add string 'TypeName' 'GOST R 34.10-2012 (256)' 2>&1 | tail -n 1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' 2>&1 | tail -n 1
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA 2>&1 | tail -n 2
echo CSP_REG_DONE
/opt/ngate/sbin/ng-directory-service --config-check-only -C /gwconf/configuration.json 2>&1 | head -n 20
echo DONE
