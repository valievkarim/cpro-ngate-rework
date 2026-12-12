import errno
import json
import os
import shutil
import subprocess
import time
import traceback
import typing as tp

from certool_interact import CertoolInteract

import ngconfigdemon
import ngconfigdemon.ng_PKI_gen
import ngconfigdemon.ng_health_check_confgen
import ngconfigdemon.ng_ipwsserverconfgen
import ngconfigdemon.ng_nginxconfgen
import ngconfigdemon.ng_proxyarp_vpnclusterconfgen
import ngconfigdemon.ng_routingospf_vpnclusterconfgen
import ngconfigdemon.ng_tntconfgen
import ngconfigdemon.ng_ipsec_gen
from ngate_common import ng_log, Constants, ConfigurationManager
from ngate_common import run_process, run_process_detached
from ngconfigbase.dpdk import bindDriver, get_devices_dict
from ngconfigdemon import ng_PKI_GOST_gen
from ngmgmbase.mgmbase_constants import MGMBaseConstants
from ngmgmbase.ng_ntpserverconfgen import NTPServerConfigGenerator
from ngmgmbase.ng_resolvconfgen import ResolvConfGenerator
from ngmgmbase.ng_syslog_fwdconfgen import SyslogServerFWDConfigGenerator


class ConfigPublicationAction:
    STATUS_OK, STATUS_SKIPPED, STATUS_FILE_ERROR, STATUS_CONFIG_ERROR, \
    STATUS_SERVICE_RESTART_ERROR, STATUS_SERVICE_STATUS_ERROR, STATUS_OTHER_ERROR, STATUS_UNEXPECTED_ERROR,\
    STATUS_PARSING_ERROR = range(9)

    STATUS_NAMES = [
        'OK',
        'Skipped',
        'File error',
        'Configuration logic error',
        'Service restart error',
        'Service status error',
        'Error',
        'Unexpected error',
        'Parsing error'
    ]

    def __init__(self, actionCode, actionDescription=None, status=STATUS_OK, message=''):
        """
        :param actionCode: one of the ACTION_ constants from CnfWriter
        :param actionDescription: name of the action for log output
        :param status: action status
        :param message: result description
        """
        self.actionCode = actionCode
        self.actionDescription = actionDescription
        self.status = status
        self.message = message

    def to_dict(self):  # yeah, yeah, i know there's a magic method for that in py3, but this ain't py fucking 3 now is it?
        """
        :return: a dict to return to ng-admin
        """
        return {
            'action': self.actionCode,
            'status': self.status,
            'message': self.message
        }

    def __str__(self):
        """
        :return: string representation for log output
        """
        action_name = self.actionDescription or 'Action {0}'.format(self.actionCode)
        return action_name + ' - ' + self.STATUS_NAMES[self.status] + ((': ' + self.message) if self.message else '')

    def __bool__(self):
        return self.status == self.STATUS_OK or self.status == self.STATUS_SKIPPED

    __nonzero__ = __bool__


