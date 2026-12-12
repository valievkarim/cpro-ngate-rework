#!/usr/bin/env python3
"""Generate gateway configs from /gwconf/configuration.json (runs in image)."""
import sys
sys.path.insert(0, "/opt/auth-backend")
from ngconfigdemon import ng_tntconfgen, ng_ipwsserverconfgen, ng_nginxconfgen

CNF = "/gwconf/configuration.json"

tnt = ng_tntconfgen.TNTConfigGenerator(CNF).genTNTconfig()
open("/tmp/tnt.json", "w").write(tnt)
print("tnt bytes:", len(tnt), flush=True)

ipws = ng_ipwsserverconfgen.IPWSServerConfigGenerator(CNF).genIPWSServerConfig()
open("/tmp/ipws.conf", "w").write(ipws)
print("ipws bytes:", len(ipws), flush=True)

ngx = ng_nginxconfgen.NGNIXConfigGenerator(CNF).genNGNIXConfig("/etc/opt/ngate/ssl", 114)
open("/tmp/nginx.conf", "w").write(ngx)
print("nginx bytes:", len(ngx), flush=True)
print("GENCONFS_OK", flush=True)
