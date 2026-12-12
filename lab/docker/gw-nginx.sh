#!/bin/bash
set -u
L=/home/karim/cpro-ngate-lab
docker run --rm --privileged \
  -v $L/gw-config/configuration.json:/gwconf/configuration.json:ro \
  -v $L/gw-config/ng-config-data/cookie.json:/gwconf/cookie.json:ro \
  -v $L/gw-config/ng-config-data/session.json:/gwconf/session.json:ro \
  -v $L/gw-config/ng-config-data/header.json:/gwconf/header.json:ro \
  -v $L/scripts/gw-nginx-inner.sh:/inner.sh:ro \
  -v $L/scripts/gw-gen-confs.py:/inner/gen_confs.py:ro \
  ngate-root:1.0-R2-1 bash /inner.sh
