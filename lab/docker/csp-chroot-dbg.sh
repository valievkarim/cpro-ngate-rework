#!/bin/bash
# chroot + host strace of CSP keygen (reader pre-registered).
set -u
G=/home/karim/cpro-ngate-lab/gate-root
sudo -n umount -l $G/proc $G/sys $G/dev 2>/dev/null || true
sudo -n mount -t proc proc $G/proc
sudo -n mount -t sysfs sysfs $G/sys
sudo -n mount --bind /dev $G/dev
sudo -n mkdir -p $G/data/config/cprocsp $G/var/opt/cprocsp/keys/root $G/var/opt/cprocsp/tmp
sudo -n cp $G/etc/opt/ngate.orig/cprocsp/config64.ini $G/data/config/cprocsp/config64.ini
sudo -n chroot $G /opt/cprocsp/sbin/aarch64/cpconfig -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1
sudo -n chroot $G /opt/cprocsp/sbin/aarch64/cpconfig -hardware reader -add hdimage -name 'HDD key storage' >/dev/null 2>&1
sudo -n chroot $G /opt/cprocsp/sbin/aarch64/cpconfig -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
echo SETUP_DONE
sudo -n strace -f -o /home/karim/cpro-ngate-lab/logs/csp-keygen2.trace chroot $G /opt/cprocsp/bin/aarch64/csptest -keyset -newkeyset -cont '\\.\HDIMAGE\keydbg2' -provtype 80 2>&1 | tail -n 3
echo TRACE_WRITTEN
grep -E "keys/root|urandom|random|openat.*keys|mkdir|GenKey|open.*OOO" /home/karim/cpro-ngate-lab/logs/csp-keygen2.trace | grep -v -E "locale|ld\.so|libc\.|libm|libpthread|libdl|librt|libstd|libgcc|nss_|resolv" | head -n 40
sudo -n umount -l $G/proc $G/sys $G/dev 2>/dev/null || true
echo CHROOT_DONE
