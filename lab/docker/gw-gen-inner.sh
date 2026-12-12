#!/bin/bash
# Generate gateway configs from hand-written configuration.json
mkdir -p /data/config/ngate/ngconfig/current/configuration
mkdir -p /data/config/ngate/ngconfig/current/nginx
mkdir -p /data/config/ngate/ssl
mkdir -p /var/log/ngate/nginx /var/log/ngate/tnt /var/spool/tnt
mkdir -p /etc/opt/ngate/ngconfig/current/configuration
cp /gwconf/configuration.json /data/config/ngate/ngconfig/current/configuration/configuration.json
cd /opt/auth-backend
openssl req -x509 -newkey rsa:2048 -keyout /tmp/srv.key -out /tmp/srv.crt -days 30 -nodes -subj "/CN=192.168.2.28" -addext "subjectAltName=IP:192.168.2.28" 2>/dev/null
echo CERT_DONE
/usr/bin/python3 -c "import sys; sys.path.insert(0,'/opt/auth-backend'); from ngconfigdemon import ng_tntconfgen, ng_ipwsserverconfgen; print(open('/tmp/tnt.json','w').write(ng_tntconfgen.TNTConfigGenerator('/gwconf/configuration.json').genTNTconfig())); print(open('/tmp/ipws.conf','w').write(ng_ipwsserverconfgen.IPWSServerConfigGenerator('/gwconf/configuration.json').genIPWSServerConfig()))" 2>&1 | tail -n 6
echo GEN_DONE
/usr/bin/python3 -c "import sys; sys.path.insert(0,'/opt/auth-backend'); from ngconfigdemon import ng_nginxconfgen; g=ng_nginxconfgen.NGNIXConfigGenerator('/gwconf/configuration.json'); open('/tmp/nginx.conf','w').write(g.genNGNIXConfig('/etc/opt/ngate/ssl', 114)); print('nginx conf written')" 2>&1 | tail -n 6
mkdir -p /etc/opt/ngate/ssl/192.168.2.28_8443
cp /tmp/srv.crt /etc/opt/ngate/ssl/192.168.2.28_8443/server_certificate.cer
cp /tmp/srv.key /etc/opt/ngate/ssl/192.168.2.28_8443/server_certificate_key.pem
cp /tmp/nginx.conf /etc/opt/ngate/ngconfig/current/nginx/nginx.conf
cp /tmp/ipws.conf /etc/opt/ngate/ngconfig/current/ipws.conf
cp /tmp/tnt.json /etc/opt/ngate/ngconfig/current/tnt/tnt_conf.json 2>/dev/null || (mkdir -p /etc/opt/ngate/ngconfig/current/tnt && cp /tmp/tnt.json /etc/opt/ngate/ngconfig/current/tnt/tnt_conf.json)
ls -la /etc/opt/ngate/ngconfig/current/nginx/ 2>&1
echo NGINX_T
/opt/nginx/sbin/nginx -t -c /etc/opt/ngate/ngconfig/current/nginx/nginx.conf 2>&1 | head -n 20
echo GEN_ALL_DONE
