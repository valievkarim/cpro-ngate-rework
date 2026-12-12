#!/bin/bash
# Host-side E2E on t27: poc_server + ngatetun -D (sudo) + patched ARM64 console client.
# Runs ON t27 directly (has D-Bus + Qt). Restores host state afterwards.
set -u
cd /home/karim/cpro-ngate-lab
H=/home/karim/cpro-ngate-lab/e2host
mkdir -p $H/bin $H/logs
cp /home/karim/cpro-ngate-lab/e2bin/ngateconsoleclient /home/karim/cpro-ngate-lab/e2bin/ngatetun $H/bin/
cp /home/karim/cpro-ngate-lab/e2bin/service.ini $H/ 2>/dev/null || printf '%s\n' ';journalVerbose=5' > $H/service.ini
echo SNAPSHOT
ip addr show | grep -cE 'ntun|inet 10' || true
cp /etc/resolv.conf $H/logs/resolv.conf.bak 2>/dev/null || true
echo PATCH
python3 -c "p='$H/bin/ngateconsoleclient'; d=bytearray(open(p,'rb').read()); off=0x154694; assert d[off:off+4]==bytes.fromhex('64bc0339'), d[off:off+4].hex(); d[off:off+4]=bytes.fromhex('7fbc0339'); open(p,'wb').write(bytes(d)); print('patched OK')"
sudo -n mkdir -p /var/opt/cprongate/CA
sudo -n sh -c 'cat /home/karim/cpro-ngate-lab/pki/srv.crt >> /var/opt/cprongate/CA/ca-bundle.crt'
echo SERVER
./pocvenv/bin/python poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert pki/srv.crt --key pki/srv.key > $H/logs/srv.log 2>&1 &
SRV=$!
sleep 2
printf '%s\n' 'url=https://127.0.0.1:8443' 'verbose=5' > $H/console_client.ini
cd $H
sudo -n ./bin/ngatetun -D
sleep 3
echo DAEMON; ps aux | grep bin/ngatetun | grep -v grep | head -n 3
echo SOCK; ls -la /tmp/ | grep -i -E 'ngate|ntun' | head
printf '%s\n' 'url=https://127.0.0.1:8443' 'username=test' 'password=test' 'verbose=5' 'keepSession=false' > $H/test.ini
QT_QPA_PLATFORM=offscreen ./bin/ngateconsoleclient -c $H/test.ini -v --non-interactive > $H/logs/client.log 2>&1 &
CPID=$!
sleep 12
echo MID_ADDR; ip addr show | grep -B1 -A3 -E 'ntun|inet 10' | head -n 20
echo MID_ROUTE; ip route get 192.168.100.1 | head -n 2
echo MID_PING; ping -c 3 -W 4 192.168.100.1 2>&1 | head -n 8
echo CLIENT_TAIL; tail -n 25 $H/logs/client.log
echo SERVER_LOG; cat $H/logs/srv.log
kill $CPID 2>/dev/null; wait $CPID 2>/dev/null; echo CLIENT_STOPPED
sleep 3
echo POST_ADDR; ip addr show | grep -cE 'ntun|inet 10' || true
echo CLEANUP
sudo -n kill $(cat /var/run/ngatetun.pid 2>/dev/null) 2>/dev/null || true
sleep 1
kill $SRV 2>/dev/null; wait $SRV 2>/dev/null || true
sudo -n rm -rf /var/opt/cprongate
if ! cmp -s /etc/resolv.conf $H/logs/resolv.conf.bak 2>/dev/null; then sudo -n cp $H/logs/resolv.conf.bak /etc/resolv.conf 2>/dev/null || true; echo RESOLV_RESTORED; else echo RESOLV_UNCHANGED; fi
echo E2_DONE
