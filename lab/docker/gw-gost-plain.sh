#!/bin/bash
# Add a loopback plaintext listener to the official nginx (t27 lab).
# Rerun after every container relaunch (config is regenerated at startup).
# Idempotent: skips if the listener already exists.
set -u
CID=$(docker ps -q -f name=gwspy)
[ -n "$CID" ] || { echo "gwspy not running"; exit 1; }
CONF=/etc/opt/ngate/ngconfig/current/nginx/nginx.conf
if docker exec gwspy grep -q "listen 127.0.0.1:18449" $CONF; then
  echo PLAIN_EXISTS
else
  docker exec gwspy sed -i 's/listen 8443 ssl;/listen 8443 ssl;\n        listen 127.0.0.1:18449;/' $CONF
  docker exec gwspy /opt/nginx/sbin/nginx -t -c $CONF 2>&1 | tail -n 1
  docker exec gwspy /opt/nginx/sbin/nginx -s reload
  sleep 1
  echo PLAIN_ADDED
fi
curl -s --max-time 10 http://127.0.0.1:18449/ng_login_and_cln_tunnels -X POST \
  --data "username=&password=" -o /tmp/plain-login.json -w "plain_http=%{http_code}\n" 2>&1 | tail -n 1
