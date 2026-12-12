#!/bin/bash
apt-get update -qq && apt-get install -y -qq libglib2.0-0 libfontconfig1 iproute2 iputils-ping ca-certificates python3 binutils openssl > /dev/null 2>&1
mkdir -p /tmp/lab
cp arm64/console/opt/cprongate/ngateconsoleclient /tmp/lab/ngateconsoleclient
cp arm64/tun/opt/cprongate/ngatetun /tmp/lab/ngatetun
chmod +x /tmp/lab/*
python3 - <<'PY'
p="/tmp/lab/ngateconsoleclient"
d=bytearray(open(p,"rb").read())
off=0x154694
assert d[off:off+4]==bytes.fromhex("64bc0339")
d[off:off+4]=bytes.fromhex("7fbc0339")
open(p,"wb").write(bytes(d))
print("patched OK")
PY
cp /work/server.crt /usr/local/share/ca-certificates/poc.crt
update-ca-certificates > /dev/null 2>&1
mkdir -p /var/opt/cprongate/CA
cat /work/server.crt >> /var/opt/cprongate/CA/ca-bundle.crt
nohup python3 /work/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert /work/server.crt --key /work/server.key > /tmp/poc_server.log 2>&1 &
sleep 2
/tmp/lab/ngatetun -v > /tmp/ngatetun.log 2>&1 &
sleep 2
printf 'url=https://127.0.0.1:8443\nusername=test\npassword=test\nverbose=5\nkeepSession=false\n' > /tmp/test.ini
/tmp/lab/ngateconsoleclient -c /tmp/test.ini -v --non-interactive > /tmp/client.log 2>&1 &
CPID=$!
sleep 12
echo "===== MID-SESSION ip addr ====="
ip addr show | grep -A 4 "tun\|ntun" | head -n 20
ip addr show | grep -E "inet 10" | head
echo "===== MID-SESSION ip route ====="
ip route show | head -n 20
ip route get 192.168.100.1 | head -n 3
echo "===== MID-SESSION ping via TUN ====="
ping -c 3 -W 4 192.168.100.1 2>&1 | head -n 8
echo "===== server pkts ====="
grep -ac "IP pkt" /tmp/poc_server.log
grep -a "ICMP echo-reply" /tmp/poc_server.log | head -n 5
kill $CPID
wait $CPID 2>/dev/null; echo "CLIENT_STOPPED"
sleep 2
echo "===== post ip addr (tun should be gone) ====="
ip addr show | grep -c tun
