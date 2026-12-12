#!/bin/bash
# Stop TUN test processes (client must be INTed as root to reach the child).
sudo -n pkill -INT -f "poc_client.*18445" || true
sleep 2
sudo -n pkill -f "poc_client.*18445" || true
pkill -f "poc_server.*18445" || true
sleep 1
echo AFTER
ps aux | grep -E "poc_client|poc_server" | grep -v grep | head -n 5 || true
ip addr show | grep -c "inet 10" || echo NO_TUN
