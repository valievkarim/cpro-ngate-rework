#!/bin/bash
# Host network setup for the official-gateway lab on t27.
# Idempotent. Run after the gateway container is up (tun0 must exist),
# and re-run if the container/proxy recreates tun0.
# - route 10.10.10.0/24 via tun0 so kernel replies to VPN clients go back
#   through ip-ws-proxy instead of out the LAN default route
# - secondary 192.168.100.1/24 on tun0 as an in-subnet answered endpoint
#   (the pushed Subnets 192.168.100.0/24 have no other owner in the lab)
set -u
if ! ip link show tun0 >/dev/null 2>&1; then
  echo "tun0 missing: start the gateway container first"; exit 1
fi
ip route show 10.10.10.0/24 2>/dev/null | grep -q "dev tun0" \
  || sudo ip route add 10.10.10.0/24 dev tun0
ip addr show tun0 2>/dev/null | grep -q "192.168.100.1/24" \
  || sudo ip addr add 192.168.100.1/24 dev tun0
ip route show | grep -E "10.10.10.0|192.168.100" | head -n 4
echo SERVER_NET_OK
