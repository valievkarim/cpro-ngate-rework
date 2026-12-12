#!/bin/bash

checkboot () {

  if [ -d /sys/firmware/efi ]; then
    export CURRENT_BOOT_TYPE="EFI"
  else
    export CURRENT_BOOT_TYPE="BIOS"
  fi

}

checklayout () {

  if ! blkid -t PARTLABEL="GRUB"   ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_GRUB_PARTITION_NUM} || \
     ! blkid -t PARTLABEL="BOOT"   ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM} || \
     ! blkid -t PARTLABEL="BOOT_A" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM} || \
     ! blkid -t PARTLABEL="BOOT_B" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM} || \
     ! blkid -t PARTLABEL="SWAP"   ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SWAP_PARTITION_NUM} || \
     ! blkid -t PARTLABEL="ROOT_A" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_A_NUM} || \
     ! blkid -t PARTLABEL="ROOT_B" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_B_NUM} || \
     ! blkid -t PARTLABEL="DATA"   ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM} || \
     ! blkid -t PARTLABEL="VAR"    ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_VAR_PARTITION_NUM}
  then
    export NGATE_LAYOUT="not present"
    return
  fi

  if ! blkid -t TYPE="swap"        ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SWAP_PARTITION_NUM} || \
     ! blkid -t TYPE="squashfs"    ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_A_NUM} || \
     ! blkid -t TYPE="squashfs"    ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_B_NUM} || \
     ! blkid -t TYPE="ext4"        ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM} || \
     ! blkid -t TYPE="ext4"        ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_VAR_PARTITION_NUM}
  then
    export NGATE_LAYOUT="broken"
    return
  fi

  if blkid -t TYPE="vfat" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM} && \
     blkid -t TYPE="vfat" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM} && \
     blkid -t TYPE="vfat" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM}
  then
    export NGATE_LAYOUT="present"
    export NGATE_LAYOUT_TYPE="EFI"
  else
    if blkid -t TYPE="ext2" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_BOOT_PARTITION_NUM} && \
       blkid -t TYPE="ext2" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_A_NUM} && \
       blkid -t TYPE="ext2" ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_SECONDARY_BOOT_PARTITION_B_NUM}
    then
      export NGATE_LAYOUT="present"
      export NGATE_LAYOUT_TYPE="BIOS"
    else
      export NGATE_LAYOUT="broken"
    fi
  fi

}

getupdateinfo () {

  if [ ! -f ${NGATE_UPDATE_FILE} ]; then
    echo -e "${RED} Update file doesn't exist. ${NC}"
    return 1;
  fi

  if tar xf ${NGATE_UPDATE_FILE} -O type.txt version.txt >/dev/null 2>/dev/null ; then
    export UPDATE_SOFTWARE_TYPE=`tar xf ${NGATE_UPDATE_FILE} -O type.txt`
    export UPDATE_SOFTWARE_ARCH=`tar xf ${NGATE_UPDATE_FILE} -O arch.txt`
    export UPDATE_SOFTWARE_VERSION=`tar xf ${NGATE_UPDATE_FILE} -O version.txt`
  else
    echo -e "${RED} Unable to get update contents. ${NC}"
    return 1;
  fi

  if [ -z "$UPDATE_SOFTWARE_TYPE" ]; then
    echo -e "${RED} Unable to obtain type of software came with this update. ${NC}"
    return 1;
  fi

  if [ -z "$UPDATE_SOFTWARE_VERSION" ]; then
    echo -e "${RED} Unable to obtain version of software came with this update. ${NC}"
    return 1;
  fi

  return 0

}

