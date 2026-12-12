#!/bin/bash
set -x
apt-get update -qq && apt-get install -y -qq libglib2.0-0 libfontconfig1 iproute2 iputils-ping ca-certificates python3 binutils > /dev/null 2>&1
echo LAB_SETUP_DONE
mkdir -p /tmp/lab
cp arm64/console/opt/cprongate/ngateconsoleclient /tmp/lab/ngateconsoleclient
cp arm64/tun/opt/cprongate/ngatetun /tmp/lab/ngatetun
chmod +x /tmp/lab/*
# patch: strb w4,[x3,#239] (3903bc64) -> strb wzr,[x3,#239] (3903bc7f), lab copy only
python3 - <<'PY'
p="/tmp/lab/ngateconsoleclient"
d=open(p,"rb").read()
old=bytes.fromhex("3903bc64")
# find all occurrences; patch only the one at file offset of vaddr 0x154694
# vaddr->file offset: use section headers; simpler: patch first occurrence after 'mov w4, #1' pattern (52800024 ... 3903bc64)
import re
pat=bytes.fromhex("52800024")+b"...."*2+bytes.fromhex("3903bc64")
m=re.search(bytes.fromhex("52800024")+b".{8}"+bytes.fromhex("3903bc64"), d)
print("pattern found at file offset:", hex(m.start()) if m else None)
assert m, "pattern not found"
off=m.start()+12
assert d[off:off+4]==old, d[off:off+4].hex()
d=d[:off]+bytes.fromhex("3903bc7f")+d[off+4:]
open(p,"wb").write(d)
print("patched OK")
PY
# trust poc cert
cp /work/server.crt /usr/local/share/ca-certificates/poc.crt
update-ca-certificates 2>&1 | tail -n 2
# start poc server
nohup python3 /work/poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert /work/server.crt --key /work/server.key > /tmp/poc_server.log 2>&1 &
sleep 2
cat /tmp/poc_server.log
# start tunnel service
/tmp/lab/ngatetun -v -v > /tmp/ngatetun.log 2>&1 &
sleep 2
printf 'url=https://127.0.0.1:8443\nusername=test\npassword=test\nverbose=5\nkeepSession=false\n' > /tmp/test.ini
timeout 45 /tmp/lab/ngateconsoleclient -c /tmp/test.ini -v -v --non-interactive > /tmp/client.log 2>&1; echo "CLIENT_EXIT:$?"
echo "===== client tail ====="
tail -n 60 /tmp/client.log
echo "===== server tail ====="
tail -n 30 /tmp/poc_server.log
echo "===== tun tail ====="
tail -n 30 /tmp/ngatetun.log
echo "===== ip addr ====="
ip addr show | head -n 40
echo "===== ip route ====="
ip route show | head -n 20
echo "===== ping via tunnel ====="
ping -c 3 -W 3 192.168.100.1 2>&1 | head -n 10
ping -c 3 -W 3 10.10.10.1 2>&1 | head -n 10