class CnfWriter:
    CONFG_UPLOAD_ACTIONS = []  # type: tp.List[tp.Any]
    CONFIG_ACTIVATE_ACTIONS = []  # type: tp.List[tp.Any]

    ACTION_UPLOAD_CONFIG, ACTION_WRITE_CONFIG, ACTION_PARSE_CONFIG, ACTION_GENERATE_GOST_PKI, ACTION_VALIDATE_GOST_PKI, \
    ACTION_GENERATE_PKI, ACTION_GENERATE_NGINX_CONFIG, ACTION_GENERATE_RESOLV_CONF, ACTION_VALIDATE_NGINX_CONFIG, \
    ACTION_GENERATE_TNT_CONFIG, ACTION_GENERATE_IP_WS_CONFIG, ACTION_GENERATE_NTP_CONFIG, \
    ACTION_GENERATE_PROXYARP_CONFIG, ACTION_GENERATE_ROUTING_OSPF_CONFIG, ACTION_GENERATE_SYSLOG_CONFIG, \
    ACTION_GENERATE_HEALTHCHECK_CONFIG, ACTION_GENERATE_KEYS, ACTION_ACTIVATE_CONFIG, ACTION_CLEAN_UP_GOST_PKI, \
    ACTION_VALIDATE_GOST_PKI_AGAIN, ACTION_ACTIVATE_SESSION_KEYS, ACTION_RESTART_TNT, ACTION_CHECK_TNT, \
    ACTION_RESTART_AUTHENTICATION, ACTION_CHECK_AUTHENTICATION, ACTION_RESTART_IP_WS, ACTION_CHECK_IP_WS, \
    ACTION_RESTART_SYSCTL, ACTION_READY_NGINX, ACTION_CHECK_NGINX, ACTION_RESTART_NTP, ACTION_CHECK_NTP, \
    ACTION_RESTART_OSPFD, ACTION_RESTART_SYSLOG, ACTION_RESTART_HEALTHCHECK, \
    ACTION_RESTART_SESSION_KILLER, ACTION_UPDATE_CERT_EXPIRATIONS, ACTION_VALIDATE_DIR_SERVICE_CONFIG, \
    ACTION_GENERATE_IPSEC, ACTION_ACTIVATE_IPSEC = range(40)

    @staticmethod
    def getNextID() -> int:
        f = None
        try:
            if not os.path.exists(Constants.CONFIG_PREFIX):
                os.mkdir(Constants.CONFIG_PREFIX, Constants.CONFIG_CREATE_MODE)
            if not os.path.exists(Constants.CONFIG_NEXT_ID):
                open(Constants.CONFIG_NEXT_ID, 'w').close()
            f = open(Constants.CONFIG_NEXT_ID, 'r', Constants.CONFIG_CREATE_MODE)
            num_str = f.readline()
            if num_str is None or num_str.strip() == '':
                num_str = '1'

            num = int(num_str)

        except IOError as e:
            msg = "Error happens"
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise
        finally:
            if f is not None:
                f.close()

        return num

    @staticmethod
    def incNextID() -> None:
        try:
            if not os.path.exists(Constants.CONFIG_PREFIX):
                os.mkdir(Constants.CONFIG_PREFIX, Constants.CONFIG_CREATE_MODE)
            if not os.path.exists(Constants.CONFIG_NEXT_ID):
                open(Constants.CONFIG_NEXT_ID, 'w').close()
            f = open(Constants.CONFIG_NEXT_ID, 'r+', Constants.CONFIG_CREATE_MODE)

            try:
                num_str = f.readline()
                if num_str is None or num_str.strip() == '':
                    num_str = '0'

                config_id = int(num_str) + 1

                attempts = 100
                while attempts > 0 and os.path.exists(Constants.CONFIG_PREFIX + str(config_id)):
                    attempts -= 1
                    config_id += 1

                f.seek(0)
                f.truncate(0)
                f.write(str(config_id))
            finally:
                f.close()

        except IOError as e:
            msg = "Error happens"
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise

    @staticmethod
    def writeNextCnf(config: str) -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Writing next configuration', '...')
            CnfWriter.incNextID()
            cnfID = CnfWriter.getNextID()
            cnfDir = Constants.CONFIG_PREFIX + str(cnfID)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Writing next configuration to directory ' + cnfDir, '...')
            os.mkdir(cnfDir, Constants.CONFIG_CREATE_MODE)
            if os.path.exists(Constants.CONFIG_NEXT_PATH):
                os.unlink(Constants.CONFIG_NEXT_PATH)
            os.symlink(cnfDir, Constants.CONFIG_NEXT_PATH)
            if not os.path.exists(Constants.CONFIG_NEXT_CNF_PATH):
                os.mkdir(Constants.CONFIG_NEXT_CNF_PATH, Constants.CONFIG_CREATE_MODE)
            if not os.path.exists(Constants.CONFIG_NEXT_CNF_FNAME):
                open(Constants.CONFIG_NEXT_CNF_FNAME, 'wb').close()

            with open(Constants.CONFIG_NEXT_CNF_FNAME, 'wb') as f:
                f.write(config.encode('utf8'))

            return ConfigPublicationAction(CnfWriter.ACTION_WRITE_CONFIG, 'Writing next configuration')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Writing next configuration - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_WRITE_CONFIG, 'Writing next configuration',
                                           ConfigPublicationAction.STATUS_FILE_ERROR, str(e))

    @staticmethod
    def activateNextCnf() -> ConfigPublicationAction:
        try:
            cnfID = CnfWriter.getNextID()
            cnfDir = Constants.CONFIG_PREFIX + str(cnfID)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Activating next configuration in directory ' + cnfDir, '...')
            if os.path.exists(Constants.CONFIG_CURRENT_PATH):
                os.unlink(Constants.CONFIG_CURRENT_PATH)
            os.symlink(cnfDir, Constants.CONFIG_CURRENT_PATH)
            return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_CONFIG, 'Activating configuration')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Activating configuration - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_CONFIG, 'Activating configuration',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def parseNextCnf() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Parsing next configuration', '...')
            cnfMgr = ConfigurationManager(Constants.CONFIG_NEXT_CNF_FNAME)
            cnfMgr.parseConfigFile()
            return ConfigPublicationAction(CnfWriter.ACTION_PARSE_CONFIG, 'Parsing configuration')
        except KeyError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Parsing configuration - parsing error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_PARSE_CONFIG, 'Parsing configuration',
                                           ConfigPublicationAction.STATUS_PARSING_ERROR, 'Missing key: ' + str(e))
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Parsing configuration - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_PARSE_CONFIG, 'Parsing configuration',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def gen_PKI_GOST() -> ConfigPublicationAction:
        try:
            cnfID = CnfWriter.getNextID()
            pkiGen = ng_PKI_GOST_gen.PKI_GOST_Generator(Constants.CONFIG_NEXT_CNF_FNAME)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating GOST PKI', '...')
            pkiGen.genPKI_GOST(cnfID)
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_GOST_PKI, 'Generating GOST PKI')
        except ValueError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating GOST PKI - configuration error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_GOST_PKI, 'Generating GOST PKI',
                                           ConfigPublicationAction.STATUS_CONFIG_ERROR, str(e))
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating GOST PKI - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_GOST_PKI, 'Generating GOST PKI',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def validate_PKI_GOST() -> ConfigPublicationAction:
        try:
            cnfID = CnfWriter.getNextID()
            pkiGen = ng_PKI_GOST_gen.PKI_GOST_Generator(Constants.CONFIG_NEXT_CNF_FNAME)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Validating GOST PKI', '...')
            pkiGen.validatePKI_GOST(cnfID)
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_GOST_PKI, 'Validating GOST PKI')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Validating GOST PKI - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_GOST_PKI, 'Validating GOST PKI',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def validate_PKI_GOST2() -> ConfigPublicationAction:
        try:
            cnfID = CnfWriter.getNextID()
            pkiGen = ng_PKI_GOST_gen.PKI_GOST_Generator(Constants.CONFIG_CURRENT_CNF_FNAME)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Validating GOST PKI 2', '...')
            pkiGen.validatePKI_GOST(cnfID)
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_GOST_PKI_AGAIN, 'Validating GOST PKI (final)')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Cleaning up GOST PKI (final) - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_GOST_PKI_AGAIN, 'Validating GOST PKI (final)',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def cleanup_PKI_GOST() -> ConfigPublicationAction:
        try:
            cnfID = CnfWriter.getNextID()
            pkiGen = ng_PKI_GOST_gen.PKI_GOST_Generator(Constants.CONFIG_NEXT_CNF_FNAME)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Cleaning up GOST PKI', '...')
            pkiGen.cleanupPKI_GOST(cnfID)
            return ConfigPublicationAction(CnfWriter.ACTION_CLEAN_UP_GOST_PKI, 'Cleaning up GOST PKI')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Cleaning up GOST PKI - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_CLEAN_UP_GOST_PKI, 'Cleaning up GOST PKI',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def gen_PKI_Files() -> ConfigPublicationAction:
        try:
            cnfID = CnfWriter.getNextID()
            sslDir = Constants.CONFIG_SSL_PREFIX + str(cnfID)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating PKI files SSL dir ' + sslDir, '...')
            confGen = ngconfigdemon.ng_PKI_gen.PKI_FilesGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
            if not os.path.exists(sslDir):
                os.mkdir(sslDir, Constants.CONFIG_CREATE_MODE)

            status = confGen.gen_PKI_Files(sslDir)
            if not status:
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Something went wrong while generating PKI files SSL dir '
                              + sslDir, '...')

            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_PKI, 'Generating PKI')
        except ValueError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating PKI - configuration error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_PKI, 'Generating PKI',
                                           ConfigPublicationAction.STATUS_CONFIG_ERROR, str(e))
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating PKI - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_PKI, 'Generating PKI',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def genNGINXConfig() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating NGINX config', '...')
            cnfID = CnfWriter.getNextID()
            sslDir = Constants.CONFIG_SSL_PREFIX + str(cnfID)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating NGINX config: SSL dir ' + sslDir, '...')
            confGen = ngconfigdemon.ng_nginxconfgen.NGNIXConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
            config = confGen.genNGNIXConfig(sslDir, cnfID)
            if not os.path.exists(Constants.CONFIG_NGINX_CNF_PATH):
                os.mkdir(Constants.CONFIG_NGINX_CNF_PATH, Constants.CONFIG_CREATE_MODE)

            with open(Constants.CONFIG_NGINX_CNF_FNAME, 'wb') as f:
                f.write(config.encode('utf8'))

            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_NGINX_CONFIG, 'Generating WEB config')
        except ValueError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating WEB config - configuration error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_NGINX_CONFIG, 'Generating WEB config',
                                           ConfigPublicationAction.STATUS_CONFIG_ERROR, str(e))
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating WEB config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_NGINX_CONFIG, 'Generating WEB config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def genTNTConfig() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating TNT config', '...')
            confGen = ngconfigdemon.ng_tntconfgen.TNTConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
            config = confGen.genTNTconfig()
            if not os.path.exists(Constants.CONFIG_TNT_CNF_PATH):
                os.mkdir(Constants.CONFIG_TNT_CNF_PATH, Constants.CONFIG_CREATE_MODE)

            with open(Constants.CONFIG_TNT_CNF_FNAME, 'wb') as f:
                f.write(config.encode('utf8'))

            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_TNT_CONFIG, 'Generating TNT config')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating TNT config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_TNT_CONFIG, 'Generating TNT config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def genIPSecConfig() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating IPsec config', '...')
            cnfID = CnfWriter.getNextID()
            confGen = ngconfigdemon.ng_ipsec_gen.IPSecConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME, cnfID=cnfID)
            if confGen.cnfMgr.serverCnf.cluster.allowIPsec:
                swanctl_config = confGen.genSwanctlConfig()
                fstack_config = confGen.genFStackConfig()

                if swanctl_config and fstack_config:
                    confGen.makePSKFiles()

                    if not os.path.exists(Constants.CONFIG_IPSEC_CNF_PATH_NEXT):
                        os.mkdir(Constants.CONFIG_IPSEC_CNF_PATH_NEXT, Constants.CONFIG_CREATE_MODE)

                    with open(Constants.CONFIG_IPSEC_SWANCTL_CNF_NAME_NEXT, 'w') as f:
                        f.write(swanctl_config)

                    with open(Constants.CONFIG_IPSEC_FSTACK_FILE_PATH_NEXT, 'w') as f:
                        f.write(fstack_config)

                    return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_IPSEC, 'Generating IPsec config')

            if os.path.exists(Constants.CONFIG_IPSEC_CNF_PATH_NEXT):
                os.unlink(Constants.CONFIG_IPSEC_CNF_PATH_NEXT)
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Skipping generating IPsec config', '...')
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_IPSEC,
                                           'Generating IPsec config',
                                           ConfigPublicationAction.STATUS_SKIPPED)
        except Exception as e:
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_IPSEC, 'Generating IPsec config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def genIPWSServer() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating IP WS config', '...')
            confGen = ngconfigdemon.ng_ipwsserverconfgen.IPWSServerConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
            config = confGen.genIPWSServerConfig()
            if not os.path.exists(Constants.CONFIG_IPWSSRV_CNF_PATH):
                os.mkdir(Constants.CONFIG_IPWSSRV_CNF_PATH, Constants.CONFIG_CREATE_MODE)

            with open(Constants.CONFIG_IPWSSRV_CNF_FNAME, 'wb') as f:
                f.write(config.encode('utf8'))

            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_IP_WS_CONFIG, 'Generating IP WS config')
        except ValueError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating IP WS config - configuration error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_IP_WS_CONFIG, 'Generating IP WS config',
                                           ConfigPublicationAction.STATUS_CONFIG_ERROR, str(e))
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating IP WS config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_IP_WS_CONFIG, 'Generating IP WS config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def genResolvConfFile() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating resolv.conf file', '...')
            fileGen = ResolvConfGenerator()
            cnfMgr = ConfigurationManager(Constants.CONFIG_NEXT_CNF_FNAME)
            cnfMgr.parseConfigFile()
            configDict = {'DNSServer': cnfMgr.serverCnf.DNSServer, 'DNSSearchDomain': cnfMgr.serverCnf.DNSSearchDomain}

            (status, resolvfile) = fileGen.genResolvConf(configDict)
            # if status is false then resolv.conf file won't be edited
            if not status or not isinstance(resolvfile, str):
                return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_RESOLV_CONF, 'Generating DNS config',
                                               ConfigPublicationAction.STATUS_SKIPPED)

            with open(MGMBaseConstants.NG_RESOLV_CONF_FNAME, 'wb') as f:
                f.write(resolvfile.encode('utf8'))

            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_RESOLV_CONF, 'Generating DNS config')
        except ValueError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating DNS config - configuration error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_RESOLV_CONF, 'Generating DNS config',
                                           ConfigPublicationAction.STATUS_CONFIG_ERROR, str(e))
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating DNS config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_RESOLV_CONF, 'Generating DNS config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def validateNGINXConfig() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Validating NGIXN config', '...')
            args = [Constants.NGINX_EXEC_FNAME, "-t", "-c", Constants.CONFIG_NGINX_CNF_FNAME]
            retcode, proc_data = run_process(args)
            if retcode:
                return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_NGINX_CONFIG, 'Validating WEB config',
                                               ConfigPublicationAction.STATUS_CONFIG_ERROR, proc_data)
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_NGINX_CONFIG, 'Validating WEB config')

        except subprocess.CalledProcessError as e:
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_NGINX_CONFIG, 'Validating WEB config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def validateDirServiceConfig() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Validating directory service config', '...')
            args = [Constants.DIRECTORY_SERVICE_PATH, "--config-check-only",
                    "-C", Constants.CONFIG_NEXT_CNF_FNAME,
                    "--cookie-key-file", Constants.NG_COOKIE_KEY_DISABLED_FILE]
            retcode, proc_data = run_process(args)
            if retcode:
                return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_DIR_SERVICE_CONFIG,
                                               'Validating directory service config',
                                               ConfigPublicationAction.STATUS_CONFIG_ERROR, proc_data)
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_DIR_SERVICE_CONFIG,
                                           'Validating directory service config')

        except subprocess.CalledProcessError as e:
            return ConfigPublicationAction(CnfWriter.ACTION_VALIDATE_DIR_SERVICE_CONFIG,
                                           'Validating directory service config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def makeKeyFiles() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Making cookie, session and headers key files', '...')
            cnfMgr = ConfigurationManager(Constants.CONFIG_NEXT_CNF_FNAME)
            cnfMgr.parseConfigFile()

            if not os.path.exists(Constants.NG_KEYS_PATH):
                os.mkdir(Constants.NG_KEYS_PATH)

            js = dict()
            js["Seed"] = cnfMgr.serverCnf.cookieSeed
            js["Version"] = 1
            js["PubKey"] = cnfMgr.serverCnf.cookiePubKey
            key = CertoolInteract.contDiversifyPrivateKey(Constants.PKI_SUPERUSER,
                                                          Constants.PKI_MC_COOKIE_CONTAINER,
                                                          json.dumps(js))
            with open(Constants.NG_COOKIE_KEY_DISABLED_FILE, "w") as f:
                json.dump(key, f)

            js = dict()
            js["Seed"] = cnfMgr.serverCnf.sessionSeed
            js["Version"] = 1
            js["PubKey"] = cnfMgr.serverCnf.sessionPubKey
            key = CertoolInteract.contDiversifyPrivateKey(Constants.PKI_SUPERUSER,
                                                          Constants.PKI_MC_SESSION_CONTAINER,
                                                          json.dumps(js))
            with open(Constants.NG_SESSION_KEY_DISABLED_FILE, "w") as f:
                json.dump(key, f)

            if cnfMgr.serverCnf.secure_headers_enabled:
                key = CertoolInteract.createKeyG28147HashGR3411(Constants.PKI_SUPERUSER,
                                                                cnfMgr.serverCnf.secure_headers_pass)
                with open(Constants.NG_SECURE_HEADERS_KEY_DISABLED_FILE, "w") as f:
                    json.dump(key, f)

            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_KEYS, 'Generating key files')

        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating key files - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_KEYS, 'Generating key files',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def applyKeyFiles() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Activating keys', '...')

            if os.path.exists(Constants.NG_COOKIE_KEY_FILE):
                shutil.copy(Constants.NG_COOKIE_KEY_FILE, Constants.NG_COOKIE_KEY_FILE + '.dump')
            shutil.move(Constants.NG_COOKIE_KEY_DISABLED_FILE, Constants.NG_COOKIE_KEY_FILE)

            if os.path.exists(Constants.NG_SESSION_KEY_FILE):
                shutil.copy(Constants.NG_SESSION_KEY_FILE, Constants.NG_SESSION_KEY_FILE + '.dump')
            shutil.move(Constants.NG_SESSION_KEY_DISABLED_FILE, Constants.NG_SESSION_KEY_FILE)

            if os.path.exists(Constants.NG_SECURE_HEADERS_KEY_FILE):
                shutil.copy(Constants.NG_SECURE_HEADERS_KEY_FILE, Constants.NG_SECURE_HEADERS_KEY_FILE + '.dump')
            if os.path.exists(Constants.NG_SECURE_HEADERS_KEY_DISABLED_FILE):
                shutil.move(Constants.NG_SECURE_HEADERS_KEY_DISABLED_FILE, Constants.NG_SECURE_HEADERS_KEY_FILE)

            if os.path.exists(Constants.NG_COOKIE_KEY_FILE + '.dump'):
                os.remove(Constants.NG_COOKIE_KEY_FILE + '.dump')
            if os.path.exists(Constants.NG_SESSION_KEY_FILE + '.dump'):
                os.remove(Constants.NG_SESSION_KEY_FILE + '.dump')
            if os.path.exists(Constants.NG_SECURE_HEADERS_KEY_FILE + '.dump'):
                os.remove(Constants.NG_SECURE_HEADERS_KEY_FILE + '.dump')

            return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_SESSION_KEYS, 'Activating keys')

        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Activating keys - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            if os.path.exists(Constants.NG_COOKIE_KEY_FILE + '.dump'):
                shutil.move(Constants.NG_COOKIE_KEY_FILE + ".dump", Constants.NG_COOKIE_KEY_FILE)
            if os.path.exists(Constants.NG_SESSION_KEY_FILE + '.dump'):
                shutil.move(Constants.NG_SESSION_KEY_FILE + ".dump", Constants.NG_SESSION_KEY_FILE)

            return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_SESSION_KEYS, 'Activating keys',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def check_pid(pid) -> bool:
        """Check whether pid exists in the current process table.
        UNIX only.
        """
        if pid < 0:
            return False
        if pid == 0:
            # According to "man 2 kill" PID 0 refers to every process
            # in the process group of the calling process.
            # On certain systems 0 is a valid PID but we have no way
            # to know that in a portable fashion.
            raise ValueError('invalid PID 0')
        try:
            os.kill(pid, 0)
        except OSError as err:
            if err.errno == errno.ESRCH:
                # ESRCH == No such process
                return False
            elif err.errno == errno.EPERM:
                # EPERM clearly means there's a process to deny access to
                return True
            # According to "man 2 kill" possible error values are
            # (EINVAL, EPERM, ESRCH)
            raise
        else:
            return True

    @staticmethod
    def ifProcessRunning(pid_file) -> bool:
        pid = None  # type: tp.Optional[int]
        try:
            with open(pid_file, 'r') as f:
                pid = int(f.read().strip())
        except IOError:
            pid = None
        except ValueError:  # Empty PID file.
            pid = None
        except SystemExit:
            pid = None

        if pid is not None and CnfWriter.check_pid(pid):
            return True
        return False

    @staticmethod
    def getProcessStatus(pid_file) -> int:
        if CnfWriter.ifProcessRunning(pid_file):
            return ConfigPublicationAction.STATUS_OK

        return ConfigPublicationAction.STATUS_SERVICE_STATUS_ERROR

    @staticmethod
    def isNGINXrunning() -> bool:
        return CnfWriter.ifProcessRunning(Constants.NGINX_PID_FNAME)

    @staticmethod
    def reloadNGINXCnf() -> ConfigPublicationAction:
        args = [Constants.NGINX_EXEC_FNAME, "-s", "reload"]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_READY_NGINX, 'Restarting NGINX',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_READY_NGINX, 'Restarting NGINX')

    @staticmethod
    def startNGINX() -> ConfigPublicationAction:
        args = [Constants.NGINX_EXEC_FNAME]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_READY_NGINX, 'Starting NGINX',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_READY_NGINX, 'Starting NGINX')

    @staticmethod
    def restartDirectoryService() -> ConfigPublicationAction:
        args = ["systemctl", "restart", Constants.DIRECTORY_SERVICE_NAME]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_AUTHENTICATION, 'Restarting authentication service',
                                           ConfigPublicationAction.STATUS_SERVICE_STATUS_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_AUTHENTICATION, 'Restarting authentication service')

    @staticmethod
    def stopDirectoryService() -> tp.Tuple[int, str]:
        args = ["systemctl", "stop", Constants.DIRECTORY_SERVICE_NAME]
        return run_process(args)

    @staticmethod
    def restartIPWS() -> ConfigPublicationAction:
        args = ["service", "ng-ip-ws-proxy", "restart"]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_IP_WS, 'Restarting IP WS service',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_IP_WS, 'Restarting IP WS service')

    @staticmethod
    def checkAuthHTTP() -> ConfigPublicationAction:
        return ConfigPublicationAction(CnfWriter.ACTION_CHECK_AUTHENTICATION, 'Checking authentication service',
                                       CnfWriter.getProcessStatus(Constants.DIRECTORY_SERVICE_PID_FNAME))

    @staticmethod
    def checkIPWS() -> ConfigPublicationAction:
        return ConfigPublicationAction(CnfWriter.ACTION_CHECK_IP_WS, 'Checking IP WS service',
                                       CnfWriter.getProcessStatus(Constants.IP_WS_PID_FNAME))

    @staticmethod
    def checkNGINIX() -> ConfigPublicationAction:
        return ConfigPublicationAction(CnfWriter.ACTION_CHECK_NGINX, 'Checking NGINX',
                                       CnfWriter.getProcessStatus(Constants.NGINX_PID_FNAME))

    @staticmethod
    def checkTNT() -> ConfigPublicationAction:
        time.sleep(2)
        return ConfigPublicationAction(CnfWriter.ACTION_CHECK_TNT, 'Checking TNT',
                                       CnfWriter.getProcessStatus(Constants.TNT_PID_FNAME))

    @staticmethod
    def restartTNT() -> ConfigPublicationAction:
        args = ["systemctl", "stop", "tarantool@ng_tnt"]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_TNT, 'Restarting TNT',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)

        for the_file in os.listdir(Constants.TNT_WORK_DIR):
            file_path = os.path.join(Constants.TNT_WORK_DIR, the_file)
            try:
                if os.path.exists(file_path):
                    os.unlink(file_path)
            except Exception as e:
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error deleting file ' + file_path, str(e))

        args = ["systemctl", "start", "tarantool@ng_tnt"]
        retcode, proc_data = run_process_detached(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_TNT, 'Restarting TNT',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)

        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_TNT, 'Restarting TNT')

    @staticmethod
    def activateIPSecConfig() -> ConfigPublicationAction:
        if os.path.exists(Constants.CONFIG_IPSEC_CNF_PATH_CURRENT):
            try:
                all_devices = get_devices_dict()
                with open(Constants.NG_IPSEC_INTERFACES_FNAME, 'r') as f:
                    dpdk_device_settings = json.loads(f.read())
                    dpdk_device_settings = {slot: iface for slot, iface in dpdk_device_settings.items() if slot in all_devices}
            except Exception as e:
                return ConfigPublicationAction(
                    CnfWriter.ACTION_ACTIVATE_IPSEC,
                    "Activating IPsec",
                    ConfigPublicationAction.STATUS_CONFIG_ERROR,
                    'IPsec interfaces not configured'
                )
            try:
                for pci_slot, device_dict in dpdk_device_settings.items():
                    was_bound = False
                    for dpdk_driver in Constants.IPSEC_KERNEL_DRIVER_TO_DPDK_DRIVER[device_dict['kernel_driver']]:
                        try:
                            ng_log.logInfo(Constants.PKI_SUPERUSER,
                                           f'Binding DPDK driver {dpdk_driver} for {pci_slot}', '...')
                            bindDriver(pci_slot, dpdk_driver)
                            ng_log.logInfo(Constants.PKI_SUPERUSER,
                                           f'Bound DPDK driver {dpdk_driver} for {pci_slot}', 'Success')
                            was_bound = True
                            break
                        except RuntimeError as e:
                            ng_log.logErr(Constants.PKI_SUPERUSER,
                                          f'Binding DPDK driver {dpdk_driver} for {pci_slot} error',
                                          str(e) + '\n' + repr(traceback.format_exc()))
                    if not was_bound:
                        dpdk_drivers = str(device_dict['kernel_driver'])
                        msg = f'Error: bind failed for {pci_slot} - cannot bind to neither of {dpdk_drivers} drivers'
                        ng_log.logErr(Constants.PKI_SUPERUSER, msg, 'Aborting')
                        raise RuntimeError(msg)

            except KeyError as e:
                return ConfigPublicationAction(
                    CnfWriter.ACTION_ACTIVATE_IPSEC,
                    "Activating IPsec",
                    ConfigPublicationAction.STATUS_CONFIG_ERROR, 'Unknown kernel driver: {}'.format(str(e))
                )

            args_routing = ["systemctl", "stop", "ng-route-ipsec"]
            retcode, proc_data = run_process(args_routing)
            if retcode:
                return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_IPSEC,
                                               "Activating IPsec", ConfigPublicationAction.STATUS_CONFIG_ERROR, 'stopping ng-route-ipsec error: ' + proc_data)

            args_charon = ["systemctl", "stop", "ng-charon-fstack"]
            retcode, proc_data = run_process(args_charon)
            if retcode:
                return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_IPSEC,
                                               "Activating IPsec", ConfigPublicationAction.STATUS_CONFIG_ERROR, 'stopping charon error: ' + proc_data)

            
            args_charon = ["systemctl", "start", "ng-charon-fstack"]
            retcode, proc_data = run_process(args_charon)
            if retcode:
                return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_IPSEC,
                                               "Activating IPsec", ConfigPublicationAction.STATUS_CONFIG_ERROR, 'charon error: ' + proc_data)
            
            args_routing = ["systemctl", "start", "ng-route-ipsec"]
            retcode, proc_data = run_process(args_routing)
            if retcode:
                return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_IPSEC,
                                               "Activating IPsec", ConfigPublicationAction.STATUS_CONFIG_ERROR, 'starting ng-route-ipsec error: ' + proc_data)


            args_swan_step1 = ["swanctl", "--load-all"]
            retcode, proc_data = run_process_detached(args_swan_step1)
            if retcode:
                return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_IPSEC,
                                               "Activating IPsec", ConfigPublicationAction.STATUS_CONFIG_ERROR, proc_data)

            return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_IPSEC, 'Activating IPsec')
        else:
            # just in case it was already on. not even checking the return code -- if it wasn't on, there's going to be an error message that we don't care about
            args_charon = ["systemctl", "stop", "ng-charon-fstack"]
            retcode, proc_data = run_process(args_charon)
            return ConfigPublicationAction(CnfWriter.ACTION_ACTIVATE_IPSEC, 'Activating IPsec',
                                           ConfigPublicationAction.STATUS_SKIPPED)

    @staticmethod
    def restartTimesyncd() -> ConfigPublicationAction:
        args = ["systemctl", "restart", "systemd-timesyncd"]
        retcode, proc_data = run_process(args)

        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_NTP, 'Restarting timesyncd',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)

        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_NTP, 'Restarting timesyncd')

    @staticmethod
    def checkTimesyncd() -> ConfigPublicationAction:
        args = ["ps", "aux"]
        retcode, proc_data = run_process(args)

        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_CHECK_NTP, 'Checking timesyncd',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, proc_data)

        if "systemd-timesyncd" in proc_data:
            return ConfigPublicationAction(CnfWriter.ACTION_CHECK_NTP, 'Checking timesyncd')

        return ConfigPublicationAction(CnfWriter.ACTION_CHECK_NTP, 'Checking timesyncd',
                                       ConfigPublicationAction.STATUS_SERVICE_STATUS_ERROR)

    # ProxyARP
    @staticmethod
    def restartSysctl() -> ConfigPublicationAction:
        args = ["systemctl", "restart", "systemd-sysctl"]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_SYSCTL, 'Restarting sysctl',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_SYSCTL, 'Restarting sysctl')

    # RoutingOSPF OSPFD
    @staticmethod
    def restartFrrOSPFD() -> ConfigPublicationAction:
        args = ["systemctl", "restart", "frr"]
        retcode, proc_data = run_process(args)
        if retcode:
           return ConfigPublicationAction(CnfWriter.ACTION_RESTART_OSPFD, 'Restarting OSPFD',
                                          ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_OSPFD, 'Restarting OSPFD')

    # Restart Syslog
    @staticmethod
    def restartSyslog() -> ConfigPublicationAction:
        args = ["systemctl", "restart", "rsyslog"]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_SYSLOG, 'Restarting rsyslog',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_SYSLOG, 'Restarting rsyslog')

    # Restart Healthcheck
    @staticmethod
    def restartHealthcheck() -> ConfigPublicationAction:
        args = ["systemctl", "restart", "ng-healthcheck"]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_HEALTHCHECK, 'Restarting ng-healthcheck',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_HEALTHCHECK, 'Restarting ng-healthcheck')

    # Restart Session-killer
    @staticmethod
    def restartSessionKiller() -> ConfigPublicationAction:
        args = ["systemctl", "restart", "ng-session-killer"]
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_RESTART_SESSION_KILLER, 'Restarting ng-session-killer',
                                           ConfigPublicationAction.STATUS_SERVICE_RESTART_ERROR, proc_data)
        return ConfigPublicationAction(CnfWriter.ACTION_RESTART_SESSION_KILLER, 'Restarting ng-session-killer')

    # Update certificates and keys expiration dates
    @staticmethod
    def updateCertExpirations() -> ConfigPublicationAction:
        args = ['/opt/ngate/sbin/ng-cred-expiry', '--infra', '--service', '--all', '--json', '--zero-exit']
        retcode, proc_data = run_process(args)
        if retcode:
            return ConfigPublicationAction(CnfWriter.ACTION_UPDATE_CERT_EXPIRATIONS,
                                           'Update certificate expiration data',
                                           ConfigPublicationAction.STATUS_UNEXPECTED_ERROR, proc_data)

        if os.path.exists(Constants.NG_CERT_EXPIRATION_DATA_DIR):
            if not os.path.isdir(Constants.NG_CERT_EXPIRATION_DATA_DIR):
                os.unlink(Constants.NG_CERT_EXPIRATION_DATA_DIR)

        if not os.path.exists(Constants.NG_CERT_EXPIRATION_DATA_DIR):
            os.mkdir(Constants.NG_CERT_EXPIRATION_DATA_DIR)

        with open(Constants.NG_CERT_EXPIRATION_DATA_DIR + Constants.NG_CERT_EXPIRATION_DATA_FILE, 'wb') as f:
            f.write(proc_data.encode('utf8'))

        return ConfigPublicationAction(CnfWriter.ACTION_UPDATE_CERT_EXPIRATIONS, 'Update certificate expiration data')

    @staticmethod
    def genSyslogForwardingConfigFile() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating 03-ngate-syslog-fwd.conf', '...')
            fileGen = SyslogServerFWDConfigGenerator()
            cnfMgr = ConfigurationManager(Constants.CONFIG_NEXT_CNF_FNAME)
            cnfMgr.parseConfigFile()
            status, confText = fileGen.genSyslogForwardingConfig(cnfMgr.serverCnf.forwardSyslogLogs,
                                                                 cnfMgr.serverCnf.SyslogServer)

            if not status:
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Skipping generating 03-ngate-syslog-fwd.conf file', '...')
                return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_SYSLOG_CONFIG, 'Generating syslog config',
                                               ConfigPublicationAction.STATUS_SKIPPED)

            with open(MGMBaseConstants.NG_RSYSLOG_FWD_FNAME, 'wb') as f:
                f.write(confText.encode('utf8'))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_SYSLOG_CONFIG, 'Generating syslog config')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating syslog config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_SYSLOG_CONFIG, 'Generating syslog config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def genNTPServerConfigFile() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating timesyncd.conf', '...')

            fileGen = NTPServerConfigGenerator()
            cnfMgr = ConfigurationManager(Constants.CONFIG_NEXT_CNF_FNAME)
            cnfMgr.parseConfigFile()
            status, confText = fileGen.genNTPServerConfig({'NTPServers': cnfMgr.serverCnf.NTPServers})

            if not status or not isinstance(confText, str):
                return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_NTP_CONFIG, 'Generating timesyncd config',
                                               ConfigPublicationAction.STATUS_SKIPPED)

            with open(MGMBaseConstants.NTP_CNF_FNAME, 'wb') as f:
                f.write(confText.encode('utf8'))

            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_NTP_CONFIG, 'Generating timesyncd config')

        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating timesyncd config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_NTP_CONFIG, 'Generating timesyncd config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    # VPN Balancing ProxyARP
    @staticmethod
    def genProxyARPConfigFile() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating 99-proxyarp.conf', '...')
            fileGen = ngconfigdemon.ng_proxyarp_vpnclusterconfgen.ProxyARPBalancingConfGenerator(
                Constants.CONFIG_NEXT_CNF_FNAME)
            (status, proxyarpfile) = fileGen.genProxyARPConf()
            if not status:
                return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_PROXYARP_CONFIG, 'Generating ProxyARP config',
                                               ConfigPublicationAction.STATUS_SKIPPED)

            with open(Constants.PROXY_ARP_FNAME, 'wb') as f:
                f.write(proxyarpfile.encode('utf8'))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_PROXYARP_CONFIG, 'Generating ProxyARP config')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating ProxyARP config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_PROXYARP_CONFIG, 'Generating ProxyARP config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    # VPN Balancing RoutingOSPF
    @staticmethod
    def genRoutingOSPFConfigFiles() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating frr.conf and daemons', '...')
            fileGen = ngconfigdemon.ng_routingospf_vpnclusterconfgen.RoutingOSPFBalancingConfGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
            routingospf_daemonsfile, routingospf_ospfdfile = fileGen.genRoutingOSPFConf()
            if not routingospf_ospfdfile and not routingospf_daemonsfile:
                return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_ROUTING_OSPF_CONFIG,
                                               'Generating OSPF config', ConfigPublicationAction.STATUS_SKIPPED)
            # Frr
            if routingospf_daemonsfile:
                with open(Constants.OSPF_FRR_DAEMONS_FNAME, 'wb') as f:
                    f.write(routingospf_daemonsfile.encode('utf8'))
            # OSPDF
            if routingospf_ospfdfile:
                with open(Constants.OSPF_FRR_OSPFD_FNAME, 'wb') as f1:
                    f1.write(routingospf_ospfdfile.encode('utf8'))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_ROUTING_OSPF_CONFIG,
                                           'Generating OSPF config')
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating OSPF config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_ROUTING_OSPF_CONFIG,
                                           'Generating OSPF config', ConfigPublicationAction.STATUS_OTHER_ERROR,
                                           str(e))

    # Health Check Node's IP Address and Refresh Time
    @staticmethod
    def getHealthCheckConfigFile() -> ConfigPublicationAction:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating ng-health-check.conf', '...')
            fileGen = ngconfigdemon.ng_health_check_confgen.HealthCheckConfigGenerator(
                Constants.CONFIG_NEXT_CNF_FNAME)
            healthcheckfile = fileGen.genHealthCheckConfig()
            if not os.path.exists(Constants.NG_HEALTH_CHECK_CONF_DIR):
                os.makedirs(Constants.NG_HEALTH_CHECK_CONF_DIR, exist_ok=True)
            if healthcheckfile == {}:
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Skipping generating ng-health-check.conf file', '...')
                return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_HEALTHCHECK_CONFIG,
                                               'Generating ng-healthcheck config',
                                               ConfigPublicationAction.STATUS_SKIPPED)
            with open(Constants.NG_HEALTH_CHECK_CONF_FILE, 'wb') as f:
                f.write(healthcheckfile.encode('utf8'))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_HEALTHCHECK_CONFIG,
                                           'Generating ng-healthcheck config')
        except ValueError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating ng-healthcheck config - configuration error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_HEALTHCHECK_CONFIG,
                                           'Generating ng-healthcheck config',
                                           ConfigPublicationAction.STATUS_CONFIG_ERROR, str(e))
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Generating ng-healthcheck config - other error',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return ConfigPublicationAction(CnfWriter.ACTION_GENERATE_HEALTHCHECK_CONFIG,
                                           'Generating ng-healthcheck config',
                                           ConfigPublicationAction.STATUS_OTHER_ERROR, str(e))

    @staticmethod
    def readyNGINX() -> ConfigPublicationAction:
        if not CnfWriter.isNGINXrunning():
            return CnfWriter.startNGINX()
        return CnfWriter.reloadNGINXCnf()


