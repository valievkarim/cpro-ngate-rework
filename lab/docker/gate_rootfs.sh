#!/bin/bash
# Extract official gateway rootfs from ISO on t27.
set -u
L=/home/karim/cpro-ngate-lab
sudo -n apt-get update -qq && sudo -n apt-get install -y -qq squashfs-tools p7zip-full xz-utils > /dev/null 2>&1 || true
which unsquashfs 7z || { echo NEED_TOOLS; exit 2; }
cd $L
mkdir -p iso-mnt rootfs-tmp
7z x -o$L/iso-mnt $L/iso/installer-gate-1.0-R2-1-20221010-arm64.iso live/filesystem.squashfs > /dev/null 2>&1
ls -la $L/iso-mnt/live/ | head
echo UNSQUASH1
unsquashfs -f -d $L/live-root $L/iso-mnt/live/filesystem.squashfs > /dev/null 2>&1
ls $L/live-root/opt/ 2>&1 | head
echo UNTAR
mkdir -p $L/upd && tar -xf $L/live-root/opt/ngate-update.tar -C $L/upd
ls -la $L/upd/ | head
echo UNSQUASH2
unsquashfs -f -d $L/gate-root $L/upd/ngate-root.squashfs > /dev/null 2>&1
echo GATE_ROOT
du -sh $L/gate-root 2>&1
ls $L/gate-root/ 2>&1 | head -n 25
ls $L/gate-root/opt/ 2>&1 | head -n 25
