#!/bin/bash
set -u
L=/home/karim/cpro-ngate-lab
docker run --rm \
  -v $L/gw-spyopen.so:/spy/spyopen.so:ro \
  -v $L/scripts/gw-spyopen-inner.sh:/inner.sh:ro \
  ngate-root:1.0-R2-1 bash /inner.sh
