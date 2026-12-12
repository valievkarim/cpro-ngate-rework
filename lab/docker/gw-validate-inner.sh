#!/bin/bash
# Validate hand-written configuration.json with the real gateway code.
cd /opt/auth-backend
echo PY_TNT
/usr/bin/python3 -c "import sys; sys.path.insert(0,'/opt/auth-backend'); from ngconfigdemon import ng_tntconfgen; g=ng_tntconfgen.TNTConfigGenerator('/gwconf/configuration.json'); print(g.genTNTconfig())" 2>&1 | head -n 40
echo PY_IPWS
/usr/bin/python3 -c "import sys; sys.path.insert(0,'/opt/auth-backend'); from ngconfigdemon import ng_ipwsserverconfgen; g=ng_ipwsserverconfgen.IPWSServerConfigGenerator('/gwconf/configuration.json'); print(g.genIPWSServerConfig())" 2>&1 | head -n 30
echo DIRSRV_CHECK
/opt/ngate/sbin/ng-directory-service --config-check-only -C /gwconf/configuration.json 2>&1 | head -n 30
echo DONE
