#!/bin/bash
# Does ngatetun itself dial the gateway when given full creds?
apt-get update -qq && apt-get install -y -qq libglib2.0-0 libfontconfig1 iproute2 iputils-ping ca-certificates python3 python3-pip strace > /dev/null 2>&1
pip3 install --quiet gostcrypto 2>&1 | tail -n 1
mkdir -p /lab /var/opt/cprongate/CA
cp /e2/ngatetun /lab/ngatetun
cp /e2/service.ini /lab/service.ini
chmod +x /lab/ngatetun
cp /pki/srv.crt /usr/local/share/ca-certificates/poc.crt
update-ca-certificates > /dev/null 2>&1
cat /pki/srv.crt >> /var/opt/cprongate/CA/ca-bundle.crt
printf '%s\n' 'url=https://127.0.0.1:8443' 'username=test' 'password=test' 'verbose=5' > /lab/console_client.ini
cat -A /lab/console_client.ini
nohup python3 /work/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert /pki/srv.crt --key /pki/srv.key > /lab/poc_server.log 2>&1 &
sleep 2
cd /lab && strace -f -o /lab/st.log ./ngatetun -D -v
sleep 8
echo PROCS; ps aux | grep -i tun | grep -v grep | head
echo SOCK; ls -la /tmp/ | head
echo TUNIF; ip addr show | grep -A 3 -E 'ntun|tun[0-9]' | head
echo SERVERLOG; cat /lab/poc_server.log
echo DAEMONLOG; cat /lab/ngate_tun_service.log 2>/dev/null | head -n 30
echo NETCONN; grep -E "connect.*(127.0.0.1|8443|AF_INET)" /lab/st.log | head -n 10
echo LISTEN; grep -E "bind|listen" /lab/st.log | head -n 10
