#!/bin/bash

exit_action() {
  # Remove initial configuration boot flag
  rm /data/initial-config.flag
  exec systemctl isolate multi-user.target
}

handle_int() {
  clear
  echo "Interrupted, possible by config on other console"
  systemctl isolate multi-user.target
  exit 0
}

handle_err() {
  echo "Error on line $1"
  exit_action
}

trap 'handle_int' SIGINT
trap 'handle_err $LINENO' ERR

dialog --clear --title "First startup" --msgbox "\n      Welcome to NGate initial config\n\n In the next steps you will be prompted to configure network, timezone, gamma, and remote control parameters\n" 12 50

# Initial network config
/usr/bin/python3 /opt/ngate/ng-netcfg/ng-netcfg.py

# Configuration of timezone
/usr/bin/python3 /opt/ngate/ng-timezone/ng-timezone.py

if dialog --clear --defaultno --yesno "\n\nDo you want to activate password-based root access over ssh?" 10 42; then
  sed -i -r -e 's/^#PermitRootLogin prohibit-password$/PermitRootLogin yes/' /etc/ssh/sshd_config
fi

# kill all instances of this script (and it's children) but itself (instances on other terminals)
for PID_TO_KILL in $(pgrep -f "$0"); do
  if [ "$PID_TO_KILL" -ne "$$" ]; then
    kill -INT "$PID_TO_KILL"
    pkill -INT -P "$PID_TO_KILL"
  fi
done

exit_action
