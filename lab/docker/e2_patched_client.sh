#!/bin/bash
# E2E driver, runs ON t27. Container payload is e2_inner.sh (mounted, no quoting layers).
set -u
cd /home/karim/cpro-ngate-lab
mkdir -p e2bin logs
echo HOST_SCRIPT_MD5; md5sum /home/karim/cpro-ngate-lab/scripts/e2_patched_client.sh /home/karim/cpro-ngate-lab/scripts/e2_inner.sh
docker run --rm --privileged --device /dev/net/tun \
  -v /home/karim/cpro-ngate-lab/e2bin:/e2:ro \
  -v /home/karim/cpro-ngate-lab/poc_server.py:/work/poc_server.py:ro \
  -v /home/karim/cpro-ngate-lab/pki:/pki:ro \
  -v /home/karim/cpro-ngate-lab/scripts/e2_inner.sh:/inner.sh:ro \
  ubuntu:22.04 bash /inner.sh
