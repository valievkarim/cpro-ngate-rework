#!/bin/bash

cleanup() {
  if mountpoint -q /tmp/ngate-installer/data; then
    umount /tmp/ngate-installer/data
    rm -d /tmp/ngate-installer/data
  fi
  if mountpoint -q /tmp/ngate-installer/root; then
    umount /tmp/ngate-installer/root
    rm -d /tmp/ngate-installer/root
  fi
  trap - SIGINT
  if [ "$HOSTNAME" = "ngate-installer" ]; then
    echo "Shutting down NGate Installer"
    /bin/systemctl reboot
  fi
}

handle_err() {
  dialog --clear --title "Installation aborted" --msgbox "\n Error occurred.\n Exiting..." 9 26
  echo "Error on line $1"
  cleanup
  exit 1
}

handle_int() {
  dialog --clear --title "Installation aborted" --msgbox "\n User request.\n Exiting..." 9 26
  echo "Interrupted"
  cleanup
  exit 0
}

# Check for debug case. Remove later.
case " $(cat /proc/cmdline) " in
*\ ngdebug\ *)
        /bin/bash
        ;;
*\ ngignoretype\ *)
        IGNORE_TYPE=yes
        ;;
esac

trap 'handle_err $LINENO' ERR
trap 'handle_int' SIGINT

check_checksums()
{
  dialog --clear --defaultno --yesno "\n\nDo you want to verify installation media?" 11 45
  if [ $? -eq 1 ]; then 
    return 0
  fi
  
  EXIT_STATUS=0
  DISK_ROOT=/run/live/medium
  CPVERIFY=$DISK_ROOT/bin/cpverify
  COUNTER=0
  CHECKSUMSFILE=$DISK_ROOT/ngate-installer.sum
  COUNT=`cat $CHECKSUMSFILE | wc -l`
  INCREMENT=$(( 100 / $COUNT ))
  
  if [ $INCREMENT -eq 0 ]; then
    INCREMENT=1
  fi
  
  if [ ! -f $CHECKSUMSFILE ]; then
    dialog --clear --title "Error" --msgbox "\nInstaller filesystem consistency check failed as file with checksums can't be found." 11 45
    return 2
  fi

  cat $CHECKSUMSFILE | (while read CHECKSUM FILENAME; do
    (( COUNTER+=$INCREMENT )) 
    echo $COUNTER | dialog --gauge "Verifying: ${FILENAME}" 10 70 0
    $CPVERIFY "${DISK_ROOT}${FILENAME}" -alg GR3411_2012_256 $CHECKSUM > /dev/null 2>&1
    if [ $? -ne 0 ]; then
      EXIT_STATUS=1
    fi
  done; 
  if [ $EXIT_STATUS -eq 0 ]; then
    dialog --clear --title "Info" --msgbox "\nThe verification succeeded." 11 45
  fi
  return $EXIT_STATUS)
}


