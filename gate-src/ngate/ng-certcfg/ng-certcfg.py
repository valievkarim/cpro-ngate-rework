#!/usr/bin/python3

import os
import sys
import argparse

from certcfg.constants import CertCfgConstants as Constants
from ngate_common import ng_log, CertConfigManager
from ngdlg.ngdlg import MainMenu


if __name__ == '__main__':

    arg_parser = argparse.ArgumentParser()
    MainMenu.add_args(arg_parser)

    args = arg_parser.parse_args(sys.argv[1:])

    if os.getuid() != 0:
        print(Constants.TXT_ERR_ROOT_REQUIRED)
        sys.exit(1)

    ng_log.initCertCfgLog("ng-certcfg", 4, noSyslog=args.no_syslog)

    ng_log.logInfo(Constants.PKI_SUPERUSER, "ng-certcfg started", "")

    # Read and check config file
    CertConfigManager.get_config()

    status, msg = args.func(args)
    print(msg)
    sys.exit(0 if status else 1)
