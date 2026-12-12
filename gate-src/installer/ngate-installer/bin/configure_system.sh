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
  echo "Error while configuring system on line $1"
  cleanup
  exit 1
}

handle_int() {
  echo "Interrupt while update"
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

getrootpassword () {

  tempfile=`mktemp 2>/dev/null` || tempfile=/tmp/installer.tmp.$$

  while true
  do
    dialog --clear --title "Choose root password" --insecure --passwordbox "\nEnter root password\n" 8 60 2> $tempfile
    retval=$?

    case $retval in
    0)
      export FIRST_PASS=`cat $tempfile`
      ;;
    1|255)
      retval=1
      break
      ;;
    esac

    if [[ -z $FIRST_PASS ]]; then
      dialog --clear --title "Bad password" --msgbox "\n  Password should not be empty.\n\nPlease enter nonblank password..." 9 37
    else
      dialog --clear --title "Choose root password" --insecure --passwordbox "\nPlease retype root password\n" 8 60 2> $tempfile
      retval=$?

      case $retval in
      0)
        export SECOND_PASS=`cat $tempfile`
        ;;
      1|255)
        retval=1
        break
        ;;
      esac

      if [ "$FIRST_PASS" = "$SECOND_PASS" ]; then
        ROOT_PASSWORD="$FIRST_PASS"
        retval=0
        break;
      else
        dialog --clear --title "Bad password" --msgbox "\nEntered password doesn't match.\n\n       Please reenter..." 9 35
      fi
    fi
  done

  rm -f $tempfile

  return $retval;
}

getadminpassword () {

  tempfile=`mktemp 2>/dev/null` || tempfile=/tmp/installer.tmp.$$

  while true
  do
    dialog --clear --title "Choose ng-admin password" --insecure --passwordbox "\nEnter ng-admin password\n" 8 60 2> $tempfile
    retval=$?

    case $retval in
    0)
      export FIRST_PASS=`cat $tempfile`
      ;;
    1|255)
      retval=1
      break
      ;;
    esac

    if [[ -z $FIRST_PASS ]]; then
      dialog --clear --title "Bad password" --msgbox "\n  Password should not be empty.\n\nPlease enter nonblank password..." 9 37
    else
      dialog --clear --title "Choose ng-admin password" --insecure --passwordbox "\nPlease retype ng-admin password\n" 8 60 2> $tempfile
      retval=$?

      case $retval in
      0)
        export SECOND_PASS=`cat $tempfile`
        ;;
      1|255)
        retval=1
        break
        ;;
      esac

      if [ "$FIRST_PASS" = "$SECOND_PASS" ]; then
        ADMIN_PASSWORD="$FIRST_PASS"
        retval=0
        break;
      else
        dialog --clear --title "Bad password" --msgbox "\nEntered password doesn't match.\n\n       Please reenter..." 9 35
      fi
    fi
  done

  rm -f $tempfile

  return $retval;
}

gethostname () {

  tempfile=`mktemp 2>/dev/null` || tempfile=/tmp/installer.tmp.$$

  while true
  do
    dialog --clear --title "Choose hostname" --inputbox "\nPlease enter hostname for installed system\n" 8 60 "ngate" 2> $tempfile
    retval=$?

    case $retval in
    0)
      export INSTALL_HOSTNAME=`cat $tempfile`
      retval=0
      ;;
    1|255)
      retval=1
      break
      ;;
    esac

    if [[ -z $INSTALL_HOSTNAME ]]; then
      dialog --clear --title "Bad hostname" --msgbox "\n  Hostname should not be empty.\n\nPlease enter nonblank hostname..." 9 37
    else
      retval=0
      break
    fi
  done

  rm -f $tempfile

  return $retval;
}