getinstalldevice () {

  if [ "$HOSTNAME" = "ngate-installer" ]; then
    IFS=$'\n'
    DISKS=()
    ALLOWED_DISKS=($(lsblk -ibPo KNAME,TYPE,SIZE | perl -n -e'if(/KNAME="(\w*)".+TYPE="disk".+SIZE="(.*)"/) { if($2 > 8000000000) { print "/dev/".$1."\n" } }'))
    if [ ${#ALLOWED_DISKS[*]} -gt 0 ]; then
      DISKS=($(lsblk -iPo KNAME,TYPE,SIZE,MODEL,SERIAL ${ALLOWED_DISKS[@]}| perl -n -e'if(/KNAME="(\w*)".+TYPE="disk".+SIZE="(.*)".+MODEL="(.*)".+SERIAL="(.*)"/) { if($3 eq "") { $disk = "Unknown disk"; } else { $disk = $3; } if( $4 eq "" ) { $sn = ""; } else { $sn = " \t(SN:".$4.")"; } print $1."\n".$disk." ".$2.$sn."\n" }'))
    fi
    unset IFS
  else
    DISKS=('loop10' 'Virtual device for vmware disk file')
  fi

  DISKS_NUM=${#DISKS[*]}
  if [ $DISKS_NUM -gt 0 -a $((DISKS_NUM%2)) -eq 0 ]; then
    tempfile=`mktemp 2>/dev/null` || tempfile=/tmp/installer.tmp.$$
    dialog --clear --title "Choose disk" --menu "\nChoose which disk NGate should be installed on.\n \n" 0 0 0 "${DISKS[@]}" 2> $tempfile
    retval=$?
    export INSTALLATION_DEV=/dev/`cat $tempfile`
    rm -f $tempfile

    case $retval in
    0)
      ;;
    1|255)
      return 1
      ;;
    esac
    return 0
  else
    dialog --clear --title "No disks" --msgbox "\nNo acceptable disks found.\nPlease make sure at least one disk bigger\nthan 8GB present in the system." 11 45
    echo -e "${RED} Unable to obtain disks available for install. ${NC}"
    return 2
  fi

}

getinstallpartition () {

  if ! getupdateinfo ; then
    echo -e "${RED} Broken update package detected. ${NC}"
    return 2
  fi

  INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"This update version ${UPDATE_SOFTWARE_TYPE}/${UPDATE_SOFTWARE_ARCH}/${UPDATE_SOFTWARE_VERSION}\n\n"
  INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"Choosed disk $INSTALLATION_DEV to install on.\n\n"

  # Get information about installer boot type and layout on the disk
  checkboot
  checklayout
  getinstalledinfo
  compilelayoutdescription

  INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"Current disk status:\n"${NGATE_LAYOUT_STATUS_TEXT}

  if [ "$NGATE_LAYOUT" = "present" ]; then

    # Correct layout present on the disk

    mkdir -p /tmp/ngate-installer/data

    # if [ "$NGATE_LAYOUT_TYPE" = "BIOS" ] && [ "$CURRENT_BOOT_TYPE" = "BIOS" ]; then
    if [ "$UPDATE_SOFTWARE_TYPE" != "$INSTALLED_A_TYPE" ] && [ "$IGNORE_TYPE" != "yes" ] && [ "$INSTALLED_A_TYPE" != "Broken installation" ] && [ "$INSTALLED_A_TYPE" != "Not installed" ]; then

      # Partitions A has installed software of a different kind. Only full reinstall should be available

      UPDATE_PARTITION="A"
      INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nDifferent kind of installed software detected on partitions A.\nOnly full reinstall allowed.\n"
      INSTALLATION_TYPES=('full' "Clean reinstall")

    elif [ "$UPDATE_SOFTWARE_TYPE" != "$INSTALLED_B_TYPE" ] && [ "$IGNORE_TYPE" != "yes" ] && [ "$INSTALLED_B_TYPE" != "Broken installation" ] && [ "$INSTALLED_B_TYPE" != "Not installed" ]; then

      # Partitions B has installed software of a different kind. Only full reinstall should be available

      UPDATE_PARTITION="A"
      INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nDifferent kind of installed software detected on partitions B.\nOnly full reinstall allowed.\n"
      INSTALLATION_TYPES=('full' "Clean reinstall")

    elif mount -t ext4 ${INSTALLATION_PARTITIONS_PREFIX}${INSTALLATION_DATA_PARTITION_NUM} /tmp/ngate-installer/data/; then

      if { [ "$UPDATE_SOFTWARE_TYPE" != "$INSTALLED_A_TYPE" ] || [ "$UPDATE_SOFTWARE_TYPE" != "$INSTALLED_B_TYPE" ]; } && [ "$IGNORE_TYPE" = "yes" ]; then
        INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nDifferent kind of installed software detected but ignored by request.\n"
      fi

      # Check for active partitions setup on DATA, if no DATA can be mounted only full reinstall
      # Check if same software version already installed

      if [ "$UPDATE_SOFTWARE_VERSION" = "$INSTALLED_A_VERSION" ] || [ "$UPDATE_SOFTWARE_VERSION" = "$INSTALLED_B_VERSION" ]; then

        # Same software already installed on partitions. Allow update in same place.
        if [ "$UPDATE_SOFTWARE_VERSION" = "$INSTALLED_A_VERSION" ]; then
          UPDATE_PARTITION="A"
        else
          UPDATE_PARTITION="B"
        fi

        INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nSame software version currently set on partitions ${UPDATE_PARTITION}.\nPartitions ${UPDATE_PARTITION} set as a target for software refresh\n"
        INSTALLATION_TYPES=('update' "Update partitions ${UPDATE_PARTITION} with a same software (configuration kept)" 'full' "Clean reinstall (configuration will be erased)")

      else

        ACTIVE_SOFTWARE_VERSION=`cat /tmp/ngate-installer/data/default-boot-version.txt`

        # We have a new software in this update. Set inactive target in same place.

        if [ "$ACTIVE_SOFTWARE_VERSION" = "$INSTALLED_A_VERSION" ]; then
          INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nPartitions A currently set as active.\n"
          UPDATE_PARTITION="B"
        elif  [ "$ACTIVE_SOFTWARE_VERSION" = "$INSTALLED_B_VERSION" ]; then
          INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nPartitions B currently set as active.\n"
          UPDATE_PARTITION="A"
        else
          INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nNone of partitions are currently set as active.\n"
          UPDATE_PARTITION="A"
        fi

        INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"Partitions ${UPDATE_PARTITION} set as a target for installing of new software update\n"
        INSTALLATION_TYPES=('update' "Install update with a new software onto partitions ${UPDATE_PARTITION} (configuration kept)" 'full' "Clean reinstall (configuration will be erased)")

      fi

      umount /tmp/ngate-installer/data/

    else

      # No correct DATA partition on the disk

      UPDATE_PARTITION="A"
      INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nNo installed software detected on any partitions.\nOnly full reinstall allowed.\n"
      INSTALLATION_TYPES=('full' "Clean install")

    fi

  else

    # No correct NGate layout on the disk

    UPDATE_PARTITION="A"
    INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nNo installed software detected on disk.\nOnly full reinstall allowed.\n"
    INSTALLATION_TYPES=('full' "Clean install")

  fi

  INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}" \n"

  tempfile=`mktemp 2>/dev/null` || tempfile=/tmp/installer.tmp.$$
  dialog --clear --title "Choose installation type" --menu "\n${INSTALLATION_STATUS_TEXT}" 0 0 0 "${INSTALLATION_TYPES[@]}" 2> $tempfile

  retval=$?
  export INSTALLATION_TYPE=`cat $tempfile`
  rm -f $tempfile

  if [ "$INSTALLATION_TYPE" = "full" ]; then
    UPDATE_PARTITION="A"
  fi

  case $retval in
  1|255)
    return 1
    ;;
  esac

  return 0;
}

