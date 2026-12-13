#!/bin/bash
# Bring up the open-source GOST-TLS front for the official gateway (t27).
# Chain: PoC --GOST-TLS--> stunnel 192.168.2.28:18443 --plain--> nginx 127.0.0.1:18449
#        nginx/Lua/ip-ws-proxy/backend unchanged; backend advertises 18443.
set -u
L=/home/karim/cpro-ngate-lab
EDIR=/usr/lib/aarch64-linux-gnu/engines-3
[ -f $EDIR/gost.so ] || sudo ln -sf $HOME/gost-engine/build/bin/gost.so $EDIR/gost.so
openssl engine -t gost 2>&1 | grep -q available || { echo "gost engine unusable"; exit 1; }
bash $L/scripts/gw-gost-pki.sh || exit 1
bash $L/scripts/gw-gost-plain.sh || exit 1
pkill -f gw-backend.py 2>/dev/null; sleep 1; pkill -9 -f gw-backend.py 2>/dev/null; true
nohup $L/pocvenv/bin/python $L/scripts/gw-backend.py --host 127.0.0.1 --host-pub 192.168.2.28 \
  --port 8080 --front-port 18443 --allow-anon > $L/logs/gw-backend.log 2>&1 &
sleep 2; head -n 1 $L/logs/gw-backend.log
pkill -f "stunnel.*gost-front" 2>/dev/null; sleep 1; true
export OPENSSL_ENGINES=$HOME/gost-engine/build/bin
stunnel $L/scripts/gw-stunnel-gost-front.conf
sleep 2
pgrep -af "stunnel.*gost-front" | head -n 1
export OPENSSL_CONF=/tmp/gost-eng.cnf
timeout 10 openssl s_client -engine gost -connect 192.168.2.28:18443 -tls1_2 \
  -cipher "GOST2012-GOST8912-GOST8912" </dev/null 2>&1 | grep -aE "Cipher +:" | head -n 1
echo "front serves GOST (see Cipher above); login is proven by gw-gost-e2e.sh"
echo GOST_UP_DONE
