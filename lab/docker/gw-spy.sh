#!/bin/bash
set -u
L=/home/karim/cpro-ngate-lab
docker run --rm \
  -v $L/gw-config/configuration.json:/gwconf/configuration.json:ro \
  -v $L/gw-config/ng-config-data:/etc/opt/ngate/ng-config-data:ro \
  -v $L/gw-spyraw.so:/spyraw/capishim.so:ro \
  -v $L/scripts/gw-spy-inner.sh:/inner.sh:ro \
  -v $L/logs:/caplog:rw \
  ngate-root:1.0-R2-1 bash /inner.sh
