#!/bin/bash
# nsenter strace of reader registration.
L=/home/karim/cpro-ngate-lab
docker run -d --rm --privileged --name cspdbg \
  -v $L/scripts:/scripts:ro \
  ngate-root:1.0-R2-1 sleep infinity >/dev/null
sleep 2
docker cp /usr/bin/strace cspdbg:/tmp/strace
PID=$(docker inspect -f '{{.State.Pid}}' cspdbg)
echo CONTAINER_PID=$PID
sudo -n nsenter -m -n -t $PID env LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64 /tmp/strace -f -o /tmp/full.trace /opt/cprocsp/sbin/aarch64/cpconfig -hardware reader -add hdimage -name 'HDD key storage' 2>&1 | head -n 8
echo TRACE_LINES
sudo -n nsenter -m -t $PID wc -l /tmp/full.trace
echo TAIL
sudo -n nsenter -m -t $PID tail -n 40 /tmp/full.trace
docker stop cspdbg >/dev/null
echo DBG_DONE
