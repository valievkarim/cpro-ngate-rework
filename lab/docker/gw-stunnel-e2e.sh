#!/bin/bash
# Driver, runs ON t27: PoC TUN client in Docker, GOST-TLS owned by an
# open-source stunnel child (poc-stunnel.sh wrapper, loopback only).
# Exits 0 only on E2E_PASS (ping ok + clean client exit with logout).
set -u
L=/home/karim/cpro-ngate-lab
mkdir -p $L/logs/gw-stunnel-e2e
OUT=$(docker run --rm --privileged --device /dev/net/tun \
  -v $L/poc_client.py:/work/poc_client.py:ro \
  -v $L/scripts/poc-stunnel.sh:/work/poc-stunnel.sh:ro \
  -v $L/scripts/stunnel-redir.conf.tpl:/work/stunnel-redir.conf.tpl:ro \
  -v $HOME/gost-engine/build/bin/gost.so:/eng/gost.so:ro \
  -v $L/pki-gost/ca.crt:/eng/ca.crt:ro \
  -v $L/scripts/gw-stunnel-e2e-inner.sh:/inner.sh:ro \
  -v $L/logs/gw-stunnel-e2e:/c/logs \
  ubuntu:22.04 bash /inner.sh 2>&1)
echo "$OUT" | tail -n 35
echo "$OUT" >> $L/logs/gw-stunnel-e2e/driver.log
if echo "$OUT" | grep -q "E2E_PASS"; then echo STUNNEL_E2E_DONE; else echo STUNNEL_E2E_FAIL; exit 1; fi