getinstalledinfo () {

  mkdir -p /tmp/ngate-installer/root

  # First get version for software on partitions A and B
  if mount -o ro -t squashfs ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_A_NUM} /tmp/ngate-installer/root/; then
    if [ -f /tmp/ngate-installer/root/opt/ngate/version.txt ] && [ -f /tmp/ngate-installer/root/opt/ngate/type.txt ]; then
      INSTALLED_A_TYPE=`cat /tmp/ngate-installer/root/opt/ngate/type.txt`
      INSTALLED_A_VERSION=`cat /tmp/ngate-installer/root/opt/ngate/version.txt`
    elif [ "$(ls -A /tmp/ngate-installer/root/)" ]; then
      # Filesystem not empty, must be something wrong with this installation
      INSTALLED_A_TYPE="Broken installation"
      INSTALLED_A_VERSION="Broken installation"
    else
      # Empty filesystem, installed during common system installation
      INSTALLED_A_TYPE="Not installed"
      INSTALLED_A_VERSION="Not installed"
    fi
    umount /tmp/ngate-installer/root/
  else
      INSTALLED_A_TYPE="Broken installation"
      INSTALLED_A_VERSION="Broken installation"
  fi
  if mount -o ro -t squashfs ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_ROOT_PARTITION_B_NUM} /tmp/ngate-installer/root/; then
    if [ -f /tmp/ngate-installer/root/opt/ngate/version.txt ] && [ -f /tmp/ngate-installer/root/opt/ngate/type.txt ]; then
      INSTALLED_B_TYPE=`cat /tmp/ngate-installer/root/opt/ngate/type.txt`
      INSTALLED_B_VERSION=`cat /tmp/ngate-installer/root/opt/ngate/version.txt`
    elif [ "$(ls -A /tmp/ngate-installer/root/)" ]; then
      # Filesystem not empty, must be something wrong with this installation
      INSTALLED_B_TYPE="Broken installation"
      INSTALLED_B_VERSION="Broken installation"
    else
      INSTALLED_B_TYPE="Not installed"
      INSTALLED_B_VERSION="Not installed"
    fi
    umount /tmp/ngate-installer/root/
  else
    INSTALLED_B_TYPE="Broken installation"
    INSTALLED_B_VERSION="Broken installation"
  fi

}

compilelayoutdescription () {

  if [ "$NGATE_LAYOUT" = "present" ]; then

    # Correct layout present on the disk

    NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"NGate partition layout......detected, ${NGATE_LAYOUT_TYPE} type\n"

    if [ "$INSTALLED_A_TYPE" != "Broken installation" ] && [ "$INSTALLED_A_TYPE" != "Not installed" ]; then
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_A......................installed ${INSTALLED_A_TYPE}/${INSTALLED_A_VERSION} version\n"
    elif [ "$INSTALLED_A_TYPE" = "Broken installation" ]; then
      # Filesystem not empty, must be something wrong with this installation
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_A......................broken installation\n"
    elif [ "$INSTALLED_A_TYPE" = "Not installed" ]; then
      # Empty filesystem, installed during common system installation
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_A......................no installation\n"
    else
      # No data
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_A......................status unknown\n"
    fi

    if [ "$INSTALLED_B_TYPE" != "Broken installation" ] && [ "$INSTALLED_B_TYPE" != "Not installed" ]; then
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_B......................installed ${INSTALLED_B_TYPE}/${INSTALLED_B_VERSION} version\n"
    elif [ "$INSTALLED_B_TYPE" = "Broken installation" ]; then
      # Filesystem not empty, must be something wrong with this installation
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_B......................broken installation\n"
    elif [ "$INSTALLED_B_TYPE" = "Not installed" ]; then
      # Empty filesystem, installed during common system installation
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_B......................no installation\n"
    else
      # No data
      NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"ROOT_B......................status unknown\n"
    fi

  else

    # No correct NGate layout on the disk

    NGATE_LAYOUT_STATUS_TEXT=${NGATE_LAYOUT_STATUS_TEXT}"NGate partition layout......not detected\n"

  fi

  export NGATE_LAYOUT_STATUS_TEXT

}

getinstallpartitionsprefix () {

  case "$INSTALLATION_DEV" in
  *[0-9])     INSTALLATION_PARTITIONS_PREFIX="${INSTALLATION_DEV}p"
              ;;
  *)          INSTALLATION_PARTITIONS_PREFIX="${INSTALLATION_DEV}"
              ;;
  esac

}

getarchvars () {

  ARCH=$(uname -m)

  case $ARCH in
  x86_64)
    CP_ARCH=amd64
    EFI_TARGET="x86_64-efi"
    EFI_GRUB_BIN="grubx64.efi"
    ;;

  aarch64)
    CP_ARCH=aarch64
    EFI_TARGET="arm64-efi"
    EFI_GRUB_BIN="grubaa64.efi"
    ;;

  armv7l)
    CP_ARCH=arm
    EFI_TARGET="arm-efi"
    EFI_GRUB_BIN="grubarm.efi"
    ;;

  mips)
    CP_ARCH=mipsel
    ;;

  i*86)
    CP_ARCH=ia32
    EFI_TARGET="i386-efi"
    EFI_GRUB_BIN="grubia32.efi"
    ;;

  *)
    ;;

  esac

}


