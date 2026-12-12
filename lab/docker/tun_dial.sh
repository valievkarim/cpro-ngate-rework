#!/bin/bash
# ngatetun-dials-gateway test driver, runs ON t27.
set -u
cd /home/karim/cpro-ngate-lab
docker run --rm --privileged --device /dev/net/tun \
  -v /home/karim/cpro-ngate-lab/e2bin:/e2:ro \
  -v /home/karim/cpro-ngate-lab/poc_server.py:/work/poc_server.py:ro \
  -v /home/karim/cpro-ngate-lab/pki:/pki:ro \
  -v /home/karim/cpro-ngate-lab/scripts/tun_dial_inner.sh:/dial.sh:ro \
  ubuntu:22.04 bash /dial.sh
