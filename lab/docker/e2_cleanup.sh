#!/bin/bash
# Post-E2E cleanup on t27: stop test processes, restore host state.
pkill -f poc_server || true
sudo -n pkill -f ngatetun-1.0.20 || pkill -f ngatetun-1.0.20 || true
sudo -n pkill -f ngatetun-1.0.30 || true
pkill -f ngateconsoleclient || true
sleep 1
sudo -n rm -rf /var/opt/cprongate || true
rm -f /tmp/srvcheck.crt /home/karim/cpro-ngate-lab/e2bin/ngatetun
echo AFTER:
ps aux | grep -E "poc_server|ngatetun|ngateconsole" | grep -v grep | head -n 3 || true
echo PROCS_ABOVE
ls /var/opt/cprongate 2>&1 || true
ls /home/karim/cpro-ngate-lab/e2bin/
ip addr show | grep -c "inet 10" || echo NOTUN
echo CLEAN_DONE
