#!/bin/bash
# macOS TUN test — RUN BY THE USER with sudo (needs root for utun + routes).
# Server runs on t27 (reachable over LAN); this client runs on the Mac.
#   1) on t27: ~/cpro-ngate-lab/pocvenv/bin/python ~/cpro-ngate-lab/poc_server.py \
#        --host 0.0.0.0 --host-pub <T27_LAN_IP> --port 18447 \
#        --cert ~/cpro-ngate-lab/pki/srv.crt --key ~/cpro-ngate-lab/pki/srv.key
#   2) on mac (repo root): sudo python3 poc_client.py --url https://<T27_LAN_IP>:18447 \
#        --insecure --tun --logout
#   3) in another terminal: ping -c 3 192.168.100.1   # expect replies
#      and: netstat -rn | grep 192.168.100            # route via utun
# NOTE: macOS utun path in poc_client.py is prepared but UNTESTED
# (needs sudo, which the user runs themselves). Linux path is fully tested.
# Server TLS cert is for 127.0.0.1 only, hence --insecure on the client.
echo "See header comments. Run the server on t27, then re-run this with sudo."
echo "T27_LAN_IP=192.168.2.28 (verify with: ip -4 addr show enp0s1)"
