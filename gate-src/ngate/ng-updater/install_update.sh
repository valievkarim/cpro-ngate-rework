#!/bin/bash

cleanup() {
  trap - SIGINT
  if mountpoint -q /tmp/rootmnt/tmp; then
    umount /tmp/rootmnt/tmp
  fi
  if mountpoint -q /tmp/rootmnt/sys; then
    umount /tmp/rootmnt/sys
  fi
  if mountpoint -q /tmp/rootmnt/proc; then
    umount /tmp/rootmnt/proc
  fi
  if mountpoint -q /tmp/rootmnt/dev; then
    umount /tmp/rootmnt/dev
  fi
  if mountpoint -q /tmp/rootmnt/run; then
    umount /tmp/rootmnt/run
  fi
  if mountpoint -q /tmp/rootmnt/boot; then
    umount /tmp/rootmnt/boot
  fi
  if mountpoint -q /tmp/rootmnt/var; then
    umount /tmp/rootmnt/var
  fi
  if mountpoint -q /tmp/rootmnt/data; then
    umount /tmp/rootmnt/data
  fi
  if mountpoint -q /tmp/rootmnt; then
    umount /tmp/rootmnt
    rm -d /tmp/rootmnt
  fi
}

handle_err() {
  echo "Error while installing update on line $1"
  cleanup
  exit 1
}

handle_int() {
  echo "Interrupt while installing update"
  cleanup
  exit 1
}

trap 'handle_err $LINENO' ERR
trap 'handle_int' SIGINT

SELF_DIR=$(dirname "$(readlink -f "$0")")
if [ -f ${SELF_DIR}/functions.sh ]; then
  . ${SELF_DIR}/functions.sh
else
  exit 1
fi

if [ $# -lt 3 ]; then
  echo "$0: not enough arguments"
  echo "Usage: $0 <device to install update on> <A or B as partitions to install> <update file>"
  exit 1
elif [ $# -gt 3 ]; then
  echo "$0: too many arguments"
  echo "Usage: $0 <device to install update on> <A or B as partitions to install> <update file>"
  exit 1
fi

INSTALLATION_DEV=$1
getinstallpartitionsprefix

INSTALLATION_BOOT_PARTITION=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM}
INSTALLATION_DATA_PARTITION=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM}
if [ "$2" = A ]; then
  INSTALLATION_ROOT_PARTITION=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_A_NUM}
  INSTALLATION_SECONDARY_BOOT_PARTITION=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM}
  INSTALLATION_ROOT_PARTITION_NUM=${INSTALLATION_ROOT_PARTITION_A_NUM}
  INSTALLATION_SECONDARY_BOOT_PARTITION_NUM=${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM}
elif [ "$2" = B ]; then
  INSTALLATION_ROOT_PARTITION=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_B_NUM}
  INSTALLATION_SECONDARY_BOOT_PARTITION=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM}
  INSTALLATION_ROOT_PARTITION_NUM=${INSTALLATION_ROOT_PARTITION_B_NUM}
  INSTALLATION_SECONDARY_BOOT_PARTITION_NUM=${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM}
else
  echo "$0: second argument doesn't looks like A or B"
  echo "Usage: $0 <device to install update on> <A or B as partitions to install> <update file>"
  exit 2
fi

if [ -f $3 ]; then
  NGATE_UPDATE_FILE=$3
else
  echo "$0: third argument doesn't point to updatefile"
  echo "Usage: $0 <device to install update on> <A or B as partitions to install> <update file>"
  exit 2
fi

echo "Creating root filesystem"
tar xf ${NGATE_UPDATE_FILE} -O $NGATE_ROOT_FILENAME|dd of=$INSTALLATION_ROOT_PARTITION

echo "Final touches"
mkdir /tmp/rootmnt
mount ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_NUM} /tmp/rootmnt
mount ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM} /tmp/rootmnt/data/
mount ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_VAR_PARTITION_NUM} /tmp/rootmnt/var/
mount ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_NUM} /tmp/rootmnt/boot/
mount -t tmpfs -o "nosuid,size=20%,mode=0755" tmpfs /tmp/rootmnt/run
mount -o bind /dev /tmp/rootmnt/dev
mount -o bind /proc /tmp/rootmnt/proc
mount -o bind /sys /tmp/rootmnt/sys
mount -t tmpfs tmpfs /tmp/rootmnt/tmp

SOFTWARE_TYPE=`cat /tmp/rootmnt/opt/ngate/type.txt`
SOFTWARE_VERSION=`cat /tmp/rootmnt/opt/ngate/version.txt`

echo "Installing secondary bootloader"

