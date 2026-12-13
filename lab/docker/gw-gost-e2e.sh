#!/bin/bash
# Driver, runs ON t27: PoC TUN client in Docker vs official gateway over
# open-source GOST-TLS (stunnel front on 192.168.2.28:18443).
# Exits 0 only on E2E_PASS (ping ok + clean client exit with logout).
set -u
L=/home/karim/cpro-ngate-lab
mkdir -p $L/logs/gw-gost-e2e
OUT=$(docker run --rm --privileged --device /dev/net/tun \
  -v $L/poc_client.py:/work/poc_client.py:ro \
  -v $HOME/gost-engine/build/bin/gost.so:/eng/gost.so:ro \
  -v $L/scripts/gost-engine.cnf:/eng/gost-engine.cnf:ro \
  -v $L/pki-gost/ca.crt:/eng/ca.crt:ro \
  -v $L/scripts/gw-gost-e2e-inner.sh:/inner.sh:ro \
  -v $L/logs/gw-gost-e2e:/c/logs \
  ubuntu:22.04 bash /inner.sh 2>&1)
echo "$OUT" | tail -n 30
echo "$OUT" >> $L/logs/gw-gost-e2e/driver.log
if echo "$OUT" | grep -q "E2E_PASS"; then echo GOST_E2E_DONE; else echo GOST_E2E_FAIL; exit 1; fi
