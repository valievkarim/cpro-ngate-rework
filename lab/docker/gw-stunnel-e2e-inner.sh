#!/bin/bash
# Runs INSIDE docker: PoC TUN client, GOST-TLS owned by an open-source
# stunnel child (poc-stunnel.sh: loopback accept -> GOST upstream).
# No TLS/engine coupling in Python: PoC speaks plain default TLS to loopback.
set -x
export OPENSSL_ENGINES=/eng
apt-get update -qq && apt-get install -y -qq python3 python3-pip iproute2 iputils-ping ca-certificates stunnel4 openssl > /dev/null 2>&1
EDIR=$(openssl version -e | awk -F'"' '{print $2}')
ln -sf /eng/gost.so "$EDIR/gost.so" 2>/dev/null || cp /eng/gost.so "$EDIR/gost.so"
openssl engine -t gost 2>&1 | head -n 2
pip3 install --quiet gostcrypto 2>&1 | tail -n 1
mkdir -p /c/logs
openssl req -x509 -newkey rsa:2048 -nodes -keyout /tmp/lo.key -out /tmp/lo.crt -days 2 -subj "/CN=127.0.0.1" 2>/dev/null
timeout --preserve-status -s INT 80 /work/poc-stunnel.sh \
  --connect 192.168.2.28:18443 --ca /eng/ca.crt --cert /tmp/lo.crt --key /tmp/lo.key \
  --log /c/logs/stunnel-redir.log \
  -- python3 /work/poc_client.py --url https://127.0.0.1:18444 --insecure --tun --logout --ws-connect 127.0.0.1:18444 \
  > /c/logs/cli.log 2>&1 &
CLI=$!
sleep 18
echo TUN_IF; ip addr show | grep -B2 -A3 "inet 10" | head -n 12
echo SYS_PING_SUBNET; ping -I tun0 -c 2 -W 4 192.168.100.1 > /c/logs/ping.log 2>&1; head -n 6 /c/logs/ping.log || true
wait $CLI; CLI_RC=$?; echo CLI_RC=$CLI_RC
echo CLI_FULL_TAIL; tail -n 20 /c/logs/cli.log
echo REDIR_GOST; grep -aiE "ciphersuite|negotiat|TLS accepted" /c/logs/stunnel-redir.log 2>&1 | tail -n 4 || true
CLEAN=no
if [ "$CLI_RC" -eq 0 ] && grep -q "POC CLIENT OK" /c/logs/cli.log 2>/dev/null && grep -q "logged out" /c/logs/cli.log 2>/dev/null; then CLEAN=yes; fi
echo CLEAN_EXIT=$CLEAN
if grep -q "0% packet loss" /c/logs/ping.log 2>/dev/null && [ "$CLEAN" = yes ]; then echo E2E_PASS; else echo E2E_FAIL; fi
echo POST_TUN; ip addr show | grep -c "inet 10" || echo NO_TUN
echo STUNNEL_E2E_DONE