rm -rf /tmp/rootmnt/boot/*
tar xf ${NGATE_UPDATE_FILE} -O $NGATE_SECONDARY_BOOT_FILENAME|tar xJ --numeric-owner --warning=no-timestamp -C /tmp/rootmnt/boot/
tar xf ${NGATE_UPDATE_FILE} -O $NGATE_ROOT_CHECKSUM_FILENAME >/tmp/rootmnt/boot/root.checksums

PRIMARY_BOOT_FS_UUID=$(blkid -s UUID -o value $INSTALLATION_BOOT_PARTITION)
SECONDARY_BOOT_FS_UUID=$(blkid -s UUID -o value $INSTALLATION_SECONDARY_BOOT_PARTITION)
ROOT_PARTUUID=$(blkid -s PARTUUID -o value $INSTALLATION_ROOT_PARTITION)
DATA_FS_UUID=$(blkid -s UUID -o value $INSTALLATION_DATA_PARTITION)

mkdir -p /tmp/rootmnt/boot/grub/
cat <<GRUBCFGEOF > /tmp/rootmnt/boot/grub/grub.cfg
insmod gzio
insmod xzio
insmod part_gpt
insmod squash4

set timeout=5

serial --unit=0 --speed=115200 --word=8 --parity=no --stop=1
terminal_input --append serial
terminal_output --append serial

if loadfont /grub/fonts/unicode.pf2 ; then
    set gfxmode=auto
    insmod efi_gop
    insmod efi_uga
    insmod gfxterm

    if terminal_output gfxterm ; then
        terminal gfxterm
        set menu_color_normal=white/black
        set menu_color_highlight=black/light-gray
    fi
fi

search --fs-uuid $PRIMARY_BOOT_FS_UUID --no-floppy --set primary_boot_dev
if [ -f  (\$primary_boot_dev)/dtb/this-platform.dtb ]; then
  echo    'Loading device tree...'
  devicetree (\$primary_boot_dev)/dtb/this-platform.dtb;
fi

search --fs-uuid $DATA_FS_UUID --no-floppy --set data_dev
if [ -f  (\$data_dev)/initial-config.flag ]; then
    set init_target="systemd.unit=ng-initial-config.target"
fi

menuentry 'NGate (normal mode)' {
    set gfxpayload=keep
    search --fs-uuid $SECONDARY_BOOT_FS_UUID --no-floppy --set
    echo    'Loading Linux kernel ...'
    linux /vmlinuz root=PARTUUID=$ROOT_PARTUUID secondary_boot=UUID=$SECONDARY_BOOT_FS_UUID console=tty0 console=ttyS0,115200n8 mitigations=off \$init_target
    echo    'Loading initial ramdisk ...'
    initrd /initrd.img
}
GRUBCFGEOF

SOFTWARE_MENU_ENTRY_NAME="NGate ${SOFTWARE_TYPE} ${SOFTWARE_VERSION} (installed on partitions $2)"

if [ "$INSTALLATION_BOOT_TYPE" = "EFI" ]; then

  getarchvars

  cat <<TITLEEOF > /tmp/rootmnt/boot/grub/title.cfg
  menuentry '${SOFTWARE_MENU_ENTRY_NAME}' {
    search --fs-uuid $SECONDARY_BOOT_FS_UUID --no-floppy --set
    chainloader '/EFI/NGate$2/${EFI_GRUB_BIN}'
  }
TITLEEOF

# In case we need to minimize space consumption it is possible to limit instaled grub modules/locales/fonts
#  chroot /tmp/rootmnt /usr/sbin/grub-install --target=${EFI_TARGET} --boot-directory=/boot/ --efi-directory=/boot/ --bootloader-id="NGate$2" --install-modules "normal echo linux part_gpt part_msdos fat ext2 squash4 search search_fs_file search_fs_uuid search_label" --locales="" --fonts="" --no-nvram $INSTALLATION_SECONDARY_BOOT_PARTITION
  chroot /tmp/rootmnt /usr/sbin/grub-install --target=${EFI_TARGET} --boot-directory=/boot/ --efi-directory=/boot/ --bootloader-id="NGate$2" --no-nvram $INSTALLATION_SECONDARY_BOOT_PARTITION

else

  cat <<TITLEEOF > /tmp/rootmnt/boot/grub/title.cfg
  menuentry '${SOFTWARE_MENU_ENTRY_NAME}' {
    search --fs-uuid $SECONDARY_BOOT_FS_UUID --no-floppy --set
    chainloader +1
  }
TITLEEOF

  chroot /tmp/rootmnt /usr/sbin/grub-install --target=i386-pc --force $INSTALLATION_SECONDARY_BOOT_PARTITION

fi

echo "set default='${SOFTWARE_MENU_ENTRY_NAME}'" > /tmp/rootmnt/data/default-boot-entry.cfg
echo "$SOFTWARE_VERSION" > /tmp/rootmnt/data/default-boot-version.txt

umount /tmp/rootmnt/tmp
umount /tmp/rootmnt/sys
umount /tmp/rootmnt/proc
umount /tmp/rootmnt/dev
umount /tmp/rootmnt/run
umount /tmp/rootmnt/boot
umount /tmp/rootmnt/var
umount /tmp/rootmnt/data
umount /tmp/rootmnt
rm -d /tmp/rootmnt

