#!/bin/bash
# Runs INSIDE docker container: PoC TUN client vs OFFICIAL gateway (lab shim).
# Official front: https://192.168.2.28:8443, anon site.
# Proves real traffic: system ping through the client TUN, out the WS data
# plane, via the official ip-ws-proxy, to 192.168.100.1 owned by the host tun0.
set -x
apt-get update -qq && apt-get install -y -qq python3 python3-pip iproute2 iputils-ping ca-certificates > /dev/null 2>&1
pip3 install --quiet gostcrypto 2>&1 | tail -n 1
python3 -c "import gostcrypto.gosthash as g; print('gostcrypto OK')"
timeout --preserve-status -s INT 60 python3 /work/poc_client.py --url https://192.168.2.28:8443 --insecure --tun --logout > /c/logs/cli.log 2>&1 &
CLI=$!
sleep 15
echo TUN_IF; ip addr show | grep -B2 -A3 "inet 10" | head -n 12
echo TUN_ROUTE; ip route show | head -n 10
echo SYS_PING_GW; ping -c 3 -W 4 10.10.10.1 | head -n 8 || true
echo SYS_PING_SUBNET; ping -c 2 -W 4 192.168.100.1 > /c/logs/ping.log 2>&1; head -n 6 /c/logs/ping.log || true
echo CLI_TAIL; tail -n 15 /c/logs/cli.log
wait $CLI; CLI_RC=$?; echo CLI_RC=$CLI_RC
echo CLI_FULL_TAIL; tail -n 25 /c/logs/cli.log
CLEAN=no
if [ "$CLI_RC" -eq 0 ] && grep -q "POC CLIENT OK" /c/logs/cli.log 2>/dev/null && grep -q "logged out" /c/logs/cli.log 2>/dev/null; then CLEAN=yes; fi
echo CLEAN_EXIT=$CLEAN
if grep -q "0% packet loss" /c/logs/ping.log 2>/dev/null && [ "$CLEAN" = yes ]; then echo E2E_PASS; else echo E2E_FAIL; fi
echo POST_TUN; ip addr show | grep -c "inet 10" || echo NO_TUN
echo GW_E2E_DONE
