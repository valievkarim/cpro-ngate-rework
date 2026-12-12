#!/bin/bash
docker run --rm --privileged -v ~/cpro-ngate-lab/scripts/gw_probe_inner.sh:/probe.sh:ro ngate-root:1.0-R2-1 bash /probe.sh
