#!/bin/bash
# Container payload for patched-client E2E. Runs INSIDE the container (no quoting layers).
set -x
echo BASELINE_ROUTE; ip route get 192.168.100.1 | head -n 2
echo BASELINE_PING; ping -c 1 -W 2 192.168.100.1 2>&1 | head -n 3
apt-get update -qq && apt-get install -y -qq libglib2.0-0 libfontconfig1 iproute2 iputils-ping ca-certificates python3 python3-pip binutils openssl > /dev/null 2>&1
pip3 install --quiet gostcrypto 2>&1 | tail -n 2
python3 -c "import gostcrypto.gosthash as g; h=g.new('streebog256'); h.update(b'x'); print('gostcrypto OK')"
mkdir -p /lab
cp /e2/ngateconsoleclient /e2/ngatetun /lab/
chmod +x /lab/*
python3 -c "p='/lab/ngateconsoleclient'; d=bytearray(open(p,'rb').read()); off=0x154694; assert d[off:off+4]==bytes.fromhex('64bc0339'), d[off:off+4].hex(); d[off:off+4]=bytes.fromhex('7fbc0339'); open(p,'wb').write(bytes(d)); print('patched OK')"
cp /pki/srv.crt /usr/local/share/ca-certificates/poc.crt
update-ca-certificates > /dev/null 2>&1
mkdir -p /var/opt/cprongate/CA
cat /pki/srv.crt >> /var/opt/cprongate/CA/ca-bundle.crt
nohup python3 /work/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert /pki/srv.crt --key /pki/srv.key > /lab/poc_server.log 2>&1 &
sleep 2
cat /lab/poc_server.log
printf '%s\n' 'url=https://127.0.0.1:8443' 'verbose=5' > /lab/console_client.ini
cat -A /lab/console_client.ini
/lab/ngatetun -D; echo TUN_DAEMON_RC=$?
sleep 2
echo WHOAMI; whoami
echo TUN_SOCK; ls -la /tmp/ | grep -i -E 'ngate|ntun' | head
echo TUN_LOG; cat /lab/ngatetun_service.log 2>/dev/null | head -n 20
echo TUN_PROCS; ps aux | grep ngatetun | grep -v grep | head
printf '%s\n' 'url=https://127.0.0.1:8443' 'username=test' 'password=test' 'verbose=5' 'keepSession=false' > /lab/test.ini
cat -A /lab/test.ini
/lab/ngateconsoleclient -c /lab/test.ini -v --non-interactive > /lab/client.log 2>&1 &
CPID=$!
sleep 12
echo MID_ADDR; ip addr show | head -n 40
echo MID_ROUTE; ip route show | head -n 20
echo MID_PING; ping -c 3 -W 4 192.168.100.1 2>&1 | head -n 8
echo CLIENT_TAIL; tail -n 30 /lab/client.log
echo SERVER_LOG; cat /lab/poc_server.log
echo PKT_COUNT; grep -ac 'IP pkt' /lab/poc_server.log
kill $CPID 2>/dev/null; wait $CPID 2>/dev/null; echo CLIENT_STOPPED
