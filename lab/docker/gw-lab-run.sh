#!/bin/bash
# (Re)launch the official-gateway lab container on t27.
# Official nginx + official ip-ws-proxy + host Python backend.
# Lab shims (NOT production): res_access.lua bypasses CSP-cookie-HMAC +
# TNT check_access and validates the raw cookie against the Python backend.
# Needs on t27: ~/cpro-ngate-lab/{poc_client.py,pocvenv,gw-config,scripts/*,gw-spyraw.so,logs}
# Backend must already run on host 127.0.0.1:8080 (see gw-stack.sh).
set -u
L=/home/karim/cpro-ngate-lab
docker rm -f gwspy >/dev/null 2>&1 || true
docker run -d --rm --privileged --network host --name gwspy \
  -v $L/scripts/gw-gen-confs.py:/inner/gen_confs.py:ro \
  -v $L/gw-spyraw.so:/spy/spyraw.so:ro \
  -v $L/logs:/caplog:rw \
  -v $L/scripts/gw-lua-overlay/ngate.lua:/opt/ngate/ng-lua/ngate.lua:ro \
  -v $L/scripts/gw-lua-overlay/res_access.lua:/opt/ngate/ng-lua/res_access.lua:ro \
  -v $L/scripts/gw-lua-overlay/ng_tunnel_logout.lua:/opt/ngate/ng-lua/ng_tunnel_logout.lua:ro \
  -v $L/gw-config/configuration.json:/gwconf/configuration.json:ro \
  -v $L/gw-config/ng-config-data:/etc/opt/ngate/ng-config-data:ro \
  -v $L/scripts/gw-stack-inner.sh:/inner.sh:ro \
  -v /dev/log:/dev/log \
  ngate-root:1.0-R2-1 bash -c 'export LD_PRELOAD=/spy/spyraw.so; bash /inner.sh'
sleep 10
docker logs gwspy 2>&1 | tail -n 8
echo LAB_RUN_DONE
