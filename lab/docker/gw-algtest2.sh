#!/bin/bash
set -u
L=/home/karim/cpro-ngate-lab
docker run --rm \
  -v $L/scripts/gw-algtest2.py:/probe/algtest.py:ro \
  -v $L/scripts/gw-algtest-inner.sh:/inner.sh:ro \
  ngate-root:1.0-R2-1 bash /inner.sh
