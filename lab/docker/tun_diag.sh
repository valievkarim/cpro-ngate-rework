#!/bin/bash
# tun_diag driver, runs ON t27.
set -u
cd /home/karim/cpro-ngate-lab
docker run --rm --privileged --device /dev/net/tun \
  -v /home/karim/cpro-ngate-lab/e2bin:/e2:ro \
  -v /home/karim/cpro-ngate-lab/scripts/tun_diag_inner.sh:/diag.sh:ro \
  ubuntu:22.04 bash /diag.sh