getboottype () {

  if [ "$CURRENT_BOOT_TYPE" = "EFI" ]; then

    ARCH=$(uname -m)

    if [ "$ARCH" = "x86_64" ]; then
      INSTALLATION_BOOT_TYPES=('BIOS' "Legacy type booting process" 'EFI' "EFI type booting process")
      tempfile=`mktemp 2>/dev/null` || tempfile=/tmp/installer.tmp.$$
      dialog --clear --title "Choose installation boot type" --notags --default-item 'EFI' --menu "\nChoose which boot type should be used\n \n" 0 0 0 "${INSTALLATION_BOOT_TYPES[@]}" 2> $tempfile

      retval=$?
      export INSTALLATION_BOOT_TYPE=`cat $tempfile`
      rm -f $tempfile

      case $retval in
      1|255)
        return 1
        ;;
      esac

    else

      export INSTALLATION_BOOT_TYPE="EFI"

    fi

  else

    export INSTALLATION_BOOT_TYPE="BIOS"

  fi

}



SELF_DIR=$(dirname "$(readlink -f "$0")")
if [ -f ${SELF_DIR}/set_common.sh ] && [ -f ${SELF_DIR}/functions.sh ]; then
  . ${SELF_DIR}/set_common.sh
  . ${SELF_DIR}/functions.sh
else
  echo -e "${RED} Support scripts not found, can't continue ${NC}"
fi

