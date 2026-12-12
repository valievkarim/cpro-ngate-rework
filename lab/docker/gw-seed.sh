#!/bin/bash
docker run --rm -v ~/cpro-ngate-lab/scripts/gw-seed-inner.sh:/inner.sh:ro ngate-root:1.0-R2-1 bash /inner.sh
