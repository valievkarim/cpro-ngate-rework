#!/bin/bash
# Docker TUN test driver, runs ON t27. Server on host, client in container (separate netns).
set -u
L=/home/karim/cpro-ngate-lab
mkdir -p $L/logs/docker-tun
$L/pocvenv/bin/python $L/poc_server.py --host 0.0.0.0 --host-pub 192.168.2.28 --port 18446 --cert $L/pki/srv.crt --key $L/pki/srv.key > $L/logs/docker-tun/srv.log 2>&1 &
SRV=$!
sleep 2
head -n 2 $L/logs/docker-tun/srv.log
docker run --rm --privileged --device /dev/net/tun \
  -v /home/karim/cpro-ngate-lab/poc_client.py:/work/poc_client.py:ro \
  -v /home/karim/cpro-ngate-lab/scripts/tun_docker_inner.sh:/inner.sh:ro \
  -v $L/logs/docker-tun:/c \
  ubuntu:22.04 bash /inner.sh
echo SRV_LOG; grep -E "login|IP pkt|logout" $L/logs/docker-tun/srv.log | head -n 12
kill $SRV 2>/dev/null; wait $SRV 2>/dev/null || true
echo DOCKER_TUN_DONE
