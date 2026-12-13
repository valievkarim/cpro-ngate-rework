#!/bin/bash
# poc-stunnel.sh -- run the PoC through open-source stunnel (subprocess).
# The tunnel lives exactly as long as this script: one stunnel child
# (loopback RSA accept -> loopback plain -> GOST-TLS upstream) is spawned
# before the client starts and killed on exit (trap). No LAN ports at all.
#
#   poc-stunnel.sh --connect GW:PORT --ca CA.crt --cert LOCAL.crt --key LOCAL.key \
#       [--ciphers C] [--accept-port P] [--stunnel-bin stunnel] [--log FILE] \
#       -- python3 poc_client.py --url https://127.0.0.1:P ... (PoC args)
#
# Requires: stunnel 5.x (open source) + a GOST engine visible to it
# (engines dir or OPENSSL_ENGINES). Everything else is plain PoC + stdlib.
set -u
CONNECT=""; CA=""; CERT=""; KEY=""; CIPHERS="GOST2012-GOST8912-GOST8912"
ACCEPT_PORT="18444"; STUNNEL_BIN="stunnel"; LOG="/tmp/stunnel-redir.log"
while [ $# -gt 0 ]; do
  case "$1" in
    --connect) CONNECT="$2"; shift 2;;
    --ca) CA="$2"; shift 2;;
    --cert) CERT="$2"; shift 2;;
    --key) KEY="$2"; shift 2;;
    --ciphers) CIPHERS="$2"; shift 2;;
    --accept-port) ACCEPT_PORT="$2"; shift 2;;
    --stunnel-bin) STUNNEL_BIN="$2"; shift 2;;
    --log) LOG="$2"; shift 2;;
    --) shift; break;;
    *) echo "poc-stunnel.sh: unknown arg $1" >&2; exit 2;;
  esac
done
[ -n "$CONNECT" ] && [ -f "$CA" ] && [ -f "$CERT" ] && [ -f "$KEY" ] && [ $# -gt 0 ] \
  || { echo "usage: poc-stunnel.sh --connect H:P --ca CA --cert C --key K -- poc-args..." >&2; exit 2; }
command -v "$STUNNEL_BIN" >/dev/null || { echo "stunnel not found: $STUNNEL_BIN" >&2; exit 2; }
TPL="$(dirname "$0")/stunnel-redir.conf.tpl"
[ -f "$TPL" ] || { echo "redir template missing: $TPL" >&2; exit 2; }
CNF="$(mktemp /tmp/stunnel-redir.XXXXXX.conf)"
PORT2=$((ACCEPT_PORT + 1))
sed -e "s#@PORT@#$ACCEPT_PORT#g" -e "s#@PORT2@#$PORT2#g" -e "s#@CONNECT@#$CONNECT#g" \
    -e "s#@CIPHERS@#$CIPHERS#g" \
    -e "s#@CA@#$CA#g" -e "s#@CERT@#$CERT#g" -e "s#@KEY@#$KEY#g" \
    -e "s#@LOG@#$LOG#g" \
    "$TPL" > "$CNF"
"$STUNNEL_BIN" "$CNF" &
STUNNEL_PID=$!
cleanup() {
  kill "$STUNNEL_PID" 2>/dev/null
  wait "$STUNNEL_PID" 2>/dev/null
  rm -f "$CNF"
}
trap cleanup EXIT INT TERM
for i in $(seq 1 50); do
  (echo > /dev/tcp/127.0.0.1/$ACCEPT_PORT) 2>/dev/null && break
  sleep 0.2
done
echo "[redir] stunnel pid=$STUNNEL_PID lo:$ACCEPT_PORT (plain $PORT2) -> GOST-TLS $CONNECT" >&2
"$@"
RC=$?
echo "[redir] client exited rc=$RC" >&2
exit $RC