CnfWriter.CONFG_UPLOAD_ACTIONS = [
    (CnfWriter.ACTION_PARSE_CONFIG, CnfWriter.parseNextCnf),
    (CnfWriter.ACTION_GENERATE_GOST_PKI, CnfWriter.gen_PKI_GOST),
    (CnfWriter.ACTION_VALIDATE_GOST_PKI, CnfWriter.validate_PKI_GOST),
    (CnfWriter.ACTION_GENERATE_PKI, CnfWriter.gen_PKI_Files),
    (CnfWriter.ACTION_GENERATE_NGINX_CONFIG, CnfWriter.genNGINXConfig),
    (CnfWriter.ACTION_GENERATE_RESOLV_CONF, CnfWriter.genResolvConfFile),
    (CnfWriter.ACTION_VALIDATE_NGINX_CONFIG, CnfWriter.validateNGINXConfig),
    (CnfWriter.ACTION_GENERATE_IPSEC, CnfWriter.genIPSecConfig),
    (CnfWriter.ACTION_GENERATE_TNT_CONFIG, CnfWriter.genTNTConfig),
    (CnfWriter.ACTION_GENERATE_IP_WS_CONFIG, CnfWriter.genIPWSServer),
    (CnfWriter.ACTION_GENERATE_NTP_CONFIG, CnfWriter.genNTPServerConfigFile),
    (CnfWriter.ACTION_GENERATE_PROXYARP_CONFIG, CnfWriter.genProxyARPConfigFile),
    (CnfWriter.ACTION_GENERATE_ROUTING_OSPF_CONFIG, CnfWriter.genRoutingOSPFConfigFiles),
    (CnfWriter.ACTION_GENERATE_SYSLOG_CONFIG, CnfWriter.genSyslogForwardingConfigFile),
    (CnfWriter.ACTION_GENERATE_HEALTHCHECK_CONFIG, CnfWriter.getHealthCheckConfigFile),
    (CnfWriter.ACTION_GENERATE_KEYS, CnfWriter.makeKeyFiles),
    (CnfWriter.ACTION_VALIDATE_DIR_SERVICE_CONFIG, CnfWriter.validateDirServiceConfig),
]

