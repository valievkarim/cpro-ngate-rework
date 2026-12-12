#!/bin/bash
# Run the official gateway stack (detached, host network). Backend runs on t27 host.
set -u
L=/home/karim/cpro-ngate-lab
docker rm -f gwstack 2>/dev/null || true
pkill -f gw-backend.py 2>/dev/null; sleep 1; pkill -9 -f gw-backend.py 2>/dev/null; true
$L/pocvenv/bin/python $L/scripts/gw-backend.py --host 127.0.0.1 --host-pub 192.168.2.28 --port 8080 --front-port 8443 --allow-anon > $L/logs/gw-backend.log 2>&1 &
echo $! > /tmp/gwbe.pid
sleep 2; head -n 2 $L/logs/gw-backend.log
docker run -d --rm --privileged --network host --name gwstack \
  -v $L/gw-config/configuration.json:/gwconf/configuration.json:ro \
  -v $L/gw-config/ng-config-data/cookie.json:/gwconf/cookie.json:ro \
  -v $L/gw-config/ng-config-data/session.json:/gwconf/session.json:ro \
  -v $L/gw-config/ng-config-data/header.json:/gwconf/header.json:ro \
  -v $L/scripts/gw-stack-inner.sh:/inner.sh:ro \
  -v $L/scripts/gw-gen-confs.py:/inner/gen_confs.py:ro \
  ngate-root:1.0-R2-1 bash /inner.sh > $L/logs/gw-stack.log 2>&1
sleep 8
docker logs gwstack 2>&1 | tail -n 25
echo STACK_LAUNCHED
