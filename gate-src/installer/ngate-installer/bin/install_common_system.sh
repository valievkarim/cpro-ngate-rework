#!/bin/bash

cleanup() {
  trap - SIGINT
  if mountpoint -q /tmp/datamnt; then
    umount /tmp/datamnt
    rm -d /tmp/datamnt
  fi
  if mountpoint -q /tmp/varmnt; then
    umount /tmp/varmnt
    rm -d /tmp/varmnt
  fi
  if mountpoint -q /tmp/bootmnt; then
    umount /tmp/bootmnt
    rm -d /tmp/bootmnt
  fi
}

handle_err() {
  echo "Error while installing common system files on line $1"
  cleanup
  exit 1
}

handle_int() {
  echo "Interrupt while installing common system files"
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

if [ $# -lt 2 ]; then
  echo "$0: not enough arguments"
  echo "Usage: $0 <device to create layout on> <update file>"
  exit 2
elif [ $# -gt 2 ]; then
  echo "$0: too many arguments"
  echo "Usage: $0 <device to create layout on> <update file>"
  exit 2
fi

INSTALLATION_DEV=$1
getinstallpartitionsprefix

if [ -f $2 ]; then
  NGATE_UPDATE_FILE=$2
else
  echo "$0: second argument doesn't point to updatefile"
  echo "Usage: $0 <device to create layout on> <update file>"
  exit 2
fi

echo -e "Creating main and secondaries ${GREEN}BOOT${NC} filesystems"
if [ "$INSTALLATION_BOOT_TYPE" = "EFI" ]; then
  mkfs.vfat ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM}
  mkfs.vfat ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM}
  mkfs.vfat ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM}
else
  mkfs.ext2 -F ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM}
  mkfs.ext2 -F ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM}
  mkfs.ext2 -F ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM}
fi
echo

echo -e "Creating ${GREEN}SWAP${NC}"
mkswap ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SWAP_PARTITION_NUM}
echo

echo -e "Creating empty ${GREEN}ROOT${NC} filesystems"
mkdir /tmp/emptydir
mksquashfs /tmp/emptydir /tmp/emptysquashfs
dd if=/tmp/emptysquashfs of=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_A_NUM}
dd if=/tmp/emptysquashfs of=${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_B_NUM}
rm -rf /tmp/emptydir /tmp/emptysquashfs
echo

echo -e "Creating ${GREEN}DATA${NC} filesystem"
mkfs.ext4 -F ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM}
echo

echo -e "Creating ${GREEN}VAR${NC} filesystem"
mkfs.ext4 -F ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_VAR_PARTITION_NUM}
echo

echo -e "Filling ${GREEN}DATA${NC} and ${GREEN}VAR${NC} filesystems"
mkdir /tmp/datamnt
mkdir /tmp/varmnt
mount ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM} /tmp/datamnt
mount ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_VAR_PARTITION_NUM} /tmp/varmnt
tar xf ${NGATE_UPDATE_FILE} -O $NGATE_DATA_FILENAME| tar xJ --numeric-owner --warning=no-timestamp -C /tmp/datamnt
tar xf ${NGATE_UPDATE_FILE} -O $NGATE_VAR_FILENAME| tar xJ --numeric-owner --warning=no-timestamp -C /tmp/varmnt

umount /tmp/varmnt
umount /tmp/datamnt
rm -d /tmp/datamnt
rm -d /tmp/varmnt

echo -e "Installing main ${GREEN}bootloader${NC}"
mkdir  /tmp/bootmnt
mount ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM} /tmp/bootmnt

PRIMARY_BOOT_FS_UUID=$(blkid -s UUID -o value ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM})
SECONDARY_BOOT_A_FS_UUID=$(blkid -s UUID -o value ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM})
SECONDARY_BOOT_B_FS_UUID=$(blkid -s UUID -o value ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM})
DATA_FS_UUID=$(blkid -s UUID -o value ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM})
VAR_FS_UUID=$(blkid -s UUID -o value ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_VAR_PARTITION_NUM})
SWAP_UUID=$(blkid -s UUID -o value ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SWAP_PARTITION_NUM})

if [ "$INSTALLATION_BOOT_TYPE" = "EFI" ]; then

  tar xf ${NGATE_UPDATE_FILE} -O $NGATE_BOOT_FILENAME|tar xJ --numeric-owner --warning=no-timestamp -C /tmp/bootmnt/

  # Create a symbolic link for used dtb file
  DTB=$(cat /proc/cmdline | awk -v RS=" " '/^used-device-tree=/ {print substr($0,18)}')
  if [ ! -z "$DTB" ]; then
    cp /tmp/bootmnt/dtb/${DTB} /tmp/bootmnt/dtb/this-platform.dtb
  fi

  # Create boot configuration for main bootloader
  mkdir -p /tmp/bootmnt/grub
  cat <<GRUBCFGEOF > /tmp/bootmnt/grub/grub.cfg