# @todo: Make a generator for simple service restart functions
CnfWriter.CONFIG_ACTIVATE_ACTIONS = [
    (CnfWriter.ACTION_ACTIVATE_CONFIG, CnfWriter.activateNextCnf),
    (CnfWriter.ACTION_CLEAN_UP_GOST_PKI, CnfWriter.cleanup_PKI_GOST),
    (CnfWriter.ACTION_VALIDATE_GOST_PKI_AGAIN, CnfWriter.validate_PKI_GOST2),
    (CnfWriter.ACTION_ACTIVATE_SESSION_KEYS, CnfWriter.applyKeyFiles),
    (CnfWriter.ACTION_ACTIVATE_IPSEC, CnfWriter.activateIPSecConfig),
    (CnfWriter.ACTION_RESTART_TNT, CnfWriter.restartTNT),
    (CnfWriter.ACTION_CHECK_TNT, CnfWriter.checkTNT),
    (CnfWriter.ACTION_RESTART_AUTHENTICATION, CnfWriter.restartDirectoryService),
    (CnfWriter.ACTION_CHECK_AUTHENTICATION, CnfWriter.checkAuthHTTP),
    (CnfWriter.ACTION_RESTART_IP_WS, CnfWriter.restartIPWS),
    (CnfWriter.ACTION_CHECK_IP_WS, CnfWriter.checkIPWS),
    (CnfWriter.ACTION_RESTART_SYSCTL, CnfWriter.restartSysctl),
    (CnfWriter.ACTION_READY_NGINX, CnfWriter.readyNGINX),
    (CnfWriter.ACTION_CHECK_NGINX, CnfWriter.checkNGINIX),
    (CnfWriter.ACTION_RESTART_NTP, CnfWriter.restartTimesyncd),
    (CnfWriter.ACTION_CHECK_NTP, CnfWriter.checkTimesyncd),
    (CnfWriter.ACTION_RESTART_OSPFD, CnfWriter.restartFrrOSPFD),
    (CnfWriter.ACTION_RESTART_SYSLOG, CnfWriter.restartSyslog),
    (CnfWriter.ACTION_RESTART_HEALTHCHECK, CnfWriter.restartHealthcheck),
    (CnfWriter.ACTION_RESTART_SESSION_KILLER, CnfWriter.restartSessionKiller),
    (CnfWriter.ACTION_UPDATE_CERT_EXPIRATIONS, CnfWriter.updateCertExpirations)
]
