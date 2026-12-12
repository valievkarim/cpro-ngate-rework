#!/bin/bash
# Runs INSIDE the docker container: install deps, run TUN client vs host server.
set -x
apt-get update -qq && apt-get install -y -qq python3 python3-pip iproute2 iputils-ping ca-certificates > /dev/null 2>&1
mkdir -p /c/logs
pip3 install --quiet gostcrypto 2>&1 | tail -n 1
python3 -c "import gostcrypto.gosthash as g; print('gostcrypto OK')"
timeout -s INT 45 python3 /work/poc_client.py --url https://192.168.2.28:18446 --insecure --tun --logout > /c/logs/cli.log 2>&1 &
CLI=$!
sleep 12
echo TUN_IF; ip addr show | grep -B2 -A3 "inet 10" | head -n 12
echo TUN_ROUTE; ip route get 192.168.100.1 | head -n 2
echo SYS_PING; ping -c 3 -W 4 192.168.100.1 | head -n 7
echo CLI_TAIL; tail -n 8 /c/logs/cli.log
wait $CLI 2>/dev/null; echo CLI_RC=$?
echo POST_TUN; ip addr show | grep -c "inet 10" || echo NO_TUN
echo DOCKER_TUN_DONE