insmod part_gpt
insmod ext2
insmod fat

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

play 2000 400 4 0 1 500 4 0 1 600 4 0 1 800 6

search --fs-uuid $PRIMARY_BOOT_FS_UUID --no-floppy --set primary_boot_dev
if [ -f  (\$primary_boot_dev)/EFI/NGate/this-platform.dtb ]; then
  echo    'Loading device tree...'
  devicetree (\$primary_boot_dev)/EFI/NGate/this-platform.dtb;
fi

search --fs-uuid $DATA_FS_UUID --no-floppy --set data_dev
if [ -f  (\$data_dev)/default-boot-entry.cfg ]; then
  source (\$data_dev)/default-boot-entry.cfg;
fi

search --fs-uuid $SECONDARY_BOOT_A_FS_UUID --no-floppy --set secondary_boot_a_dev
if [ -f  (\$secondary_boot_a_dev)/grub/title.cfg ]; then
  source (\$secondary_boot_a_dev)/grub/title.cfg;
fi

search --fs-uuid $SECONDARY_BOOT_B_FS_UUID --no-floppy --set secondary_boot_b_dev
if [ -f  (\$secondary_boot_b_dev)/grub/title.cfg ]; then
  source (\$secondary_boot_b_dev)/grub/title.cfg;
fi

menuentry "Memory test" {
  linux16 (\$primary_boot_dev)/memtest.bin console=ttyS0,115200n8
}
GRUBCFGEOF

  getarchvars

  # --removable add copy of grub efi bootloader to default fallback location to make Accord happy
  # Instaling EFI bootloader twice so there will be two efi bootloaders: Default fallback and specific NGate entry.
  if [ -d /sys/firmware/efi ] && findmnt -n -o OPTIONS /sys/firmware/efi/efivars | egrep "^rw,|,rw,|,rw$"; then
    /usr/sbin/grub-install --modules="part_gpt fat" --target=${EFI_TARGET} --boot-directory=/tmp/bootmnt/ --efi-directory=/tmp/bootmnt/ --bootloader-id="NGate" --removable $INSTALLATION_DEV
    /usr/sbin/grub-install --modules="part_gpt fat" --target=${EFI_TARGET} --boot-directory=/tmp/bootmnt/ --efi-directory=/tmp/bootmnt/ --bootloader-id="NGate" $INSTALLATION_DEV
  else
    /usr/sbin/grub-install --modules="part_gpt fat" --target=${EFI_TARGET} --boot-directory=/tmp/bootmnt/ --efi-directory=/tmp/bootmnt/ --bootloader-id="NGate" --removable --no-nvram $INSTALLATION_DEV
    /usr/sbin/grub-install --modules="part_gpt fat" --target=${EFI_TARGET} --boot-directory=/tmp/bootmnt/ --efi-directory=/tmp/bootmnt/ --bootloader-id="NGate" --no-nvram $INSTALLATION_DEV
  fi

else

  tar xf ${NGATE_UPDATE_FILE} -O $NGATE_BOOT_FILENAME|tar xJ --numeric-owner --warning=no-timestamp -C /tmp/bootmnt/

  # Create boot configuration for main bootloader
  mkdir -p /tmp/bootmnt/grub
  cat <<GRUBCFGEOF > /tmp/bootmnt/grub/grub.cfg
insmod part_gpt
insmod ext2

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

play 2000 400 4 0 1 500 4 0 1 600 4 0 1 800 6

search --fs-uuid $DATA_FS_UUID --no-floppy --set data_dev
if [ -f  (\$data_dev)/default-boot-entry.cfg ]; then
  source (\$data_dev)/default-boot-entry.cfg;
fi

search --fs-uuid $SECONDARY_BOOT_A_FS_UUID --no-floppy --set secondary_boot_a_dev
if [ -f  (\$secondary_boot_a_dev)/grub/title.cfg ]; then
  source (\$secondary_boot_a_dev)/grub/title.cfg;
fi

search --fs-uuid $SECONDARY_BOOT_B_FS_UUID --no-floppy --set secondary_boot_b_dev
if [ -f  (\$secondary_boot_b_dev)/grub/title.cfg ]; then
  source (\$secondary_boot_b_dev)/grub/title.cfg;
fi

menuentry "Memory test" {
  search --fs-uuid $PRIMARY_BOOT_FS_UUID --no-floppy --set
  linux16 /memtest.bin console=ttyS0,115200n8
}
GRUBCFGEOF

  /usr/sbin/grub-install --target=i386-pc --modules="part_gpt ext2" --boot-directory=/tmp/bootmnt/ $INSTALLATION_DEV

fi

umount /tmp/bootmnt
rm -d /tmp/bootmnt


