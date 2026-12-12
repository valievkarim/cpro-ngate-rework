#!/bin/bash
# runs on t27 — full auth matrix for poc_server/poc_client (GOST-native, no fallbacks)
set -u
cd ~/cpro-ngate-lab
mkdir -p pki logs
openssl req -x509 -newkey rsa:2048 -keyout pki/srv.key -out pki/srv.crt -days 2 -nodes -subj "/CN=127.0.0.1" -addext "subjectAltName=IP:127.0.0.1,DNS:localhost" 2>/dev/null
openssl req -x509 -newkey rsa:2048 -keyout pki/cli.key -out pki/cli.crt -days 2 -nodes -subj "/CN=poc-client" 2>/dev/null
cat pki/cli.crt > pki/cli-ca.crt
./pocvenv/bin/python poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 18443 --cert pki/srv.crt --key pki/srv.key --client-ca pki/cli-ca.crt > logs/srv.log 2>&1 &
SRV=$!
sleep 2
P=./pocvenv/bin/python
U=https://127.0.0.1:18443
run() { desc="$1"; shift; echo "--- $desc ---"; "$@" 2>&1 | tail -n 4; echo "rc=$?"; }
run "1 user/pass full flow" $P poc_client.py --url $U --insecure --ping-test --refresh --logout
run "2 wrong password (must refuse)" $P poc_client.py --url $U --insecure --username test --password wrong --expect-fail
run "3 otp missing (must refuse)" $P poc_client.py --url $U --insecure --username otpuser --password otppass --expect-fail
run "4 otp correct" $P poc_client.py --url $U --insecure --username otpuser --password otppass --otppin 1111 --otp 222222 --ping-test --logout
run "5 otp wrong (must refuse)" $P poc_client.py --url $U --insecure --username otpuser --password otppass --otppin 0000 --otp 000000 --expect-fail
run "6 extra-auth" $P poc_client.py --url $U --insecure --username extra --password test --otp 1111 --ping-test --logout
run "7 locked (must refuse)" $P poc_client.py --url $U --insecure --username locked --password test --expect-fail
run "8 anon disabled (must refuse)" $P poc_client.py --url $U --insecure --username "" --password "" --expect-fail
run "9 cert auth" $P poc_client.py --url $U --insecure --cert pki/cli.crt --key pki/cli.key --ping-test --logout
run "10 change-password then login" $P poc_client.py --url $U --insecure --username expired --password test --change-password newpass1 --ping-test --logout
echo "=== anon-allowed phase ==="
./pocvenv/bin/python poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 18444 --cert pki/srv.crt --key pki/srv.key --allow-anon > logs/srv-anon.log 2>&1 &
SRV2=$!
sleep 2
U2=https://127.0.0.1:18444
run "11 anon allowed" $P poc_client.py --url $U2 --insecure --username "" --password "" --ping-test --logout
kill $SRV2 2>/dev/null; wait $SRV2 2>/dev/null
echo "=== server log ==="
cat logs/srv.log
kill $SRV 2>/dev/null; wait $SRV 2>/dev/null; echo MATRIX_DONE
