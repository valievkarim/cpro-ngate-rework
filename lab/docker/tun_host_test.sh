#!/bin/bash
# Host TUN test on t27: poc_server + sudo poc_client --tun + system ping through TUN.
set -u
L=/home/karim/cpro-ngate-lab
$L/pocvenv/bin/python $L/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 18445 --cert $L/pki/srv.crt --key $L/pki/srv.key > $L/logs/tun-host-srv.log 2>&1 &
SRV=$!
sleep 2
head -n 2 $L/logs/tun-host-srv.log
timeout -s INT 40 sudo -n $L/pocvenv/bin/python $L/poc_client.py --url https://127.0.0.1:18445 --insecure --tun --logout > $L/logs/tun-host-cli.log 2>&1 &
CLI=$!
sleep 10
echo TUN_IF; ip addr show | grep -B2 -A3 "inet 10" | head -n 15
echo TUN_ROUTE; ip route get 192.168.100.1 | head -n 2
echo SYS_PING; ping -c 3 -W 4 192.168.100.1 | head -n 7
echo SRV_COUNT; grep -c "IP pkt" $L/logs/tun-host-srv.log
wait $CLI 2>/dev/null; echo CLI_RC=$?
echo POST_TUN; ip addr show | grep -c "inet 10" || echo NO_TUN
echo TAIL_CLI; tail -n 8 $L/logs/tun-host-cli.log
echo TAIL_SRV; tail -n 5 $L/logs/tun-host-srv.log
kill $SRV 2>/dev/null; wait $SRV 2>/dev/null || true
echo TUN_HOST_DONE
