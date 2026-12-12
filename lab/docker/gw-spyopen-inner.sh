#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocrecords 2>/dev/null; mkdir -p /var/opt/cprocsp/tmp
touch /data/config/cprocsp/config64.ini
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
/opt/cprocsp/sbin/aarch64/cpconfig -ini '\config\Parameters' -add long DisableFindReaderWindow 1 >/dev/null 2>&1
rm -f /tmp/openspy.log
rm -f /tmp/spyloaded.txt; LD_PRELOAD=/spy/spyopen.so /opt/cprocsp/sbin/aarch64/cpconfig -hardware reader -add hdimage -name 'HDD key storage' 2>&1 | head -n 6
echo LOADED; cat /tmp/spyloaded.txt 2>/dev/null || echo NOT_LOADED
echo SPYLOG; wc -l /tmp/openspy.log
grep -E "cprocsp|keys|rdr|reader|HDIMAGE|hdimage|config|var/opt|etc/opt|dsrf" /tmp/openspy.log 2>/dev/null | head -n 40
echo SPYFAIL
grep -v -E "cprocsp|keys|rdr|reader|HDIMAGE|hdimage|config|var/opt|etc/opt|dsrf" /tmp/openspy.log 2>/dev/null | head -n 20
echo SPYDONE
