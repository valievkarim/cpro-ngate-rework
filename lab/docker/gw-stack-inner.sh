#!/bin/bash
# Official gateway stack: generated configs + certs + nginx + ip-ws-proxy.
# Backend (Python) runs on the HOST :8080; this container uses --network host.
set -x
mkdir -p /data/config/ngate/ngconfig/current/configuration
mkdir -p /data/config/ngate/ngconfig/current/nginx
mkdir -p /data/config/ngate/ssl
mkdir -p /data/config/ngate/ng-config-data
mkdir -p /var/log/ngate/nginx /var/log/ngate/tnt /var/spool/tnt
mkdir -p /var/spool/nginx/proxy_temp /var/spool/nginx/client_body_temp /var/spool/nginx/uwsgi_temp
mkdir -p /var/log/nginx /var/run /etc/opt/ngate/nginx
mkdir -p /data/config/cprocsp /var/opt/cprocsp/keys/root /var/opt/cprocsp/tmp
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
S=/opt/cprocsp/sbin/aarch64/cpconfig
$S -ini '\config\apppath' -add string libcsp.so /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Image Path' /opt/cprocsp/lib/aarch64/libcsp.so >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add string 'Function Table Name' CPCSP_GetFunctionTable >/dev/null 2>&1
$S -ini '\cryptography\Defaults\Provider\Crypto-Pro GOST R 34.10-2012 KC1 CSP' -add long Type 80 >/dev/null 2>&1
$S -defprov -setdef -provtype 80 -provname 'Crypto-Pro GOST R 34.10-2012 KC1 CSP' >/dev/null 2>&1
$S -license -set 50500-10037-ELQF5-H28KM-8E6BA >/dev/null 2>&1 || true
$S -defprov -view -provtype 80 2>&1 | head -n 2
cp /gwconf/configuration.json /data/config/ngate/ngconfig/current/configuration/configuration.json
cp /gwconf/cookie.json /data/config/ngate/ng-config-data/cookie.json
cp /gwconf/session.json /data/config/ngate/ng-config-data/session.json
cp /gwconf/header.json /data/config/ngate/ng-config-data/header.json
cat > /etc/opt/ngate/nginx/mime.types <<'MIMEEOF'
types {
    text/html html htm;
    text/css css;
    application/javascript js;
    application/json json;
    image/png png;
    text/plain txt;
    application/octet-stream bin;
}
MIMEEOF
openssl req -x509 -newkey rsa:2048 -keyout /tmp/srv.key -out /tmp/srv.crt -days 30 -nodes -subj /CN=192.168.2.28 -addext subjectAltName=IP:192.168.2.28,DNS:localhost,IP:127.0.0.1 2>/dev/null
mkdir -p /etc/opt/ngate/ssl/192.168.2.28_8443
cp /tmp/srv.crt /etc/opt/ngate/ssl/192.168.2.28_8443/server_certificate.cer
cp /tmp/srv.key /etc/opt/ngate/ssl/192.168.2.28_8443/server_certificate_key.pem
/usr/bin/python3 /inner/gen_confs.py
cp /tmp/nginx.conf /etc/opt/ngate/ngconfig/current/nginx/nginx.conf
cp /tmp/ipws.conf /etc/opt/ngate/ngconfig/current/ng-ip-ws-proxy.conf
mkdir -p /etc/opt/ngate/ngconfig/current/tnt
cp /tmp/tnt.json /etc/opt/ngate/ngconfig/current/tnt/tnt_conf.json
/opt/nginx/sbin/nginx -t -c /etc/opt/ngate/ngconfig/current/nginx/nginx.conf 2>&1 | tail -n 3
echo START_IPWS
/opt/ngate/sbin/ng-ip-ws-proxy -d 2>&1 | tail -n 5; sleep 2; ps aux | grep ip-ws | grep -v grep | head -n 3
echo START_NGINX
/opt/nginx/sbin/nginx -c /etc/opt/ngate/ngconfig/current/nginx/nginx.conf 2>&1 | tail -n 3; sleep 2; ps aux | grep nginx | grep -v grep | head -n 4
echo STACK_UP; ss -ltn 2>/dev/null | grep -E '8443|8081' | head
tail -F /var/log/ngate/nginx/error.log /var/log/ngate/tnt/*.log 2>/dev/null
