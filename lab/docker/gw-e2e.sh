#!/bin/bash
# Driver, runs ON t27: PoC TUN client in Docker vs official gateway stack.
# Syncs: scp lab/docker/gw-e2e-inner.sh t27:~/cpro-ngate-lab/scripts/gw-e2e-inner.sh
#        scp poc_client.py t27:~/cpro-ngate-lab/poc_client.py
set -u
L=/home/karim/cpro-ngate-lab
mkdir -p $L/logs/gw-e2e
docker run --rm --privileged --device /dev/net/tun \
  -v $L/poc_client.py:/work/poc_client.py:ro \
  -v $L/scripts/gw-e2e-inner.sh:/inner.sh:ro \
  -v $L/logs/gw-e2e:/c/logs \
  ubuntu:22.04 bash /inner.sh 2>&1 | tail -n 40
echo GW_E2E_DONE
