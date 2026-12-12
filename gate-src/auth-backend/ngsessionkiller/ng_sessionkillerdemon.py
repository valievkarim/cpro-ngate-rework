import ipaddress
import json
import os.path
import sys
import time
import traceback
import typing as tp
import urllib.parse
from http.server import HTTPServer
from socketserver import ThreadingMixIn

import tarantool  # type: ignore

import ngconfigbase.demon
from ngate_common import ng_log, Constants, HTTPPortal, ConfigurationManager
from ngreqhandler.req_handler import NGReqHandler
from ngsessionkiller.session_killer_thread import SessionKiller
from .db_session import SessionMgr
from .sessionkiller_constants import SessionKillerConstants

__version__ = "3.0"


class SessKillerMgr:
    cnfMgr     = None  # type: ConfigurationManager
    sessionMgr = None  # type: SessionMgr
    anyTunnel = False

    def __init__(self, cnfMgr: ConfigurationManager, sessionMgr: SessionMgr, anyTunnel: bool):
        self.cnfMgr = cnfMgr
        self.sessionMgr = sessionMgr
        self.anyTunnel = anyTunnel


## @todo Get rid of these global variables. But how?
sessionKillerMgr = None  # type: tp.Optional[SessKillerMgr]
api_tokens = {}  # type: tp.Dict[str, tp.Dict[str, tp.Any]]
cnfMgr = None


def initEnv(configfile) -> None:
    global sessionKillerMgr, api_tokens, cnfMgr
    try:
        cnfMgr = ConfigurationManager(configfile)
        cnfMgr.parseConfigFile()

        anyTunnel = False

        for site in cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal) and site.tunnel:
                anyTunnel = True
                break

        sessionMgr = SessionMgr(cnfMgr)

        sessionKillerMgr = SessKillerMgr(cnfMgr, sessionMgr, anyTunnel)
        if os.path.exists(Constants.API_TOKENS_PATH):
            with open(Constants.API_TOKENS_PATH, 'r') as f:
                api_tokens = json.load(f).get('tokens', {})
    except Exception as e:
        sys.stderr.write("Failed to initialize:%s\n" % (str(e)))
        sys.exit(3)


class SessKillHTTPServer(ThreadingMixIn, HTTPServer):
    pass


class SessionKillerDemon(ngconfigbase.demon.Daemon):
    def __init__(self, pidfile: str, configfile: str, noSyslog: bool) -> None:
        super(SessionKillerDemon, self).__init__(pidfile)
        self.configfile = configfile
        self.noSyslog = noSyslog

    def run(self) -> None:
        try:
            Listen = (SessionKillerConstants.SESS_KILL_LISTEN_ADDR, int(SessionKillerConstants.SESS_KILL_LISTEN_PORT))


            ng_log.initAuthDLog("ng-session-killer",
                                             ng_log.LogLevel.LOG_DEBUG,
                                             self.noSyslog)

            initEnv(self.configfile)

            if sessionKillerMgr is None:
                raise RuntimeError("Managers are not initialized")

            ng_log.initAuthDLog("ng-session-killer",
                                             sessionKillerMgr.cnfMgr.serverCnf.backendLogMaxLevel,
                                             self.noSyslog)

            def handler(*args: tp.Any) -> SessKillReqHandler:
                return SessKillReqHandler(sessionKillerMgr.cnfMgr, sessionKillerMgr.sessionMgr, sessionKillerMgr.anyTunnel, *args)  # type: ignore

            server = SessKillHTTPServer(Listen, handler)
            SessionKiller.start(sessionKillerMgr.cnfMgr, sessionKillerMgr.sessionMgr, sessionKillerMgr.anyTunnel)
            ng_log.logInfo(None, "Session killer demon starting.", None)
            server.serve_forever()
            ng_log.logInfo(None, "Session killer daemon started.", "Success")
        except IOError as e:
            sys.stderr.write("Failed to initialize session killer daemon: %s: %s\n" % (str(e), str(e.filename)))
            sys.exit(3)
        except Exception as e:
            sys.stderr.write("Failed to initialize session killer daemon: %s\n" % (str(e)))
            sys.exit(3)


