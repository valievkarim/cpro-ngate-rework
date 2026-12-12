#!/bin/bash
mkdir -p /data/config/ngate/ngconfig/current/configuration /data/config/ngate/ngconfig/current/nginx /data/config/ngate/ssl /data/config/ngate/ng-config-data /var/log/ngate/nginx /var/spool/tnt /etc/opt/ngate/nginx /var/spool/nginx/proxy_temp /var/spool/nginx/client_body_temp /var/spool/nginx/uwsgi_temp /var/log/nginx
mkdir -p /var/run /var/log/nginx
cp /gwconf/configuration.json /data/config/ngate/ngconfig/current/configuration/configuration.json
cp /gwconf/cookie.json /data/config/ngate/ng-config-data/cookie.json
cp /gwconf/session.json /data/config/ngate/ng-config-data/session.json
cp /gwconf/header.json /data/config/ngate/ng-config-data/header.json
cat > /etc/opt/ngate/nginx/mime.types <<'MIMEEOF'
types {
    text/html html htm shtml;
    text/css css;
    application/javascript js;
    application/json json;
    image/png png;
    text/plain txt;
    application/octet-stream bin;
}
MIMEEOF
openssl req -x509 -newkey rsa:2048 -keyout /tmp/srv.key -out /tmp/srv.crt -days 30 -nodes -subj /CN=192.168.2.28 -addext subjectAltName=IP:192.168.2.28 2>/dev/null
mkdir -p /etc/opt/ngate/ssl/192.168.2.28_8443
cp /tmp/srv.crt /etc/opt/ngate/ssl/192.168.2.28_8443/server_certificate.cer
cp /tmp/srv.key /etc/opt/ngate/ssl/192.168.2.28_8443/server_certificate_key.pem
cd /opt/auth-backend
/usr/bin/python3 /inner/gen_confs.py >/dev/null 2>&1
cp /tmp/nginx.conf /etc/opt/ngate/ngconfig/current/nginx/nginx.conf
cp /tmp/nginx.conf /etc/opt/ngate/ngconfig/current/nginx/nginx.conf
cp /tmp/ipws.conf /etc/opt/ngate/ngconfig/current/ipws.conf
mkdir -p /etc/opt/ngate/ngconfig/current/tnt
cp /tmp/tnt.json /etc/opt/ngate/ngconfig/current/tnt/tnt_conf.json
echo NGINX_START
/opt/nginx/sbin/nginx -c /etc/opt/ngate/ngconfig/current/nginx/nginx.conf 2>&1 | head -n 5
sleep 3
echo PROCS
ps aux | grep -E "nginx" | grep -v grep | head -n 6
echo CURL_TEST
/usr/bin/python3 -c "import ssl,socket; c=ssl._create_unverified_context(); s=c.wrap_socket(socket.create_connection(('127.0.0.1',8443)),server_hostname='x'); s.sendall(b'GET /ng_login_and_cln_tunnels HTTP/1.0\r\n\r\n'); print(s.recv(200))" 2>&1 | head -n 3
echo ERROR_LOG
tail -n 20 /var/log/ngate/nginx/error.log 2>/dev/null || tail -n 20 /var/log/nginx/error.log 2>/dev/null || echo NO_LOG
echo STACK_NGINX_DONE
