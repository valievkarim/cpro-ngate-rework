from processrunner import ProcessRunner
from constants import Constants
import os


def isGate():
    if os.path.isfile(Constants.NGATE_TYPE_FILE):
        with open(Constants.NGATE_TYPE_FILE, 'r') as f:
            return "gate" in f.read().strip()
    return False


class ServicesRestart:

    def restartUwsgi(self):
        args = ["systemctl", "restart", "uwsgi"]
        (ret_code, proc_data) = ProcessRunner.runProcess(args)
        if ret_code:
            return (False, proc_data)
        return (True, "Success")
