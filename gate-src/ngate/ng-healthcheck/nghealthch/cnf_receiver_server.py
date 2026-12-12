"""Configuration HTTP Server With Upload.
This module builds on BaseHTTPServer by implementing the standard POST
requests in a fairly straightforward manner.
"""

__version__ = "3.0"

import sys
import urllib.parse

from http.server import HTTPServer
from socketserver import ThreadingMixIn
from nghealthch.services_checker import CheckProcesses, ProcessStatusRefresher

from nghealthbase import demon
from nghealthbase import ng_log
from nghealthch.constants import Constants
from ngreqhandler.req_handler import NGReqHandler
import json
import ipaddress
import typing as tp


class ConfigHTTPServer(ThreadingMixIn, HTTPServer):
    pass


class HealthCheckDaemon(demon.Daemon):
    def __init__(self, pidfile: str, noSyslog: bool) -> None:
        super().__init__(pidfile)
        self.noSyslog = noSyslog

    @staticmethod
    def get_health_check_addr_interval() -> tp.Any:
        try:
            with open(Constants.HEALTH_CHECK_IFACE_SETTINGS, "r") as health_check_settings_file:
                health_check_settings = health_check_settings_file.read()
                health_check_settings_dict = json.loads(health_check_settings)
        except FileNotFoundError:
            return None

        return health_check_settings_dict

    def parse_health_check_addr_interval(self) -> tp.Any:
        try:
            health_check_settings = self.get_health_check_addr_interval()
            if health_check_settings is None:
                return None, None
            # health_check_settings: dict = tp.cast(dict, health_check_settings) (one of these days.)
            health_check_settings = health_check_settings['ng-health-check-config']
            health_check_addr = health_check_settings['health_check_address']
            health_check_interval = health_check_settings['health_check_interval']

        except Exception as e:
            raise ValueError("Settings is incorrect. ng-healthcheck cannot be started: %s " % str(e))

        return health_check_addr, health_check_interval

    def run(self) -> None:
        try:
            (health_check_addr, health_check_interval) = self.parse_health_check_addr_interval()
            runner_r = ProcessStatusRefresher(health_check_interval or Constants.HEALTH_CHECK_DEFAULT_INTERVAL)
            ng_log.initHealthCheckLog("ng-healthcheckd", ng_log.LogLevel.LOG_DEBUG, self.noSyslog)

            if not (health_check_addr and health_check_interval) or health_check_addr == "":
                ng_log.logInfo(None, "Healthcheck interface not configured, local data collection only.", None)
                health_check_addr = "127.0.0.1"
            Listen = (health_check_addr, Constants.HEALTH_CHECK_PORT)
            server = ConfigHTTPServer(Listen, CnfReceiverHandler)
            ## @todo Parametrize logs - syslog required.
            ng_log.logInfo(None, "Healthcheck demon starting.", None)
            try:
                ipaddress.IPv4Address(Listen[0])
                server.serve_forever()
                ng_log.logInfo(None, "Healthcheck daemon started.", "Success")
            except ipaddress.AddressValueError as e:
                ng_log.logErr(None, "Healthcheck daemon could not be started. IP Address is expected, but got %s " % str(Listen[0]), repr(e))
            except Exception as e:
                ng_log.logErr(None, "Healthcheck daemon could not be started. Unexpected error.", repr(e))

        except Exception as e:
            sys.stderr.write("Failed to initialize:%s\n" % (str(e)))
            sys.exit(3)


class CnfReceiverHandler(NGReqHandler):

    server_version = "ng-healthchecker/" + __version__  # type: str

    def do_GET(self) -> None:
        replyData = {"Version": 1, "Result": 1, "Reply": "No data"}  # type: dict
        response_status = 404  # type: int

        url = urllib.parse.urlparse(self.path)
        if url.path.startswith("/extended_healthcheck"):
            ng_log.logDebug(Constants.PKI_SUPERUSER, 'Starting /extended_healthcheck', None)
            try:
                reply = {}

                getStatus = CheckProcesses()
                extended_status = getStatus.get_extended_healthcheck()
                status = getStatus.get_healthcheck()

                reply['Status'] = extended_status
                replyData['Reply'] = reply
                replyData['Result'] = 0
                response_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Collecting extended health check ', None)
                if status != b'OK':
                    response_status = 503
                    replyData['Result'] = 1
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Healthcheck status:', status.decode())

            except Exception as e:
                msg = repr(e)
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error getting health check: ', msg)
                response_status = 500
                replyData["Result"] = 3
                replyData["Reply"] = msg

        elif url.path.startswith("/healthcheck"):
            ng_log.logDebug(Constants.PKI_SUPERUSER, 'Starting /healthcheck', None)
            status = b''
            try:
                getStatus = CheckProcesses()
                status = getStatus.get_healthcheck()

                response_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Collecting health check for node ', None)
                if status != b'OK':
                    response_status = 503
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Healthcheck status:', status.decode())

            except Exception as e:
                msg = repr(e)
                response_status = 500
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error getting health check: ', msg)

            self.send_response(response_status)
            self.send_header("Content-type", "text/plain")
            self.end_headers()
            self.wfile.write(status + b'\n')
            return

        data = self.getJSONReply(replyData)
        self.send_response(response_status)
        self.send_header("Content-type", "text/json")
        self.end_headers()
        self.wfile.write(data.encode("utf-8"))
        return
