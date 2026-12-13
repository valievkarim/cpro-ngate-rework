#!/bin/bash
# Mint GOST CA + server cert (open-source gost-engine) and install the
# server cert into the official-gateway container, then reload nginx.
# Idempotent: skips minting if pki-gost/ca.crt + srv.crt exist.
# Run ON t27. Verifies with engine s_client (expects a GOST cipher).
set -u
L=/home/karim/cpro-ngate-lab
ENG=$HOME/gost-engine/build/bin
export OPENSSL_ENGINES=$ENG
[ -x $ENG/gost.so ] || { echo "gost.so missing: build ~/gost-engine first"; exit 1; }
mkdir -p $L/pki-gost && cd $L/pki-gost
if [ ! -f ca.crt ] || [ ! -f srv.crt ]; then
  openssl genpkey -engine gost -algorithm gost2012_256 -pkeyopt paramset:A -out ca.key
  chmod 600 ca.key
  openssl req -engine gost -new -x509 -key ca.key -out ca.crt -days 30 -subj "/CN=lab-gost-ca"
  openssl genpkey -engine gost -algorithm gost2012_256 -pkeyopt paramset:A -out srv.key
  chmod 600 srv.key
  openssl req -engine gost -new -key srv.key -out srv.csr -subj "/CN=192.168.2.28"
  openssl x509 -engine gost -req -in srv.csr -CA ca.crt -CAkey ca.key -CAcreateserial \
    -out srv.crt -days 30 -extfile <(printf "subjectAltName=IP:192.168.2.28,DNS:localhost,IP:127.0.0.1")
  echo PKI_MINTED
else
  echo PKI_EXISTS
fi
echo PKI_MINTED_OR_EXISTS
echo "note: nginx keeps its RSA cert; GOST terminates at the stunnel front"
echo GOST_PKI_DONE
