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
}

handle_err() {
  if [ "$QUIET" != "yes" ]; then dialog --clear --title "Installation aborted" --msgbox "\n Error occurred.\n Exiting..." 9 26; fi
  echo "Error on line $1"
  cleanup
  exit 1
}

handle_int() {
  if [ "$QUIET" != "yes" ]; then dialog --clear --title "Installation aborted" --msgbox "\n User request.\n Exiting..." 9 26; fi
  echo "Interrupted"
  cleanup
  exit 0
}

trap 'handle_err $LINENO' ERR
trap 'handle_int' SIGINT

getinstalldevice () {

  INSTALLATION_DEV=`findmnt -no SOURCE -T / | sed -e "s/\(\(p[0-9]*\)\|\([0-9]*\)\)$//"`

}

getactivepartition () {

  ACTIVE_PARTITION=`findmnt -no PARTLABEL -T / | sed -e "s/^ROOT_\([AB]\)$/\1/"`

}

getinstallpartition () {

  INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"This update version ${UPDATE_SOFTWARE_TYPE}/${UPDATE_SOFTWARE_ARCH}/${UPDATE_SOFTWARE_VERSION}\n\n"
  INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"nGate disk $INSTALLATION_DEV to install on.\n\n"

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

      UPDATE_NOT_POSSIBLE="yes"
      INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nDifferent kind of installed software detected on partitions A.\nUpdate not possible.\n"

    elif [ "$UPDATE_SOFTWARE_TYPE" != "$INSTALLED_B_TYPE" ] && [ "$IGNORE_TYPE" != "yes" ] && [ "$INSTALLED_B_TYPE" != "Broken installation" ] && [ "$INSTALLED_B_TYPE" != "Not installed" ]; then

      # Partitions B has installed software of a different kind. Only full reinstall should be available

      UPDATE_NOT_POSSIBLE="yes"
      INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nDifferent kind of installed software detected on partitions B.\nUpdate not possible.\n"

    else

      if { [ "$UPDATE_SOFTWARE_TYPE" != "$INSTALLED_A_TYPE" ] || [ "$UPDATE_SOFTWARE_TYPE" != "$INSTALLED_B_TYPE" ]; } && [ "$IGNORE_TYPE" = "yes" ]; then
        INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nDifferent kind of installed software detected but ignored by request.\n"
      fi

      # Check for active partitions setup on DATA
      # Check if same software version already installed

      ACTIVE_SOFTWARE_VERSION=`cat /opt/ngate/version.txt`
      if [ "$UPDATE_SOFTWARE_VERSION" = "$ACTIVE_SOFTWARE_VERSION" ]; then

          UPDATE_NOT_POSSIBLE="yes"
          INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nSystem currently booted with same version of software.\nUpdate not possible. Please reboot with different version of software.\nOr boot with installer.\n"

      elif [ "$UPDATE_SOFTWARE_VERSION" = "$INSTALLED_A_VERSION" ] || [ "$UPDATE_SOFTWARE_VERSION" = "$INSTALLED_B_VERSION" ]; then

        # Same software already installed on one of partitions. (But it's not currently loaded software version.) Allow update in same place.

        if [ "$UPDATE_SOFTWARE_VERSION" = "$INSTALLED_A_VERSION" ]; then
          UPDATE_PARTITION="A"
        else
          UPDATE_PARTITION="B"
        fi

        INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nSame software version currently set on partitions ${UPDATE_PARTITION}.\nPartitions ${UPDATE_PARTITION} set as a target for software refresh\n"

      else

        # We have a new software in this update. Set inactive target in same place.

        getactivepartition

        if [ "$ACTIVE_PARTITION" = "A" ]; then
          UPDATE_PARTITION="B"
          INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nPartitions A currently set as active.\nPartitions ${UPDATE_PARTITION} set as a target for installing of new software update\n"
        elif  [ "$ACTIVE_PARTITION" = "B" ]; then
          UPDATE_PARTITION="A"
          INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nPartitions B currently set as active.\nPartitions ${UPDATE_PARTITION} set as a target for installing of new software update\n"
        else
          UPDATE_NOT_POSSIBLE="yes"
          INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nNone of partitions are currently set as active.\nUpdate not possible.\n"
        fi

      fi

    fi

  else

    # No correct NGate layout on the disk

    UPDATE_NOT_POSSIBLE="yes"
    INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}"\nNo installed software detected on disk.\nUpdate not possible.\n"

  fi

  INSTALLATION_STATUS_TEXT=${INSTALLATION_STATUS_TEXT}" \n"

  tempfile=`mktemp 2>/dev/null` || tempfile=/tmp/installer.tmp.$$
  if [ "$UPDATE_NOT_POSSIBLE" = "yes" ]; then
    if [ "$QUIET" != "yes" ]; then dialog --clear --title "Confirm update" --msgbox "\n${INSTALLATION_STATUS_TEXT}" 0 0 2> $tempfile ; fi

    return 1
  else
    if [ "$QUIET" != "yes" ]; then dialog --clear --title "Confirm update" --yesno "\n${INSTALLATION_STATUS_TEXT}" 0 0 2> $tempfile ; fi

    retval=$?
    export INSTALLATION_TYPE=`cat $tempfile`
    rm -f $tempfile

    case $retval in
    1|255)
      return 1
      ;;
    esac

    return 0;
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
  export NGATE_UPDATE_FILE=/tmp/ngate-update.tar