if [ $# -eq 0 ]; then
  export NGATE_UPDATE_FILE=/opt/ngate-update.tar
elif [ $# -eq 1 ]; then
  NGATE_UPDATE_FILE=$1
elif [ $# -gt 1 ]; then
  echo "$0: too many arguments"
  echo "Usage: $0 (<update file>)"
  exit 1
fi


## Delay operation a little so text console size will be expanded
#if [ "$HOSTNAME" = "ngate-installer" ]; then
#  # Let's wait for a little while so systemd finish all hardware oriented services
#  sleep 1
#fi

if ! check_checksums; then
    dialog --clear --title "Installation aborted" --msgbox "\n Installation media verification failed. \n Exiting...\n" 11 45
    cleanup
    exit 1
fi

#echo "${YELLOW}"
#echo "*****************************************************"
#echo "*                                                   *"
#echo "*            NGate Installer started                *"
#echo "*                                                   *"
#echo "*****************************************************"
#echo "${NC}"
#echo

if getinstalldevice; then
  getinstallpartitionsprefix
  if getinstallpartition; then
    case $INSTALLATION_TYPE in
    full)
      # for full installation request desired layout type (if installer not in EFI mode it will be silently choosed as BIOS)
      if ! getboottype ; then
        dialog --clear --title "Installation aborted" --msgbox "\n No boot type was choosed. \n Exiting...\n" 9 38
        cleanup
        exit 1
      fi

      echo -e "${GREEN} Creating system layout on the disk ${NC}"
      if ! ${NGATE_INSTALLER_DIR}/bin/install_system_layout.sh "$INSTALLATION_DEV" ; then
        echo -e "${RED} Failed ${NC}"
        dialog --clear --title "Installation failed" --msgbox "\n Unable to create system layout. \n Exiting..." 9 26
        cleanup
        exit 1
      fi
      echo

      echo -e "${GREEN} Installing common system files ${NC}"
      if ! ${NGATE_INSTALLER_DIR}/bin/install_common_system.sh "$INSTALLATION_DEV" "$NGATE_UPDATE_FILE"; then
        echo -e "${RED} Failed ${NC}"
        dialog --clear --title "Installation failed" --msgbox "\n Common files failed to install. \n Exiting..." 9 37
        cleanup
        exit 1
      fi
      echo

      echo -e "${GREEN} Installing software image ${NC}"
      if ! ${NGATE_INSTALLER_DIR}/bin/install_update.sh "$INSTALLATION_DEV" "$UPDATE_PARTITION" "$NGATE_UPDATE_FILE" ; then
        echo -e "${RED} Failed ${NC}"
        dialog --clear --title "Installation failed" --msgbox "\n Software image failed to install. \n Exiting..." 9 39
        cleanup
        exit 1
      fi
      echo

      echo -e "${GREEN} Performing postinstallation configuration ${NC}"
      if ! ${NGATE_INSTALLER_DIR}/bin/configure_system.sh "$INSTALLATION_DEV" "$UPDATE_PARTITION" "$NGATE_UPDATE_FILE" ; then
        echo -e "${RED} Failed ${NC}"
        dialog --clear --title "Installation failed" --msgbox "\n Software image failed to configure. \n Exiting..." 9 39
        cleanup
        exit 1
      fi
      echo
      ;;
    update)
      # in case of update just follow installed layout type, for update it doesn't matter if EFI vars available or not
      export INSTALLATION_BOOT_TYPE=$NGATE_LAYOUT_TYPE
      echo -e "${GREEN} Installing software image update ${NC}"
      if ! ${NGATE_INSTALLER_DIR}/bin/install_update.sh "$INSTALLATION_PARTITIONS_PREFIX" "$UPDATE_PARTITION" "$NGATE_UPDATE_FILE" ; then
        echo -e "${RED} Failed ${NC}"
        dialog --clear --title "Installation failed" --msgbox "\n Software image failed to update. \n Exiting..." 9 38
        cleanup
        exit 1
      fi
      echo
      ;;
    esac
  else
    dialog --clear --title "Installation aborted" --msgbox "\n Unable to request installation parameters.\n Exiting...\n" 9 38
    cleanup
    exit 1
  fi
else
  dialog --clear --title "Installation aborted" --msgbox "\n Unable to get drive to install.\n Exiting...\n" 9 37
  cleanup
  exit 1
fi

dialog --clear --title "Installation complete" --msgbox "\n Successful installation.\n Exiting..." 9 30
cleanup

exit 0
