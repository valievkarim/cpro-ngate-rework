#!/bin/bash
# Runs INSIDE docker: PoC TUN client vs official gateway over real GOST-TLS
# (open-source stunnel front on 192.168.2.28:18443, gost-engine).
set -x
export OPENSSL_CONF=/eng/gost-engine.cnf
export POC_GOST_CIPHERS=GOST2012-GOST8912-GOST8912
export POC_GOST_CAFILE=/eng/ca.crt
apt-get update -qq && apt-get install -y -qq python3 python3-pip iproute2 iputils-ping ca-certificates openssl > /dev/null 2>&1
openssl engine -t gost 2>&1 | head -n 1
pip3 install --quiet gostcrypto 2>&1 | tail -n 1
python3 - <<'PYEOF'
import ssl
ctx = ssl.create_default_context()
ctx.set_ciphers("GOST2012-GOST8912-GOST8912")
print("ciphers-ok")
PYEOF
timeout --preserve-status -s INT 60 python3 /work/poc_client.py --url https://192.168.2.28:18443 --insecure --tun --logout > /c/logs/cli.log 2>&1 &
CLI=$!
sleep 15
echo TUN_IF; ip addr show | grep -B2 -A3 "inet 10" | head -n 12
echo SYS_PING_SUBNET; ping -c 2 -W 4 192.168.100.1 > /c/logs/ping.log 2>&1; head -n 6 /c/logs/ping.log || true
echo CLI_TAIL; tail -n 10 /c/logs/cli.log
wait $CLI; CLI_RC=$?; echo CLI_RC=$CLI_RC
echo CLI_FULL_TAIL; tail -n 25 /c/logs/cli.log
CLEAN=no
if [ "$CLI_RC" -eq 0 ] && grep -q "POC CLIENT OK" /c/logs/cli.log 2>/dev/null && grep -q "logged out" /c/logs/cli.log 2>/dev/null; then CLEAN=yes; fi
echo CLEAN_EXIT=$CLEAN
if grep -q "0% packet loss" /c/logs/ping.log 2>/dev/null && [ "$CLEAN" = yes ]; then echo E2E_PASS; else echo E2E_FAIL; fi
echo POST_TUN; ip addr show | grep -c "inet 10" || echo NO_TUN
echo GOST_E2E_DONE
