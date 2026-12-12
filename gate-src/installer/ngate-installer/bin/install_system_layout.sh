#!/bin/bash

cleanup() {
  trap - SIGINT
}

handle_err() {
  echo "Error while creating system layout on line $1"
  cleanup
  exit 1
}

handle_int() {
  echo "Interrupt while creating system layout"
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

if [ $# -lt 1 ]; then
  echo "$0: not enough arguments"
  echo "Usage: $0 <device to create layout on>"
  exit 2
elif [ $# -gt 1 ]; then
  echo "$0: too many arguments"
  echo "Usage: $0 <device to create layout on>"
  exit 2
fi

INSTALLATION_DEV=$1
getinstallpartitionsprefix

echo
echo "${YELLOW}*** Creating partitions ***${NC}"

if [ "$INSTALLATION_BOOT_TYPE" = "EFI" ]; then
  parted --script $INSTALLATION_DEV --align optimal -- mklabel gpt \
    mkpart primary 2048s 2MiB \
    name 1 GRUB \
    set 1 bios_grub on \
    set 1 boot on \
    mkpart primary fat32 2Mib 50MiB \
    name 2 BOOT \
    mkpart primary fat32 50MiB 150MiB \
    name 3 BOOT_A \
    mkpart primary fat32 150MiB 250MiB \
    name 4 BOOT_B \
    mkpart primary linux-swap 250MiB 10% \
    name 5 SWAP \
    mkpart primary 10% 30% \
    name 6 ROOT_A \
    mkpart primary 30% 50% \
    name 7 ROOT_B \
    mkpart primary ext4 50% 70% \
    name 8 DATA \
    mkpart primary ext4 70% 100% \
    name 9 VAR
else
  parted --script $INSTALLATION_DEV --align optimal -- mklabel gpt \
    mkpart primary 2048s 2MiB \
    name 1 GRUB \
    set 1 bios_grub on \
    set 1 legacy_boot on \
    mkpart primary ext2 2Mib 50MiB \
    name 2 BOOT \
    mkpart primary ext2 50MiB 150MiB \
    name 3 BOOT_A \
    mkpart primary ext2 150MiB 250MiB \
    name 4 BOOT_B \
    mkpart primary linux-swap 250MiB 10% \
    name 5 SWAP \
    mkpart primary 10% 30% \
    name 6 ROOT_A \
    mkpart primary 30% 50% \
    name 7 ROOT_B \
    mkpart primary ext4 50% 70% \
    name 8 DATA \
    mkpart primary ext4 70% 100% \
    name 9 VAR \
    disk_toggle pmbr_boot
fi

echo "${YELLOW}*** Created partition table ***${NC}"
parted --script $INSTALLATION_DEV print
echo "${YELLOW}*** Partition table end ***${NC}"
echo

# Let kernel recognize changed partions table
sleep 1
