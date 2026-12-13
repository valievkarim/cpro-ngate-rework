#!/bin/bash
# Driver, runs ON t27: PoC TUN client in Docker vs official gateway stack.
# Requires the backend to advertise front-port 8443 (plain RSA lab front).
# The current lab front is GOST on 18443 (see gw-gost-e2e.sh); restart the
# backend with --front-port 8443 before running this variant.
# Exits 0 only on E2E_PASS (ping ok + clean client exit with logout).
set -u
L=/home/karim/cpro-ngate-lab
mkdir -p $L/logs/gw-e2e
OUT=$(docker run --rm --privileged --device /dev/net/tun \
  -v $L/poc_client.py:/work/poc_client.py:ro \
  -v $L/scripts/gw-e2e-inner.sh:/inner.sh:ro \
  -v $L/logs/gw-e2e:/c/logs \
  ubuntu:22.04 bash /inner.sh 2>&1)
echo "$OUT" | tail -n 40
echo "$OUT" >> $L/logs/gw-e2e/driver.log
if echo "$OUT" | grep -q "E2E_PASS"; then echo GW_E2E_DONE; else echo GW_E2E_FAIL; exit 1; fi