elif [ $# -eq 1 ]; then
  NGATE_UPDATE_FILE=$1
elif [ $# -gt 1 ]; then
  echo "$0: too many arguments"
  echo "Usage: $0 (<update file>)"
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

if ! getupdateinfo ; then
  if [ "$QUIET" != "yes" ]; then dialog --clear --title "Installation aborted" --msgbox "\n Bad update package.\n Exiting...\n" 9 37 ; fi
  echo -e "${RED} Bad update package $NGATE_UPDATE_FILE ${NC}"
  exit 1
fi


CURRENT_ARCH=$(uname -m)
if [ "$CURRENT_ARCH" != "$UPDATE_SOFTWARE_ARCH" ]; then
  if [ "$QUIET" != "yes" ]; then dialog --clear --title "Installation failed" --msgbox "\n This update created for different \n system architecture ($UPDATE_SOFTWARE_ARCH). \n Exiting..." 9 38; fi
  cleanup
  exit 1
fi

if getinstalldevice; then

  getinstallpartitionsprefix

  if getinstallpartition; then

      # in case of update just follow installed layout type, for update it doesn't matter if EFI vars available or not
      export INSTALLATION_BOOT_TYPE=$NGATE_LAYOUT_TYPE
      echo -e "${GREEN} Installing software image update ${NC}"
      if ! ${SELF_DIR}/install_update.sh "$INSTALLATION_PARTITIONS_PREFIX" "$UPDATE_PARTITION" "$NGATE_UPDATE_FILE"; then
        echo -e "${RED} Failed ${NC}"
        if [ "$QUIET" != "yes" ]; then dialog --clear --title "Installation failed" --msgbox "\n Software image failed to update. \n Exiting..." 9 38; fi
        cleanup
        exit 1
      fi
      echo

  else
#    if [ "$QUIET" != "yes" ]; then dialog --clear --title "Update aborted" --msgbox "\n Unable to request update parameters.\n Exiting...\n" 9 38; fi
    cleanup
    exit 1
  fi
else
#  if [ "$QUIET" != "yes" ]; then dialog --clear --title "Update aborted" --msgbox "\n Unable to get drive to install.\n Exiting...\n" 9 37; fi
  cleanup
  exit 1
fi

if [ "$QUIET" != "yes" ]; then dialog --clear --title "Update complete" --msgbox "\n Successful installation.\n Exiting..." 9 30; fi
cleanup

exit 0
