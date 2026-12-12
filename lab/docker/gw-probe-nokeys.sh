#!/bin/bash
set -u
L=/home/karim/cpro-ngate-lab
docker run --rm \
  -v $L/gw-config/configuration.json:/gwconf/configuration.json:ro \
  -v $L/scripts/gw_probe_inner.sh:/inner.sh:ro \
  ngate-root:1.0-R2-1 bash /inner.sh
