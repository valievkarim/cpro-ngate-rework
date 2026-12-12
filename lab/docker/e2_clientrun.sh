#!/bin/bash
# Restart poc server on 8447, run patched client, verify TUN.
set -u
L=/home/karim/cpro-ngate-lab
pkill -f "poc_server" || true
sleep 1
$L/pocvenv/bin/python $L/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8447 --cert $L/pki/srv.crt --key $L/pki/srv.key > $L/e2host/logs/srv6.log 2>&1 &
sleep 2
cat $L/e2host/logs/srv6.log
cd $L/e2host
ps aux | grep "e2bin/ngatetun" | grep -v grep | head -n 2
ls -la /tmp/ngatetuncmdint
QT_QPA_PLATFORM=offscreen timeout 45 ./bin/ngateconsoleclient -c test47.ini -v --non-interactive > logs/client49.log 2>&1 &
CPID=$!
sleep 18
echo MID_ADDR; ip addr show | grep -B2 -A3 "inet 10" | head -n 15
echo MID_ROUTE; ip route get 192.168.100.1 | head -n 2
echo MID_PING; ping -c 3 -W 4 192.168.100.1 | head -n 7
echo SRV; grep -E "login|IP pkt|refresh|logout" logs/srv6.log | head -n 12
wait $CPID 2>/dev/null; echo CLIENT_RC=$?
echo POST; ip addr show | grep -c "inet 10" || true
