#!/bin/bash
# macOS end-to-end vs the t27 lab gateway, all inside this repo.
# Stage 1 (no sudo): GOST transport + login + WS ping through a local
#   open-source stunnel child. Proves the crypto path end to end.
# Stage 2 (sudo): full --tun VPN + system ping through the tunnel.
# Needs: thirdparty/mac-gost built (lab/docker/build-mac-gost.sh),
#   lab CA at lab/pki-test-ca/ca.crt, t27 reachable at 192.168.2.28.
set -u
PROJECT="$(cd "$(dirname "$0")/../.." && pwd)"
export OPENSSL_ENGINES="$PROJECT/thirdparty/mac-gost/lib"
ST="$PROJECT/thirdparty/mac-gost/bin/stunnel"
PY="$PROJECT/mac-venv/bin/python"
[ -x "$PY" ] || PY=python3
[ -x "$ST" ] || { echo "build first: bash lab/docker/build-mac-gost.sh"; exit 1; }
[ -f "$PROJECT/lab/pki-test-ca/ca.crt" ] || { echo "lab CA missing"; exit 1; }
openssl req -x509 -newkey rsa:2048 -nodes -keyout /tmp/loopback.key -out /tmp/loopback.crt \
  -days 2 -subj "/CN=127.0.0.1" 2>/dev/null
MODE="${1:-ping}"
if [ "$MODE" = ping ]; then
  bash "$PROJECT/lab/docker/poc-stunnel.sh" \
    --stunnel-bin "$ST" --connect 192.168.2.28:18443 --ca "$PROJECT/lab/pki-test-ca/ca.crt" \
    --cert /tmp/loopback.crt --key /tmp/loopback.key \
    -- $PY "$PROJECT/poc_client.py" --url https://127.0.0.1:18444 --insecure \
      --ws-connect 127.0.0.1:18444 --ping-test --logout
elif [ "$MODE" = tun ]; then
  if [ "$(id -u)" != 0 ]; then echo "tun needs root: rerun with sudo"; exit 2; fi
  bash "$PROJECT/lab/docker/poc-stunnel.sh" \
    --stunnel-bin "$ST" --connect 192.168.2.28:18443 --ca "$PROJECT/lab/pki-test-ca/ca.crt" \
    --cert /tmp/loopback.crt --key /tmp/loopback.key \
    -- $PY "$PROJECT/poc_client.py" --url https://127.0.0.1:18444 --insecure \
      --ws-connect 127.0.0.1:18444 --tun --logout &
  CLI=$!; sleep 15
  echo "--- ping via tunnel (expect ttl=64) ---"
  ping -c 3 -t 64 192.168.100.1 || true
  wait $CLI; echo "CLIENT_EXIT=$?"
else
  echo "usage: $0 [ping|tun]"; exit 2
fi
