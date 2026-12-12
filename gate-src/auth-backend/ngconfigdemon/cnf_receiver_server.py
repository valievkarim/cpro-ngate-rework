"""Configuration HTTP Server With Upload.
This module builds on BaseHTTPServer by implementing the standard POST
requests in a fairly straightforward manner.
"""
import base64
import os
import sys
import typing as tp
import urllib.parse
import gzip
import traceback
import json
from http.server import HTTPServer
from io import BytesIO
from socketserver import ThreadingMixIn

from certool_interact import CertoolInteract

import ngconfigbase.demon
from ngate_common import ng_log, Constants
from ngate_common import run_process
from ngconfigdemon.cnf_writer import ConfigPublicationAction, CnfWriter
from ngconfigdemon.confd_config import ConfdCnfManager
from ngmgmbase.ng_log_info_download import NGInfoLogDownloader
from ngreqhandler.ng_mgm_req_handler import NGMgmReqHandler

__version__ = "3.0"


class ConfigHTTPServer(ThreadingMixIn, HTTPServer):
    pass


class ConfigDaemon(ngconfigbase.demon.Daemon):
    PID_FILE = '/var/run/ng-configd.pid'
    CONFIG_FILE = '/etc/opt/ngate/configd/node.json'

    def run(self) -> None:
        try:
            cnfMgr = ConfdCnfManager(self.CONFIG_FILE)
            cnfMgr.parseConfigFile()
            Listen = (cnfMgr.confdCnf.managementAddr, int(cnfMgr.confdCnf.managementPort))
            server = ConfigHTTPServer(Listen, CnfReceiverHandler)
            ## @todo Parametrize logs - syslog required.
            ng_log.initConfigDLog("ng-configdemon", ng_log.LogLevel.LOG_DEBUG)
            ng_log.logInfo(None, "Configuration demon starting.", None)
            server.serve_forever()
            ng_log.logInfo(None, "Configuration daemon started.", "Success")
        except IOError as e:
            sys.stderr.write("Failed to initialize configuration daemon: %s: %s\n" % (str(e), str(e.filename)))
            sys.exit(3)
        except Exception as e:
            sys.stderr.write("Failed to initialize configuration daemon: %s\n" % (str(e)))
            sys.exit(3)


