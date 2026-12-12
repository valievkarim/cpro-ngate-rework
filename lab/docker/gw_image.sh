#!/bin/bash
# Import gateway rootfs as a docker image on t27.
set -u
L=/home/karim/cpro-ngate-lab
cd $L/gate-root
tar -c . | docker import - ngate-root:1.0-R2-1
docker images ngate-root 2>&1 | head -n 3
echo IMPORT_DONE
