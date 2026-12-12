#!/usr/bin/env python3

import os
import subprocess
import sys

from constants import StatusInfoConstants
from ngate_common import is_node


def report_creds_expiry(cmd: str, res_file: str) -> bool:
    try:
        cmd_param = cmd.split()
        proc = subprocess.Popen(cmd_param, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        output, error = proc.communicate()

        if error:
            print('Error running process: ' + error.decode(), file=sys.stderr)

        with open(res_file, 'w') as f:
            f.write(str(proc.returncode))
    except Exception as e:
        print('Error: ' + str(e))
        return False

    return True


def report_service_creds_expiry() -> bool:
    cmd_now = '/opt/ngate/sbin/ng-cred-expiry --service --no-config'
    cmd_future = cmd_now + ' --future ' + str(StatusInfoConstants.REPORT_FUTURE_MONTHS)
    return report_creds_expiry(cmd_now, StatusInfoConstants.REPORT_CRED_EXPIRY_SERVICE_NOW) \
           and report_creds_expiry(cmd_future, StatusInfoConstants.REPORT_CRED_EXPIRY_SERVICE_FUTURE)


def report_infra_creds_expiry() -> bool:
    cmd_now = '/opt/ngate/sbin/ng-cred-expiry --infra --no-config'
    cmd_future = cmd_now + ' --future ' + str(StatusInfoConstants.REPORT_FUTURE_MONTHS)
    return report_creds_expiry(cmd_now, StatusInfoConstants.REPORT_CRED_EXPIRY_INFRA_NOW) \
           and report_creds_expiry(cmd_future, StatusInfoConstants.REPORT_CRED_EXPIRY_INFRA_FUTURE)


def report_config_creds_expiry() -> bool:
    cmd_now = '/opt/ngate/sbin/ng-cred-expiry'
    cmd_future = cmd_now + ' --future ' + str(StatusInfoConstants.REPORT_FUTURE_MONTHS)
    return report_creds_expiry(cmd_now, StatusInfoConstants.REPORT_CRED_EXPIRY_CONFIG_NOW) \
           and report_creds_expiry(cmd_future, StatusInfoConstants.REPORT_CRED_EXPIRY_CONFIG_FUTURE)

if __name__ == '__main__':

    res = True
    try:
        if os.getuid() != 0:
            print('Sorry, root privileges required.', file=sys.stderr)
            sys.exit(StatusInfoConstants.RESULT_PROCESS_ERROR)

        res = report_service_creds_expiry() and res
        res = report_infra_creds_expiry() and res 

        if is_node():
            res = report_config_creds_expiry() and res

    except Exception as e:
        print(e, file=sys.stderr)
        sys.exit(StatusInfoConstants.RESULT_UNDETERMINED)

    if res:
        sys.exit(StatusInfoConstants.RESULT_OK)
    else:
        sys.exit(StatusInfoConstants.RESULT_PROCESS_ERROR)
