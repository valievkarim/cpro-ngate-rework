#!/bin/bash
apt-get update -qq && apt-get install -y -qq squashfs-tools p7zip-full xz-utils >/dev/null 2>&1
cd /work
7z x -o/tmp/iso installer-gate-1.0-R2-1-20221010-arm64.iso live/filesystem.squashfs >/dev/null 2>&1
unsquashfs -f -d /tmp/g2 /tmp/iso/live/filesystem.squashfs >/dev/null 2>&1
mkdir -p /tmp/upd && tar -xf /tmp/g2/opt/ngate-update.tar -C /tmp/upd 2>/dev/null
unsquashfs -f -d /tmp/gr /tmp/upd/ngate-root.squashfs >/dev/null 2>&1
G=/tmp/gr
echo "=== gate openssl ==="
$G/usr/bin/openssl version 2>&1 | head -n 2
echo "=== engines dir ==="
ls $G/usr/lib/aarch64-linux-gnu/engines-1.1/ 2>&1 | head -n 20
echo "=== gate openssl engine list ==="
$G/usr/bin/openssl engine 2>&1 | head -n 20
echo "=== siteCertificates template ==="
cat $G/opt/nginx/templates/siteCertificates.conf 2>&1 | head -n 70
