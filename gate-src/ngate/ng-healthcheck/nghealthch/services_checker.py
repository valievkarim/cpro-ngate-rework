import json
import os
import threading
import time
from nghealthbase import ng_log
from .constants import Constants
import typing as tp


class ProcessStatusRefresher(threading.Thread):

    def __init__(self, interval):
        threading.Thread.__init__(self)
        self.daemon = True
        self.interval = interval
        self.start()

    def run(self):
        getStatus = CheckProcesses()
        while True:
            getStatus.updateStatusFiles()
            time.sleep(self.interval)


class CheckProcesses:
    @staticmethod
    def pid_exists(pidfile):
        if not os.path.isfile(pidfile):
            return False
        with open(pidfile, "r") as io:
            try:
                pid = int(io.read())
            except ValueError:
                raise ValueError('Unparseable pid file ' + pidfile)
            if pid < 0:
                return False
            if pid == 0:
                raise ValueError('invalid PID 0')
            try:
                os.kill(pid, 0) # Signal 0 does nothing but returns an exception if no such process exists
            except OSError as err:
                if err.errno == ProcessLookupError:
                    # ESRCH == No such process
                    return False
                elif err.errno == PermissionError:
                    # EPERM clearly means there's a process to deny access to
                    return True
                else:
                    # According to "man 2 kill" possible error values are
                    # (EINVAL, EPERM, ESRCH)
                    raise
            else:
                return True

    def getStatusByPID(self) -> tp.Tuple[list, list]:
        launchedServices = []
        disabledServices = []

        for service in Constants.RunningServicesNames.keys():
            try:
                if self.pid_exists(service):
                    launchedServices.append(Constants.RunningServicesNames[service])
                else:
                    disabledServices.append(Constants.RunningServicesNames[service])
            except Exception:
                ng_log.logErr("healthcheckd", "Getting process status for " + service,
                                  "Could not get process status, logging as inactive")
                disabledServices.append(Constants.RunningServicesNames[service])

        return launchedServices, disabledServices

    def updateStatusFiles(self) -> None:
        resultDict = {}
        launchedServicesDict = {}
        disabledServicesDict = {}
        (launchedServices, disabledServices) = self.getStatusByPID()

        for lServ in launchedServices:
            launchedServicesDict[lServ] = 'OK'

        for dServ in disabledServices:
            disabledServicesDict[dServ] = 'Failed'
            ng_log.logWarning("healthcheckd", "Running scheduled healthcheck", dServ + " is inactive.")

        resultDict.update(launchedServicesDict)
        resultDict.update(disabledServicesDict)

        with open(Constants.EXTENDED_STATUS_FILE, "w") as extended_status_file:
            json.dump(resultDict, extended_status_file, indent=2, sort_keys=True)

        with open(Constants.STATUS_FILE, "w") as status_file:
            if any([x == 'Failed' for x in resultDict.values()]):
                status_file.write('Failed')
            else:
                status_file.write('OK')

    def get_extended_healthcheck(self) -> dict:
        with open(Constants.EXTENDED_STATUS_FILE, "r") as status_file:
            return json.load(status_file)

    def get_healthcheck(self) -> bytes:
        with open(Constants.STATUS_FILE, "rb") as status_file:
            return status_file.read()