class CnfReceiverHandler(NGMgmReqHandler):

    """Simple HTTP request handler with POST command.
    Can retrieve file uploaded by client.
    """

    server_version = "ng-configdemon/" + __version__

    # pylint: disable=unsubscriptable-object
    def checkStatus(self) -> tp.Tuple[bool, tp.Union[str, tp.Dict[str, tp.Any]]]:
        try:
            args = [Constants.NG_STATUS_EXEC_FNAME]
            retcode, proc_data = run_process(args)
            if retcode:
                return False, proc_data

            status_list = [s.strip() for s in proc_data.split('\n.') if (s and not s.isspace())]  # get a list of topical 'blocks'
            status_dict = {}  # type: tp.Dict[str, tp.Any]

            for item in status_list:
                header, info = item.split('\n', 1)  # just separating the block header from its contents, nothing too confusing, right?
                status_dict[header.strip()] = info.strip()  # and now we just aaaaAAAAA oh my god why

            return True, status_dict  # see, that wasn't that bad, right?

        except Exception as e:
            msg = 'Failed to get status information'
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))
            return False, msg + ': %s' % str(e)

    def do_GET(self) -> None:
        """Serve a GET request."""
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        response_status = 404
        data = ""
        url = urllib.parse.urlparse(self.path)
        if url.path.startswith("/ng_configuration_activate"):
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_configuration_activate', None)
            actionsList = []
            currentStatus = ConfigPublicationAction(-1, None,
                                                    ConfigPublicationAction.STATUS_UNEXPECTED_ERROR,
                                                    "Unknown action!")

            for actionCode, action in CnfWriter.CONFIG_ACTIVATE_ACTIONS:
                try:
                    currentStatus = action()
                except Exception as e:
                    currentStatus = ConfigPublicationAction(actionCode, None,
                                                            ConfigPublicationAction.STATUS_UNEXPECTED_ERROR,
                                                            str(e))
                    ng_log.logErr(Constants.PKI_SUPERUSER, 'Unexpected error', str(e) + '\n' + repr(traceback.format_exc()))

                actionsList.append(currentStatus.to_dict())

                if currentStatus:
                    ng_log.logInfo(Constants.PKI_SUPERUSER, 'Activating configuration', str(currentStatus))
                else:
                    ng_log.logErr(Constants.PKI_SUPERUSER, 'Activating configuration', 'Failed: ' + str(currentStatus))
                    break

            if currentStatus:
                replyData['Result'] = 0
            replyData['Actions'] = actionsList

            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_configuration_activate', None)
            data = self.getJSONReply(replyData)
            self.send_response(200)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_cert_list_get"):
            response_status, replyData = self.getCertWithContainerList()
            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_ifaces_list_get"):
            (response_status, replyData) = self.getNetIfacesList()
            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_healthcheck_get"):
            try:
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_healthcheck_get', None)
                reply = {}
                r, result = self.checkStatus()

                if not r:
                    raise Exception(result)

                reply['Status'] = result
                replyData['Reply'] = reply
                replyData['Result'] = 0
                response_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_healthcheck_get', None)
            except Exception as e:
                msg = str(e)
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_healthcheck_get', msg)
                response_status = 500
                replyData["Result"] = 3
                replyData["Reply"] = msg

            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_availability_check_get"):
            try:
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_availability_check_get', None)
                reply = {}
                reply['Status'] = 'OK'
                replyData['Reply'] = 'OK'
                replyData['Result'] = 0
                response_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_availability_check_get', None)
            except Exception as e:
                msg = str(e)
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_availability_check_get', msg)
                response_status = 500
                replyData["Result"] = 3
                replyData["Reply"] = msg

            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_info_log_get"):
            log_arch_bdata = b''
            response_status = 200
            try:
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_info_log_get', None)
                ngInfoArch = NGInfoLogDownloader()
                (status, file_path) = ngInfoArch.getMCNodeNgInfo()

                if status:
                    try:
                        with open(file_path, 'rb') as binary_arch:
                            log_arch_bdata = binary_arch.read()

                    except IOError as e:
                        msg = str(e) + ": " + file_path
                        response_status = 500
                        replyData["Reply"] = msg
                        ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_info_log_get', msg)

                else:
                    response_status = 500
                    replyData["Reply"] = file_path
                    ng_log.logErr(Constants.PKI_SUPERUSER, 'Error communicating with ng_info', file_path)

                if os.path.exists(file_path):
                    try:
                        os.remove(file_path)
                    except OSError as e:
                        msg = str(e) + ": " + file_path
                        ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_info_log_get', msg)
                        response_status = 500
                        replyData["Reply"] = msg

                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_availability_check_get', None)
            except Exception as e:
                msg = str(e)
                response_status = 500
                replyData["Reply"] = msg
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_info_log_get', msg)

            if response_status == 200:
                self.send_response(response_status)
                self.send_header("Content-type", "application/zip")
                self.end_headers()
                self.wfile.write(log_arch_bdata)
                return
            data = self.getJSONReply(replyData)
            self.send_response(response_status)
            self.send_header("Content-type", "text/plain")
            self.end_headers()
            if data is None:
                data = ""
            self.wfile.write((data + '\n').encode('utf-8'))
            return

        if url.path.startswith("/ng_cont_pubkey_get"):
            try:
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_cont_pubkey_get', None)
                response_status, replyData = self.getPubKeys()
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_cont_pubkey_get', None)
            except Exception as e:
                msg = str(e)
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_cont_pubkey_get', msg)
                response_status = 500
                replyData["Result"] = 3
                replyData["Reply"] = msg

            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "application/zip")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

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

        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]

        url = urllib.parse.urlparse(self.path)
        if url.path.startswith("/ng_configuration_upload"):
            actionsList = []
            r, info, post_data = self.deal_post_data(encoding=None)
            replyData["01 Upload configuration file:"] = info
            if not r:
                currentStatus = ConfigPublicationAction(CnfWriter.ACTION_PARSE_CONFIG, 'Parsing configuration',
                                                        ConfigPublicationAction.STATUS_PARSING_ERROR, info)
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Uploading configuration', str(currentStatus))
                actionsList.append(currentStatus.to_dict())
            ## @todo Keep it here for write to the logs!
            #            print r, info, "by: ", self.client_address
            else:
                currentStatus = ConfigPublicationAction(CnfWriter.ACTION_PARSE_CONFIG, 'Parsing configuration',
                                                        ConfigPublicationAction.STATUS_OK, info)
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Uploading configuration', str(currentStatus))
                actionsList.append(currentStatus.to_dict())

                currentStatus = CnfWriter.writeNextCnf(gzip.decompress(post_data).decode('utf-8'))
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Uploading configuration', str(currentStatus))
                actionsList.append(currentStatus.to_dict())
                if r:
                    for actionCode, action in CnfWriter.CONFG_UPLOAD_ACTIONS:
                        try:
                            currentStatus = action()
                        except Exception as e:
                            currentStatus = ConfigPublicationAction(actionCode, None,
                                                                    ConfigPublicationAction.STATUS_UNEXPECTED_ERROR,
                                                                    str(e))
                            ng_log.logErr(Constants.PKI_SUPERUSER, 'Unexpected error', str(e) + '\n' + repr(traceback.format_exc()))

                        actionsList.append(currentStatus.to_dict())

                        if currentStatus:
                            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Uploading configuration', str(currentStatus))
                        else:
                            ng_log.logErr(Constants.PKI_SUPERUSER, 'Uploading configuration', 'Failed: ' + str(currentStatus))
                            break

            if currentStatus:
                replyData['Result'] = 0
            replyData['Actions'] = actionsList

            data = self.getJSONReply(replyData)
            f = BytesIO()
            f.write(data.encode())
            length = f.tell()
            f.seek(0)
            self.send_response(200)
            self.send_header("Content-type", "text/json")
            self.send_header("Content-Length", str(length))
            self.end_headers()
            if f:
                self.copyfile(f, self.wfile)
                f.close()
            return

        if url.path.startswith("/ng_container_import"):
            try:
                r, info, post_data = self.deal_post_data()
                if not r:
                    raise RuntimeError("Unable to upload container data for import: " + info)

                CertoolInteract.contImportJson(json.loads(post_data)['user'], post_data,
                                               Constants.PKI_LONG_TIME_SYNC_CONTAINER)
                replyData["Reply"] = "Ok"
                replyData["Result"] = 0
                response_status = 200
            except Exception as e:
                response_status = 500
                replyData["Result"] = 3
                replyData["Reply"] = str(e)

            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_cert_as_cred_import"):
            try:
                r, info, post_data = self.deal_post_data()
                if not r:
                    raise RuntimeError("Unable to upload container data for import: " + info)

                cert = json.loads(post_data)  # type: tp.Dict[str, str]

                CertoolInteract.certImportCertBase64(cert['user'], Constants.PKI_NODE_STORAGE,
                                                     base64.b64encode(cert['text'].encode()).decode())
                CertoolInteract.certSetContainer(cert['user'], Constants.PKI_NODE_STORAGE, cert['serial'],
                                                 prov_type=cert['prov_type'], prov_name=cert['prov_name'])
                replyData["Reply"] = "Ok"
                replyData["Result"] = 0
                response_status = 200
            except Exception as e:
                ng_log.logErr(None, "Cert as credentials import", str(e))
                response_status = 500
                replyData["Result"] = 3
                replyData["Reply"] = str(e)

            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_route_config_apply"):
            (response_status, replyData) = self.applyRouteConfig()

            data = self.getJSONReply(replyData)
            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_api_tokens_apply"):
            (response_status, replyData) = self.applyAPITokens()

            data = self.getJSONReply(replyData)
            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_license_import"):
            (response_status, replyData) = self.importLicense()
            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_netifaces_config_apply"):
            (response_status, replyData) = self.applyNetifacesConfig()
            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        if url.path.startswith("/ng_ssh_config_apply"):
            response_status, replyData = self.applySSHConfig()
            data = self.getJSONReply(replyData)

            self.send_response(response_status)
            self.send_header("Content-type", "text/json")
            self.end_headers()
            self.wfile.write(data.encode('utf-8'))
            return

        result = "Unknown POST request (URL not recognized): ignored."
        ng_log.logErr(None, "Unknown POST request (URL not recognized): " + url.path, "ignored")
        response_status = 404
        replyData["Reply"] = result
        data = self.getJSONReply(replyData)
        self.send_response(response_status)
        self.end_headers()
        if data is None:
            data = ""
        self.wfile.write((data + '\n').encode('utf-8'))