class SessKillReqHandler(NGReqHandler):

    """Simple HTTP request handler with POST command.
    Can retrieve file uploaded by client.
    """

    server_version = "ng-sessionkiller/" + __version__

    def __init__(self, cnfMgr: ConfigurationManager, sessionMgr: SessionMgr, anyTunnel: bool, *args: tp.Any) -> None:
        self.anyTunnel = anyTunnel
        self.cnfMrg = cnfMgr
        self.sessionMgr = sessionMgr
        NGReqHandler.__init__(self, *args)

    def do_GET(self) -> None:
        """Serve a GET request."""
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        data = ""
        url = urllib.parse.urlparse(self.path)

        result = "Unknown GET request (URL not recognized):" + url.path + " ignored."
        ng_log.logErr(None, "Unknown GET request (URL not recognized):" + url.path, "ignored")
        response_status = 404
        replyData["Reply"] = result
        data = self.getJSONReply(replyData)

        self.send_response(response_status)
        self.send_header("Content-type", "text/plain")
        self.end_headers()
        if data is None:
            data = ""
        self.wfile.write((data + '\n').encode('utf-8'))

    def do_POST(self) -> None:
        """Serve a POST request."""

        replyData = {"Version": 1, "Result": 1}
        response_status = 500
        data = ''
        error = None

        path = str(self.path)
        if path.startswith(SessionKillerConstants.SESSION_KILLER_PREFIX):
            path = path[len(SessionKillerConstants.SESSION_KILLER_PREFIX):]
        url = urllib.parse.urlparse(path)

        try:
            if url.path.startswith("/ng_search_ip_ranges"):
                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Starting /ng_search_ip_ranges', None)

                error, call_res, call_err = None, None, None
                try:
                    call_res, call_err = self.sessionMgr.getIpPoolsStat()
                    response_status = 200
                    result = {"Version": 1, "IPranges": call_res,  "Error": None}
                except tarantool.error.DatabaseError as e:
                    result = {"Version": 1, "IPranges": [], "Error": str(e)}
                    ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Database error occurred while searching IP ranges', str(e))

                if call_err:
                    response_status = 500
                    result = {"Version": 1, "IPranges": [], "Error": str(call_err)}
                    ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Failed to search IP ranges', str(call_err))

                data = self.getJSONReply(result)

                self.send_response(response_status)
                self.send_header("Content-type", "text/json")
                self.end_headers()
                self.wfile.write(data.encode('utf-8'))
                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Finishing /ng_search_ip_ranges', None)
                return

            elif url.path.startswith("/ng_search_sessions"):
                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Starting /ng_search_sessions', None)
                r, info, post_data = self.deal_post_data()

                if not r:
                    raise RuntimeError("Unable to read data: " + info)

                dataJson = json.loads(post_data)
                sess_id, auth_type, username, login, host, cert_number, client_ip, status = None, None, None, None, None, None, None, None

                if 'SessID' in dataJson:
                    sess_id = dataJson['SessID']
                    if not sess_id:
                        sess_id = None
                if 'AuthType' in dataJson:
                    auth_type = dataJson['AuthType']
                if 'Username' in dataJson:
                    username = dataJson['Username']
                    if not username:
                        username = None
                if 'Login' in dataJson:
                    login = dataJson['Login']
                    if not login:
                        login = None
                if 'Host' in dataJson:
                    host = dataJson['Host']
                    if not host:
                        host = None
                if 'CertSerial' in dataJson:
                    cert_number = dataJson['CertSerial']
                    if not cert_number:
                        cert_number = None
                if 'ClientIP' in dataJson:
                    client_ip = dataJson['ClientIP']
                    if not isinstance(client_ip, int):
                        if not client_ip:
                            client_ip = None
                        else:
                            client_ip = int(ipaddress.IPv4Address(client_ip))
                if 'Status' in dataJson:
                    status = dataJson['Status']

                response_status = 200

                error, total_num, sessions, total_sessions = None, 0, None, 0
                try:
                    total_num, sessions, total_sessions = self.sessionMgr.searchSessions(sess_id, auth_type, username, login, host,
                                                                         cert_number, client_ip, status)
                except Exception as e:
                    error = str(e)

                if error is not None or total_num < 0 or not isinstance(sessions, list):
                    response_status = 500
                    result = {"Version": 1, "TotalNum": total_num, "TotalSessions": total_sessions, "Sessions": [],
                              "Error": error or sessions}
                    ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Failed to search sessions',
                                  error or ('DB returned ' + str(total_num)))
                else:
                    result = {"Version": 1, "Sessions": [session.toDict() for session in sessions],
                              "TotalNum": total_num, "TotalSessions": total_sessions, "Error": None}

                data = self.getJSONReply(result)

                self.send_response(response_status)
                self.send_header("Content-type", "text/json")
                self.end_headers()
                self.wfile.write(data.encode('utf-8'))
                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER,
                               'Finishing /ng_search_sessions, found: ' + str(total_num), None)
                return

            elif url.path.startswith("/ng_kill_sessions_by_id"):
                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Starting /ng_kill_sessions_by_id', None)
                r, info, post_data = self.deal_post_data()
                if not r:
                    raise RuntimeError("Unable to read data: " + info)

                dataJson = json.loads(post_data)

                if 'SessID' not in dataJson:
                    response_status = 400
                else:
                    sessions_data = dataJson["SessID"]
                    try:
                        aborted, error = self.sessionMgr.abortSessionsById(tuple(sessions_data))  # type: ignore
                        aborted_num = len(aborted)
                    except Exception as e:
                        aborted_num = -1
                        error = str(e)

                    self._process_after_tnt_kill_sessions_by_id(aborted_num, error)

                    ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER,
                                   'Finishing /ng_kill_sessions_by_id, killed: {}'.format(len(sessions_data)) +
                                   ('' if error is None else ", error:" + error), None)
                    for session_data in sessions_data:
                        ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER,
                                       'Killed: {}'.format(session_data), 'Success')
                    return

            elif url.path.startswith("/ng_kill_session_by_cert_serial"):
                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Starting /ng_kill_session_by_cert_serial', None)
                r, info, post_data = self.deal_post_data()
                if not r:
                    raise RuntimeError("Unable to read data: " + info)

                dataJson = json.loads(post_data)

                if 'certSerial' not in dataJson:
                    response_status = 400
                else:
                    aborted_ids = []  # type: tp.List[str]
                    try:
                        aborted_ids, error = self.sessionMgr.abortSessionsByCertSerial([dataJson["certSerial"],])
                    except Exception as e:
                        error = str(e)

                    self._process_after_tnt_kill_sessions_by_id(len(aborted_ids), error)

                    ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER,
                                   'Finishing /ng_kill_session_by_cert_serial, killed: ' + ', '.join(aborted_ids) +
                                   ('' if error is None else ", error:" + error), None)
                    return

            elif url.path.startswith("/ng_kill_session_external"):
                def on_error(code: int, msg: str) -> None:
                    result = {"Error": msg, "Success": False}
                    data = self.getJSONReply(result)
                    self.send_response(code)
                    self.end_headers()
                    if data is None:
                        data = ""
                    self.wfile.write((data + '\n').encode('utf-8'))
                    return None

                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Starting /ng_kill_session_external', None)

                token = self.headers.get('Authentication', None)
                if isinstance(token, str):
                    token = token.removeprefix('Bearer ')
                if token not in api_tokens or time.time() > api_tokens[token]['expiration']:
                    ng_log.logErr(None, "External session kill", "Token is missed or expired")
                    return on_error(403, 'Token expected')

                r, info, post_data = self.deal_post_data()
                if not r:
                    ng_log.logErr(None, f"External session kill by \"{api_tokens[token]['name']}\"",
                                               "Can not deal post data")
                    return on_error(400, 'Filter expected')

                dataJson = json.loads(post_data)
                ids = self._preprocess_string_list_attr(dataJson.get('id', None))
                uids = self._preprocess_string_list_attr(dataJson.get('unique_id', None))
                serials = self._preprocess_string_list_attr(dataJson.get('serial', None))
                ips = self._preprocess_string_list_attr(dataJson.get('ip', None))
                if sum(elem is not None for elem in (uids, serials, ips, ids)) != 1:
                    ng_log.logErr(None, f"External session kill by \"{api_tokens[token]['name']}\"",
                                  "Only one filter attribute allowed: id, unique_id (login), serial or ip")
                    return on_error(400, 'Only one filter attribute allowed: id, unique_id (login), serial or ip.')

                try:
                    if ids is not None:
                        aborted, error = self.sessionMgr.abortSessionsById(ids)
                    elif uids is not None:
                        aborted, error = self.sessionMgr.abortSessionsByUserUId(uids)
                    elif serials is not None:
                        aborted, error = self.sessionMgr.abortSessionsByCertSerial(serials)
                    elif ips is not None:
                        aborted, error = self.sessionMgr.abortSessionsByIp(ips)
                    else:
                        ng_log.logErr(None, f"External session kill by \"{api_tokens[token]['name']}\"",
                                                   "Unknown filer. Internal error")
                        return on_error(400, 'Unknown filer. Internal error')
                except Exception as e:
                    ng_log.logErr(None, f"External session kill by \"{api_tokens[token]['name']}\"",
                                               str(e))
                    return on_error(500, 'Internal error')

                self._process_after_tnt_kill_sessions_by_id(len(aborted), error)

                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER,
                               'Finishing /ng_kill_session_external by {}, killed: {}'.format(api_tokens[token]['name'],
                                                                                              len(aborted)) +
                               ('' if error is None else ", error:" + error), None)
                return

            else:  # Unknown URL.
                result = {"Error": "Unknown POST request (URL not recognized): ignored."}
                ng_log.logErr(None, "Unknown POST request (URL not recognized):" + url.path, "ignored")
                response_status = 404
                data = self.getJSONReply(result)
        except Exception as e:
            ng_log.logErr(None, "Exception during operation", traceback.format_exc())
            result = {"Error": 'Internal error', "Success": False}
            data = self.getJSONReply(result)

        self.send_response(response_status)
        self.end_headers()
        if data is None:
            data = ""
        self.wfile.write((data + '\n').encode('utf-8'))

    @staticmethod
    def _preprocess_string_list_attr(lst: tp.Any) -> tp.Optional[tp.List[str]]:
        if lst is None:
            return lst
        if isinstance(lst, str):
            return [lst]
        if any(not isinstance(elem, str) for elem in lst):
            raise RuntimeError("Unsupported element")
        return list(lst)

    def _process_after_tnt_kill_sessions_by_id(self, db_killed_num: int, error: tp.Optional[str]=None):
        # Disconnected - ids of sessions that was online at ip-ws-proxy
        # DisconnectedNum - number of disconnected sessions
        # KilledNum - number of sessions that was deleted at DB
        result = {"Version": 1,
                  "Success": error is None,
                  "KilledNum": db_killed_num}  # type: tp.Dict[str, tp.Any]
        if error is not None:
            result["Error"] = error
            ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Failed to kill sessions by id', error)
        response_status = 200

        data = self.getJSONReply(result)

        self.send_response(response_status)
        self.send_header("Content-type", "text/json")
        self.end_headers()
        self.wfile.write(data.encode('utf-8'))
