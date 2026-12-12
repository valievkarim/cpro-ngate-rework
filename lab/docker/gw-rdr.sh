#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
B=/opt/cprocsp/bin/aarch64
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
cp /etc/opt/ngate.orig/cprocsp/config64.ini /data/config/cprocsp/config64.ini
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
$S -hardware reader -add hdimage -name 'HDD key storage' 2>&1 | tail -n 2
echo VIEW_READERS
$S -hardware reader -view 2>&1 | head -n 15
echo ENUM_CONT
$B/csptest -keyset -enum_cont -provtype 80 2>&1 | head -n 15
