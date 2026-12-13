#!/bin/bash
# Stop the GOST-TLS TCP chain front on t27 (open-source stunnel).
# The official gateway (gwspy container) and backend keep running;
# rerun gw-gost-up.sh to bring the front back.
set -u
pkill -f "stunnel.*gost-front" 2>/dev/null; sleep 1
if pgrep -af "stunnel.*gost-front" | grep -v grep >/dev/null 2>&1; then
  echo FRONT_STILL_UP; exit 1
else
  echo FRONT_STOPPED
fi
