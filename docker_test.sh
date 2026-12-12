#!/bin/bash
set -x
apt-get update -qq && apt-get install -y -qq libfontconfig1 libfreetype6 libdbus-1-3 libxcb-glx0 libx11-xcb1 libxcb1 libxrender1 libxext6 libx11-6 libxkbcommon-x11-0 libxkbcommon0 libgl1 libglib2.0-0 iproute2 iputils-ping ca-certificates python3 openssl > /tmp/apt.log 2>&1
echo APT_DONE
# trust our poc cert (mounted from host)
cp /work/server.crt /usr/local/share/ca-certificates/poc.crt
update-ca-certificates 2>&1 | tail -n 3
# start poc server
nohup python3 /work/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert /work/server.crt --key /work/server.key > /tmp/poc_server.log 2>&1 &
sleep 2
cat /tmp/poc_server.log
curl -k -s -X POST https://127.0.0.1:8443/ng_login_and_cln_tunnels -d "username=test&password=test" | head -c 300; echo
# start tunnel service
./cprongate/ngatetun -v -v > /tmp/ngatetun.log 2>&1 &
sleep 2
cat /tmp/ngatetun.log | head -n 40
ls -l /tmp/*.log /tmp/*.int 2>&1 | head
# client config
printf 'url=https://127.0.0.1:8443\nusername=test\npassword=test\nverbose=5\nkeepSession=false\n' > /tmp/test.ini
cat /tmp/test.ini
timeout 40 ./cprongate/ngateconsoleclient -c /tmp/test.ini -v -v --non-interactive > /tmp/client.log 2>&1; echo "CLIENT_EXIT:$?"
echo "===== client.log ====="
cat /tmp/client.log | head -n 150
echo "===== poc_server.log ====="
cat /tmp/poc_server.log | head -n 80
echo "===== ngatetun.log ====="
cat /tmp/ngatetun.log | head -n 80
echo "===== ip addr ====="
ip addr show 2>&1 | head -n 60
echo "===== ip route ====="
ip route show 2>&1 | head -n 30