if [ $# -lt 3 ]; then
  echo "$0: not enough arguments"
  echo "Usage: $0 <device to configure system on> <A or B as partitions to use while configuring> <update file>"
  exit 1
elif [ $# -gt 3 ]; then
  echo "$0: too many arguments"
  echo "Usage: $0 <device to configure system on> <A or B as partitions to use while configuring> <update file>"
  exit 1
fi

INSTALLATION_DEV=$1
getinstallpartitionsprefix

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
  echo "Usage: $0 <device to configure system on> <A or B as partitions to use while configuring>"
  exit 2
fi

if [ -f $3 ]; then
  NGATE_UPDATE_FILE=$3
else
  echo "$0: third argument doesn't point to updatefile"
  echo "Usage: $0 <device to configure system on> <A or B as partitions to use while configuring> <update file>"
  exit 2
fi

# TO REMOVE. I suppose there is no need to install root filesystem here. It should be installed in install_update.sh
#echo "Creating root filesystem"
#tar xf ${NGATE_UPDATE_FILE} -O $NGATE_ROOT_FILENAME|dd of=$INSTALLATION_ROOT_PARTITION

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


echo "Performing post installation configurations"

SOFTWARE_VERSION=`cat /tmp/rootmnt/opt/ngate/version.txt`

# Inhibit post update scripts after initial setup
mkdir -p /tmp/rootmnt/data/config/post-update/
echo "$SOFTWARE_VERSION" >> /tmp/rootmnt/data/config/post-update/applied-early.txt
echo "$SOFTWARE_VERSION" >> /tmp/rootmnt/data/config/post-update/applied-late.txt

# Check if ssh keys should be regenerated
if [ -f /tmp/rootmnt/data/config/base/ssh/regenerate ]
then
  rm -f /tmp/rootmnt/data/config/base/ssh/regenerate
  rm -f /tmp/rootmnt/data/config/base/ssh/ssh_host_*
  # Try to prevent restarting
  RUNLEVEL=1 DEBIAN_FRONTEND=noninteractive chroot /tmp/rootmnt dpkg-reconfigure openssh-server
  chroot /tmp/rootmnt service ssh stop
fi

# Check if ng_admin should be regenerated (in case ng_admin installed)
if [ -f /tmp/rootmnt/opt/ngate/ng-admin/manage.py ]; then
  if [ -f /tmp/rootmnt/data/config/ng_admin/regenerate ]
  then
    rm -f /tmp/rootmnt/data/config/ng_admin/regenerate
    RUNLEVEL=1 DEBIAN_FRONTEND=noninteractive chroot /tmp/rootmnt dpkg-reconfigure ng-admin
  fi
fi

if ! getrootpassword ; then
  dialog --clear --title "Installation aborted" --msgbox "\n No root password was entered.\n Exiting...\n" 9 38
  cleanup
  exit 1
fi

if [ -n "$ROOT_PASSWORD" ]; then
  echo "Setting root password"
  umask 066
  ROOT_PASSWORD_HASH=$(mkpasswd -m sha-512 "${ROOT_PASSWORD}")
  echo "root:${ROOT_PASSWORD_HASH}" > /tmp/rootmnt/data/config/base/password.sha512
  umask 022
fi

if [ -f /tmp/rootmnt/opt/ngate/mcversion.txt ]; then
  if ! getadminpassword ; then
    dialog --clear --title "Installation aborted" --msgbox "\n No admin password was entered.\n Exiting...\n" 9 38
    cleanup
    exit 1
  fi

  if [ -n "$ADMIN_PASSWORD" ]; then
    echo "Setting ng-admin password"
    ADMIN_PASSWORD_HASH=$(mkpasswd -m sha-512 "${ADMIN_PASSWORD}")
    echo "ng-admin:${ADMIN_PASSWORD_HASH}" > /tmp/rootmnt/data/config/base/password.admin-frontend.sha512
  fi
fi

if ! gethostname ; then
  dialog --clear --title "Installation aborted" --msgbox "\n No system hostname was entered.\n Exiting...\n" 9 38
  cleanup
  exit 1
fi

if [ -n "$INSTALL_HOSTNAME" ]; then
  echo "Setting hostname"
  echo "$INSTALL_HOSTNAME" > /tmp/rootmnt/data/config/base/hostname
  echo "127.0.1.1 $INSTALL_HOSTNAME" >> /tmp/rootmnt/data/config/base/hosts
fi

echo "Installing default CryptoPro CSP license"

getarchvars

if [ -n "$CP_ARCH" ]; then
  MAJOR_CSP_VERSION=$(chroot /tmp/rootmnt /opt/cprocsp/bin/${CP_ARCH}/csptest -oid -general | sed -ne 's/^.*Ver:\([0-9]\)\..*$/\1/p')
  case $MAJOR_CSP_VERSION in
  4)
    chroot /tmp/rootmnt /opt/cprocsp/sbin/${CP_ARCH}/cpconfig -license -set 4040E-G0037-EK8R3-C6K4U-HCXQG
    ;;

  5)
    chroot /tmp/rootmnt /opt/cprocsp/sbin/${CP_ARCH}/cpconfig -license -set 50500-10037-ELQF5-H28KM-8E6BA
    ;;
  esac
else
  echo -e "${RED}CSP wasn't found inside installed image, license remain unset...${NC}"
fi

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

