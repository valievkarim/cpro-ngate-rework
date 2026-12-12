#!/bin/bash
# Spy on nginx cookie check: start stack, trigger WS, dump crypto calls.
L=/home/karim/cpro-ngate-lab
docker rm -f gwspy 2>/dev/null || true
docker run -d --rm --privileged --network host --name gwspy \
  -v $L/gw-config/configuration.json:/gwconf/configuration.json:ro \
  -v $L/gw-config/ng-config-data:/etc/opt/ngate/ng-config-data:ro \
  -v $L/scripts/gw-stack-inner.sh:/inner.sh:ro \
  -v $L/scripts/gw-gen-confs.py:/inner/gen_confs.py:ro \
  -v $L/gw-spyraw.so:/spy/spyraw.so:ro \
  -v $L/logs:/caplog:rw \
  -v $L/scripts/gw-lua-overlay/ngate.lua:/opt/ngate/ng-lua/ngate.lua:ro \
  ngate-root:1.0-R2-1 bash -c 'export LD_PRELOAD=/spy/spyraw.so; bash /inner.sh' >/dev/null 2>&1 &
sleep 25
docker exec gwspy ps aux | grep -c nginx
docker logs gwspy 2>&1 | grep -E 'MASTER|START|error' | head -n 5
