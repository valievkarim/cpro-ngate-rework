#!/bin/bash
apt-get update -qq && apt-get install -y -qq libglib2.0-0 libfontconfig1 iproute2 iputils-ping ca-certificates python3 binutils openssl > /dev/null 2>&1
echo LAB_SETUP_DONE
mkdir -p /tmp/lab
cp arm64/console/opt/cprongate/ngateconsoleclient /tmp/lab/ngateconsoleclient
cp arm64/tun/opt/cprongate/ngatetun /tmp/lab/ngatetun
chmod +x /tmp/lab/*
python3 - <<'PY'
p="/tmp/lab/ngateconsoleclient"
d=bytearray(open(p,"rb").read())
off=0x154694
assert d[off:off+4]==bytes.fromhex("64bc0339"), d[off:off+4].hex()
d[off:off+4]=bytes.fromhex("7fbc0339")
open(p,"wb").write(bytes(d))
print("patched OK")
PY
# trust: system store + client's own bundle path
cp /work/server.crt /usr/local/share/ca-certificates/poc.crt
update-ca-certificates 2>&1 | tail -n 1
mkdir -p /var/opt/cprongate/CA
cat /work/server.crt >> /var/opt/cprongate/CA/ca-bundle.crt
ls -lh /var/opt/cprongate/CA/
nohup python3 /work/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert /work/server.crt --key /work/server.key > /tmp/poc_server.log 2>&1 &
sleep 2
/tmp/lab/ngatetun -v -v > /tmp/ngatetun.log 2>&1 &
sleep 2
printf 'url=https://127.0.0.1:8443\nusername=test\npassword=test\nverbose=5\nkeepSession=false\n' > /tmp/test.ini
timeout 45 /tmp/lab/ngateconsoleclient -c /tmp/test.ini -v -v --non-interactive > /tmp/client.log 2>&1; echo "CLIENT_EXIT:$?"
echo "===== key client lines ====="
grep -a -E "Authorizing|Gateway config|Can't create|Dynamic tunnel|websocket|WebSocket|TUN|interfaceOpened|interfaceConfigured|Configured|route|Route|DNS|GOST|SessionId|refresh| established|closed|Failed|failed|Error|Current SessionId|Starting VPN|Logging|Creating|Created|packet" /tmp/client.log | head -n 80
echo "===== server log ====="
cat /tmp/poc_server.log | head -n 50
echo "===== ip addr ====="
ip addr show | head -n 40
echo "===== ip route ====="
ip route show | head -n 20
