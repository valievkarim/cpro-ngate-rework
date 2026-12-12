#!/bin/bash
for i in 1 2 3; do
  bash ~/cpro-ngate-lab/scripts/gw-spy.sh 2>&1 | grep -E "ImportKey|can.t import" | head -n 2
  echo "--- run $i done"
done
