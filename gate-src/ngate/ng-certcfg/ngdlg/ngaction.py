import json
import os
import shutil
import socket
import typing as tp
import locale
from datetime import datetime, timedelta
from calendar import monthrange

from dialog import Dialog  # type: ignore
from jinja2 import Environment, FileSystemLoader, select_autoescape  # type: ignore

from certcfg.constants import CertCfgConstants as Constants
from certool_interact.certool import CertoolInteract, CertRequest, CertoolException, OutputFile, InputCopyFile, \
    InputJsonFile
from ngadmin_secure import gen_secure_params
from ngadmincert_export import export_generated_cert
from ngate_common import is_mc, run_process, ng_log, CertConfigManager

LAST_PATH = ''


def fix_ascii(s: str) -> str:
    return s.encode("ascii", errors="replace").decode("utf-8")

def getServiceKeysPresenceStatuses(check_psk_storage_key: bool = True) -> tp.Dict[str, Constants.PK_STATE]:
    sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()
    statuses = {}
    if not check_psk_storage_key:
        sk_list.pop(Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX, None)

    for container in sk_list:
        status = CertoolInteract.contCheckPresent(sk_list[container], Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(container))

        statuses[container] = Constants.PK_STATE.OK if status else Constants.PK_STATE.NOT_PRESENTED
        
    status = CertoolInteract.contCheckPresent(Constants.PKI_SUPERUSER, Constants.PKI_LONG_TIME_SYNC_CONTAINER)
    statuses[Constants.PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX] = Constants.PK_STATE.OK if status else Constants.PK_STATE.NOT_PRESENTED

    return statuses

def getServiceKeysValidStatuses(presence_statuses: tp.Dict[str, Constants.PK_STATE], check_psk_storage_key: bool = True) -> tp.Dict[str, Constants.PK_STATE]:
    sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()
    statuses = {}
    if not check_psk_storage_key:
        sk_list.pop(Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX, None)

    for container in sk_list:
        if presence_statuses[container] == Constants.PK_STATE.OK:
            try:
                CertoolInteract.contExportPublicKey(sk_list[container],
                                                    Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(container))
                statuses[container] = Constants.PK_STATE.OK
            except Exception:
                statuses[container] = Constants.PK_STATE.INVALID
        else:
            statuses[container] = presence_statuses[container]

    if statuses[Constants.PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX] == Constants.PK_STATE.OK:
        try:
            CertoolInteract.contExportPublicKey(Constants.PKI_SUPERUSER, Constants.PKI_LONG_TIME_SYNC_CONTAINER)
            statuses[Constants.PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX] = Constants.PK_STATE.OK
        except Exception:
            statuses[Constants.PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX] = Constants.PK_STATE.INVALID

    return statuses

def checkServiceKeysOK(check_psk_storage_key: bool = True) -> bool:
    """
    :return: bool: whether all service containers are ok
    """
    presence_statuses = getServiceKeysPresenceStatuses(check_psk_storage_key)
    return all(status == Constants.PK_STATE.OK for status in getServiceKeysValidStatuses(presence_statuses, check_psk_storage_key).values())

def checkServiceKeysExpiration(check_psk_storage_key:bool = True) -> bool:
    presence_statuses = getServiceKeysPresenceStatuses(check_psk_storage_key)
    valid_statuses = getServiceKeysValidStatuses(presence_statuses, check_psk_storage_key)
    return all(status == Constants.PK_STATE.OK for status in getServiceKeysExpStatus(valid_statuses, check_psk_storage_key).values())

def getKeyValidToDate(container: str) -> datetime:
    valid_end_str = CertoolInteract.getKeyExpiration(Constants.PKI_SERVICE_KEYS_USERS[container],
                    Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(container))['PrivateKeyValidTo']
    return datetime.strptime(valid_end_str, Constants.EXP_DATE_FORMAT)

def checkKeyExpiration(container: str) -> bool:
    date = datetime.now()
    pk_valid_end = getKeyValidToDate(container)
    exp_status = pk_valid_end > date
    return exp_status

def checkKeyExpirationInMonth(container: str) -> bool:
    date = datetime.now()
    pk_valid_end = getKeyValidToDate(container)
    days = monthrange(date.year, (date.month % 12 + 1))[1]
    month_exp_status = pk_valid_end > date + timedelta(days=days)
    return month_exp_status

def getServiceKeysExpStatus(valid_statuses: tp.Dict[str, Constants.PK_STATE], check_psk_storage_key: bool = True) -> tp.Dict[str, Constants.PK_STATE]:
    sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()
    statuses = {}
    if not check_psk_storage_key:
        sk_list.pop(Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX, None)

    for container in sk_list:
        if valid_statuses[container] == Constants.PK_STATE.OK:
            status = checkKeyExpiration(container)
            statuses[container] = Constants.PK_STATE.OK if status else Constants.PK_STATE.EXPIRED
        else:
            statuses[container] = valid_statuses[container]

    return statuses

def checkPSKStorageKey() -> bool:
    return CertoolInteract.contCheckPresent(Constants.PKI_SUPERUSER, Constants.PKI_PSK_STORAGE_CONTAINER)

def getGammaAmount() -> int:
    """
    :return: int: amount of keys gamma is enough for
    """
    try:
        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        status = gammaStatus['Gamma']['Status']
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        if status == 0:
            return validKeys
        return 0
    except Exception:
        return 0


class ngAction:

    def do(self) -> None:
        raise NotImplementedError

    def getAbsPath(self, path: str) -> str:
        return os.path.abspath(path)

# ================================================================

class EmptyAction(ngAction):
    def do(self) -> None:
        pass

# ================================================================


class UnBindAction(ngAction):

    def do(self) -> None:
        raise NotImplementedError

    @staticmethod
    def processAdminCert(superadmin: bool, managementIP: str, mcCertSN: str, adminRootCertSN: str, rawCert: tp.Any) -> None:
        env = Environment(loader=FileSystemLoader(Constants.TEMPLATES_PATH),
                          autoescape=select_autoescape(),
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                         )
        if superadmin:
            template = env.get_template(Constants.NG_SUPERADMIN_NGINX_TEMPLATE)
        else:
            template = env.get_template(Constants.NG_ADMIN_NGINX_TEMPLATE)
        
        resultStr = template.render(managementIP=managementIP,
                                    hostname=UnBindAction.getHostname(),
                                    mcCertSN=mcCertSN,
                                    adminRootCertSN=adminRootCertSN,
                                    adminCert=rawCert)

        file_path = Constants.NG_SUPERADMIN_NGINX_CONFIG if superadmin else Constants.NG_ADMIN_NGINX_CONFIG

        with open(file_path, "w", encoding=locale.getpreferredencoding()) as f:
            f.write(resultStr)

    @staticmethod
    def processMCServiceCert(templateName: str, destination: str, managementIP: str, nodeCertSN: str, mcRootCertSN: str, rawCert: str) -> None:
        env = Environment(loader=FileSystemLoader(Constants.TEMPLATES_PATH),
                          autoescape=select_autoescape(),
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                         )
        template = env.get_template(templateName)
        
        resultStr = template.render(managementIP=managementIP,
                                    hostname=UnBindAction.getHostname(),
                                    nodeCertSN=nodeCertSN,
                                    mcRootCertSN=mcRootCertSN,
                                    nodeCert=rawCert,
                                    isWallarmDistrib=UnBindAction.isWallarm())
        
        with open(destination, "w", encoding=locale.getpreferredencoding()) as f:
            f.write(resultStr)

    @staticmethod
    def processAPIServiceCert(templateName: str, destination: str, managementIP: str, nodeCertSN: str, mcRootCertSN: str, rawCert: str) -> None:
        env = Environment(loader=FileSystemLoader(Constants.TEMPLATES_PATH),
                          autoescape=select_autoescape(),
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                         )
        template = env.get_template(templateName)

        resultStr = template.render(managementIP=managementIP,
                                    hostname=UnBindAction.getHostname(),
                                    nodeCertSN=nodeCertSN,
                                    mcRootCertSN=mcRootCertSN,
                                    apiServiceCert=rawCert,
                                    isWallarmDistrib=UnBindAction.isWallarm())

        with open(destination, "w", encoding=locale.getpreferredencoding()) as f:
            f.write(resultStr)

    @staticmethod
    def getHostname() -> str:
        return socket.getfqdn()
    
    @staticmethod
    def isWallarm() -> bool:
        try:
            with open(Constants.TYPE_FILE, 'r', encoding=locale.getpreferredencoding()) as typeFile:
                return typeFile.read().strip().lower().startswith('wl')
        except Exception:
            return False

    def notRestartWebUwsgiServices(self) -> str:
        msg = 'Web service and uWSGI service had not been restarted.'
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        return msg

    def notRestartWebServices(self) -> str:
        msg = 'Web service had not been restarted.'
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        return msg

    def restartWebServices(self) -> str:
        restartService = gen_secure_params.ServicesRestart()
        # Restart nginx
        r, reason = restartService.restartNginx()
        msg = 'Restarting Web service ' + reason
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, reason)
        msg = 'Web Services had been restarted, changes have been applied.'
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")

        return msg

    def restartWebUwsgiServices(self) -> str:
        restartService = gen_secure_params.ServicesRestart()
        # Restart nginx
        r, reason = restartService.restartNginx()
        msg = 'Restarting Web service ' + reason
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, reason)
        # Restart uWSGI
        r, reason = restartService.restartUwsgi()
        msg = 'Restarting uWSGI service ' + reason
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, reason)

        msg = 'Web and uWSGI Services had been restarted, changes have been applied.'
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")

        return msg

# ================================================================

class CertShowActBase(ngAction):
    def __init__(self, name: str):
        self.certs = []  # type: tp.List
        self.name = name

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Show " + self.name + " certificates.", "")
        if not self.certs:
            msg = 'No certificates to show.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            d.msgbox(msg, width=0, height=0)
        elif len(self.certs) == 1:
            msg = ''
            for key in [('Serial', 'Serial Number'), ('SubjectDN', 'Subject DN'), ('IssuerDN', 'Issuer DN'),
                        ('CertValidFrom', 'Certificate Valid From'), ('CertValidTo', 'Certificate Valid To')]:
                msg += key[1] + ': ' + fix_ascii(self.certs[0][key[0]]) + '\n'
            d.msgbox(msg, width=0, height=0)
        else:
            for i in range(len(self.certs)):
                msg = 'Certificate ' + str(i + 1) + "/" + str(len(self.certs)) + "\n"
                for key in [('Serial', 'Serial Number'), ('SubjectDN', 'Subject DN'), ('IssuerDN', 'Issuer DN'),
                            ('CertValidFrom', 'Certificate Valid From'), ('CertValidTo', 'Certificate Valid To')]:
                    msg += key[1] + ': ' + fix_ascii(self.certs[i][key[0]]) + '\n'
                d.msgbox(msg, width=0, height=0)

# ================================================================


class ExtGammaStatusAct(ngAction):
    def do(self) -> None:
        d = Dialog(dialog="dialog")
        _, msg = self.process()
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Requesting external status", "")
        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)

        status = gammaStatus['Gamma']['Status']
        statusText = gammaStatus['Gamma']['StatusText']
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        if status == 0:
            msg = "You have external gamma for " + str(validKeys) + " key(s)."
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            return True, msg

        msg = "External gamma damaged: " + statusText + ". Please import or generate a new one."
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        return False, msg


class ExtGammaImportAct(ngAction):
    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Importing gamma from file " + path, "")
        if not os.path.isfile(path):
            return False, "Path to external gamma should be a file."
        CertoolInteract.gammaImport(Constants.PKI_SUPERUSER, path)

        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)

        status     = gammaStatus['Gamma']['Status']
        statusText = gammaStatus['Gamma']['StatusText']
        validKeys  = gammaStatus['Gamma']['ValidForKeys']
        if status == 0:
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Imported gamma from file " + path, "Success")
            return True, "External gamma imported successfully. You have external gamma for " + str(validKeys) + " key(s)."

        ng_log.logInfo(Constants.PKI_SUPERUSER, "Importing gamma from file " + path, "Failed: " + statusText)
        return False, "External gamma import failed: " + statusText


class ExtGammaGenerateAct(ngAction):
    def __init__(self, keys: int):
        self.keys = keys

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        if d.yesno("Current external gamma will be deleted. Do you want to continue?") == d.DIALOG_OK:
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Generating gamma", "")
            CertoolInteract.gammaGenerateAndImport(Constants.PKI_SUPERUSER, self.keys)
            gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)

            status = gammaStatus['Gamma']['Status']
            statusText = gammaStatus['Gamma']['StatusText']
            validKeys = gammaStatus['Gamma']['ValidForKeys']
            if status == 0:
                msg = "External gamma generated successfully. You have external gamma for " + str(validKeys) + " key(s)."
            else:
                msg = "External gamma generation failed: " + statusText
        else:
            msg = "External gamma generation cancelled."

        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        d.msgbox(msg, width=0, height=0)


# ================================================================

class CACertImportRootAct(ngAction):

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Importing external ROOT CA certificate", LAST_PATH)
            if not os.path.isfile(LAST_PATH):
                raise RuntimeError("Path to certificate should be a file.")
            code = d.yesno(f'External CA certificate will be imported from {LAST_PATH}. '
                           'Previous certificate and internal MC key (if present) will be deleted. '
                           'Do you want to continue?', width=0, height=0)
            if code == Dialog.OK:
                parsedCert = CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, LAST_PATH)
                rootSN = parsedCert["Certificate"]["Serial"]

                CertoolInteract.certImportCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, LAST_PATH)

                try:
                    CertoolInteract.certCleanStorage(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE)
                except CertoolException as e:
                    # If storage does not exist - it's Ok.
                    ng_log.logErr(Constants.PKI_OWNER, "Can't clean " + Constants.PKI_MC_CA_STORAGE + " storage",
                                  repr(e))

                CertoolInteract.certImportCert(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE, LAST_PATH)
                CertConfigManager.get_config().mcRootCertSN = rootSN  # type: ignore
                CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
                CertConfigManager.save()  # type: ignore

                msg = f"Certificate with serial '{rootSN}' imported. "
                ng_log.logInfo(Constants.PKI_OWNER, msg, "")
                d.msgbox(msg, width=0, height=0)


class CACertImportIntermediateAct(ngAction):

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Importing external Intermediate CA certificate", LAST_PATH)
            if not os.path.isfile(LAST_PATH):
                raise RuntimeError("Path to certificate should be a file.")
            # Check certificate format.
            parsedCert = CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, LAST_PATH)
            intermSN = parsedCert["Certificate"]["Serial"]

            intermSNList = CertConfigManager.get_config().mcIntermCertList  # type: ignore

            CertoolInteract.certImportCert(Constants.PKI_SUPERUSER, Constants.PKI_INTERMEDIATE_CA_STORAGE, LAST_PATH)

            if intermSN not in intermSNList:
                intermSNList.append(intermSN)

            CertConfigManager.get_config().mcIntermCertList = intermSNList  # type: ignore
            CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = 'Import completed.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            d.msgbox(msg, width=0, height=0)


class CACertDeleteAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        code = d.yesno('External Root and Intermediate CA certificates (if present) will be deleted. Do you want to continue?', width=0, height=0)
        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Deleting external Root and Intermediate CA certificates", "")

            try:
                CertoolInteract.certCleanStorage(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE)
            except CertoolException as e:
                # If storage does not exists - it's Ok.
                ng_log.logErr(Constants.PKI_OWNER, "Can't clean " + Constants.PKI_MC_CA_STORAGE + " storage",
                                  repr(e))

            rootCertSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
            if rootCertSN is not None and rootCertSN != '':
                try:
                    CertoolInteract.certDeleteCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, rootCertSN)
                except CertoolException as e:
                    ng_log.logCrit(Constants.PKI_SUPERUSER, "Can't delete from cert with SN=" + rootCertSN + " from " +
                                   Constants.PKI_ROOT_STORAGE + " storage", repr(e))

            intermSNList = CertConfigManager.get_config().mcIntermCertList  # type: ignore
            for intermSN in intermSNList:
                if intermSN is not None and intermSN != '':
                    try:
                        CertoolInteract.certDeleteCert(Constants.PKI_SUPERUSER, Constants.PKI_INTERMEDIATE_CA_STORAGE, intermSN)
                    except CertoolException as e:
                        ng_log.logCrit(Constants.PKI_SUPERUSER, "Can't delete cert with SN=" + intermSN + " from " +
                                       Constants.PKI_INTERMEDIATE_CA_STORAGE + " storage", repr(e))


            CertConfigManager.get_config().mcRootCertSN = None  # type: ignore
            CertConfigManager.get_config().mcIntermCertList = []  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = 'External Root and Intermediate CA certificate(s) deleted.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            d.msgbox(msg, width=0, height=0)


class CACertShowRootAct(CertShowActBase):
    def __init__(self) -> None:
        CertShowActBase.__init__(self, "Root CA")
        rootCertSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootCertSN is not None and rootCertSN != '':
            with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE, rootCertSN, fout.name)
                self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)['Certificate'])


class CACertShowIntermediateAct(CertShowActBase):
    def __init__(self) -> None:
        CertShowActBase.__init__(self, "Intermediate CA")
        intermSNList = CertConfigManager.get_config().mcIntermCertList  # type: ignore
        for intermSN in intermSNList:
            if intermSN is not None and intermSN != '':
                with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                    CertoolInteract.certExportCert(Constants.PKI_SUPERUSER, Constants.PKI_INTERMEDIATE_CA_STORAGE,
                                                   intermSN, fout.name)
                    self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)['Certificate'])

# ================================================================


class APICertGenReqAct(ngAction):

    def __init__(self, values):
        self.values = values

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            d.msgbox('There is not enough external gamma for API Service Certificate generation.', width=0, height=0)
            return

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_CONTAINER):
                code = d.yesno('Previous API Service certificate and key container (if present) will be deleted. '
                               'Do you want to continue?', width=0, height=0)
            else:
                code = Dialog.OK

            if code == Dialog.OK:
                gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
                validKeys = gammaStatus['Gamma']['ValidForKeys']
                status = gammaStatus['Gamma']['Status']
                if status != 0 or validKeys == 0:
                    d.msgbox('There is not enough external gamma for API Service Certificate generation.', width=0,
                             height=0)
                    return

                ng_log.logInfo(Constants.PKI_OWNER, "Generating API Service Certificate request", "")
                req = CertRequest(self.values)
                CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_CONTAINER)
                apiCertSN = CertConfigManager.get_config().APICertSN  # type: ignore
                if apiCertSN is not None and apiCertSN != '':
                    CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_STORAGE, apiCertSN)
                CertConfigManager.get_config().APICertSN = None  # type: ignore
                CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
                CertConfigManager.save()  # type: ignore

                CertoolInteract.reqMake(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_CONTAINER,
                                        True, req, LAST_PATH, True)

                msg = f"API Service Certificate Request generated in file '{LAST_PATH}'."
                ng_log.logInfo(Constants.PKI_OWNER, msg, "")
                d.msgbox(msg, width=0, height=0)


class APICertGenerateAct(ngAction):

    def __init__(self, values):
        self.values = values

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            d.msgbox('There is not enough external gamma for API Service Certificate generation.', width=0, height=0)
            return

        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Generate Root MC certificate first.', width=0, height=0)
            return
        if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_CONTAINER):
            code = d.yesno('Previous API Service certificate and key container (if present) will be deleted. '
                           'Do you want to continue?', width=0, height=0)
        else:
            code = Dialog.OK

        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Generating API Service certificate", "")
            CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_CONTAINER)
            apiCertSN = CertConfigManager.get_config().APICertSN  # type: ignore
            if apiCertSN is not None and apiCertSN != '':
                CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_STORAGE, apiCertSN)
            req = CertRequest(self.values)
            certSN = CertoolInteract.reqMakeCert(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_CONTAINER,
                                                 Constants.PKI_API_SERVICE_STORAGE, True, req, rootSN,
                                                 Constants.PKI_MC_CA_STORAGE, True)
            CertConfigManager.get_config().APICertSN = certSN  # type: ignore
            CertConfigManager.get_config().caMode = Constants.INTERNAL_CA_MODE  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = f"API Service Certificate with serial '{certSN}' generated."
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class APICertImportAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        apiCertSN = CertConfigManager.get_config().APICertSN  # type: ignore
        if apiCertSN is not None and apiCertSN != '':
            d.msgbox("Certificate already imported.")
            return
        global LAST_PATH
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        apiCertSN = CertConfigManager.get_config().APICertSN  # type: ignore
        if apiCertSN is not None and apiCertSN != '':
            return False, "Certificate already imported."

        ng_log.logInfo(Constants.PKI_OWNER, "Importing API Service certificate", path)
        if not os.path.isfile(path):
            return False, "Path to certificate should be a file."

        # Copy certificate to /tmp/
        with InputCopyFile(Constants.PKI_OWNER, path, True) as fcertcopy:
            # Check certificate format.
            parsedCert = CertoolInteract.certParseCert(Constants.PKI_OWNER, fcertcopy.name)

            apiCertSN = CertoolInteract.reqImport(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_STORAGE,
                                                      Constants.PKI_API_SERVICE_CONTAINER, fcertcopy.name)

        CertConfigManager.get_config().APICertSN = apiCertSN  # type: ignore
        CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
        CertConfigManager.save()  # type: ignore

        if Constants.EKU_SERVER_AUTH_OID not in parsedCert['Certificate']['EKU']:
            msg = f"Certificate with serial '{apiCertSN}', imported from file '{path}', is not a server API service certificate."
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            return False, msg

        msg = f"API Service Certificate with serial '{apiCertSN}' imported from file '{path}'."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class APICertBindAct(UnBindAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Import Root MC or External CA certificate first.', width=0, height=0)
            return

        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is None or nodeCertSN == '':
            d.msgbox('Generate Node Management Server certificate first.', width=0, height=0)
            return

        mgmIP = CertConfigManager.getMgmIfaceIP()  # type: ignore
        if mgmIP is None or mgmIP == '':
            msg = 'Specify management interface with ng-netcfg tool first.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            d.msgbox(msg, width=0, height=0)
            return

        d.msgbox('Select file with API Service certificate.', width=0, height=0)
        global LAST_PATH
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

            # Restart nginx and uwsgi now or later
            code = d.yesno('You can restart Web services now or do it later.'
                           'Do you want to restart them now?', width=0, height=0)

            if code != Dialog.OK:
                msg = self.notRestartWebServices()
            else:
                msg = self.restartWebServices()

            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            return False, 'Import Root MC or External CA certificate first.'

        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is None or nodeCertSN == '':
            return False, 'Generate Node Management Server certificate first.'

        mgmIP = CertConfigManager.getMgmIfaceIP()  # type: ignore
        if mgmIP is None or mgmIP == '':
            msg = 'Specify management interface with ng-netcfg tool first.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            return False, msg

        ng_log.logInfo(Constants.PKI_SUPERUSER, "Generate bindings for API Service certificate", path)
        if not os.path.isfile(path):
            return False, "Path to certificate should be a file."

        ng_log.logInfo(Constants.PKI_SUPERUSER, "API Service certificate from file", path)
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Node Management Server IP", mgmIP)

        parsedCert = CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, path)
        UnBindAction.processAPIServiceCert(Constants.NODE_CONFIG_NGINX_API_SERVICE_TEMPLATE, Constants.NODE_CONFIG_NGINX_API_SERVICE_CONFIG,
                                          mgmIP, nodeCertSN, Constants.PKI_MC_CA_STORAGE, parsedCert["Certificate"]["RawCert"])

        parsedCertSN = parsedCert["Certificate"]["Serial"]
        msg = f"Certificate with serial '{parsedCertSN}' bound as API Service certificate. " \
              "Restart Web-Service to apply changes."

        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        return True, msg


class APICertUnbindAct(UnBindAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        code = d.yesno('API Service certificate will be unbound.'
                       'Do you want to continue?', width=0, height=0)
        if code == Dialog.OK:
            _, msg = self.process()
            d.msgbox(msg, width=0, height=0)

            # Restart nginx and uwsgi now or later
            code = d.yesno('You can restart Web services now or do it later.'
                           'Do you want to restart them now?', width=0, height=0)

            if code != Dialog.OK:
                msg = self.notRestartWebServices()
            else:
                msg = self.restartWebServices()

            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Unbinding API Service certificate", "")
        os.remove(Constants.NODE_CONFIG_NGINX_API_SERVICE_CONFIG)

        msg = 'API Service certificate unbound. Restart Web-Service to apply changes.'
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        return True, msg


class APICertExportAct(ngAction):
    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        apiCertSN = CertConfigManager.get_config().APICertSN  # type: ignore
        if apiCertSN is None or apiCertSN == '':
            return False, 'Generate API Service certificate first.'

        ng_log.logInfo(Constants.PKI_OWNER, "Exporting API Service Certificate", path)
        CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_STORAGE, apiCertSN,
                                       path)

        msg = f"API Service certificate exported to '{path}'"
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class APICertAndContDeleteAct(ngAction):
    def do(self) -> None:
        d = Dialog(dialog="dialog")
        code = d.yesno('API Service certificate and key container (if present) will be deleted. '
                       'Do you want to continue?', width=0, height=0)

        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Deleting API Service certificate and key", "")
            CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_CONTAINER)
            apiCertSN = CertConfigManager.get_config().APICertSN  # type: ignore
            if apiCertSN is not None and apiCertSN != '':
                CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_STORAGE, apiCertSN)

            CertConfigManager.get_config().APICertSN = None  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = 'API Service certificate and key deleted.'
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class APICertShowAct(CertShowActBase):
    def __init__(self):
        CertShowActBase.__init__(self, "api")
        apiCertSN = CertConfigManager.get_config().APICertSN  # type: ignore
        if apiCertSN is not None and apiCertSN != '':
            with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_API_SERVICE_STORAGE, apiCertSN, fout.name)
                self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)["Certificate"])


class APICertExportToUSBDrive(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        try:
            export_cert = GeneralCertImportExport()
            export_cert.exportCreatedCert(d, {Constants.PKI_API_SERVICE_CONTAINER_NO_PREFIX: Constants.PKI_OWNER},
                                          'API Service certificate', True)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, f"Failed while mounting USB flash device and exporting API Service certificate {repr(e)}", "")
            d.msgbox(f'Failed while mounting USB flash drive and exporting API Service certificate: {str(e)}', width=0, height=0)
# ================================================================

class MCRootCertGenerateAct(ngAction):

    def __init__(self, values) -> None:
        self.values = values

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        _, msg = self.process(self.values[0], self.values[1], self.values[2], self.values[3])
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(cn: str, o: str, ou: str, c: str) -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Generating ROOT MC certificate", "")
        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            return False, 'There is not enough external gamma for MC Root Certificate generation.'

        CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_CA_CONTAINER)

        rootCertSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootCertSN is not None and rootCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, rootCertSN)

        try:
            CertoolInteract.certCleanStorage(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE)
        except CertoolException as e:
            #If storage does not exists - it's Ok.
            ng_log.logErr(Constants.PKI_OWNER, "Can't clean " + Constants.PKI_MC_CA_STORAGE + " storage", repr(e))

        req = CertRequest((cn, o, ou, c))
        rootSN = CertoolInteract.reqMakeCert(Constants.PKI_OWNER, Constants.PKI_MC_CA_CONTAINER,
                                             Constants.PKI_MC_CA_STORAGE, False, req, None, None, True)

        CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE, rootSN, Constants.PKI_MC_ROOT_CERT_FNAME)
        CertoolInteract.certImportCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, Constants.PKI_MC_ROOT_CERT_FNAME)

        CertConfigManager.get_config().mcRootCertSN = rootSN  # type: ignore
        CertConfigManager.get_config().caMode = Constants.INTERNAL_CA_MODE  # type: ignore
        CertConfigManager.save()  # type: ignore

        msg = f"MC Root Certificate with serial '{rootSN}' generated."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


# For Node
class MCRootCertImportAct(ngAction):
    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            code = d.yesno(f'MC Root certificate will be imported from {LAST_PATH}. '
                           'Previous MC Root certificate (if any) will be deleted. '
                           'Do you want to continue?', width=0, height=0)
            if code == Dialog.OK:
                _, msg = self.process(LAST_PATH)
                d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Importing ROOT MC certificate", path)
        if not os.path.isfile(path):
            return False, "Path to certificate should be a file."
        parsedCert = CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, path)
        rootSN = parsedCert["Certificate"]["Serial"]

        rootCertSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootCertSN is not None and rootCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, rootCertSN)

        CertoolInteract.certImportCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, path)

        try:
            CertoolInteract.certCleanStorage(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE)
        except CertoolException as e:
            # If storage does not exists - it's Ok.
            ng_log.logErr(Constants.PKI_OWNER, "Can't clean " + Constants.PKI_MC_CA_STORAGE + " storage",
                              repr(e))

        CertoolInteract.certImportCert(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE, path)
        CertConfigManager.get_config().mcRootCertSN = rootSN  # type: ignore
        CertConfigManager.get_config().caMode = Constants.INTERNAL_CA_MODE  # type: ignore
        CertConfigManager.save()  # type: ignore

        msg = f"MC Root certificate with serial '{rootSN}' imported."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCRootCertExportAct(ngAction):
    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Generate ROOT MC certificate first.', width=0, height=0)
            return

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        rootSN = CertConfigManager.get_config().mcRootCertSN
        if rootSN is None or rootSN == '':
            return False, 'Generate MC Root certificate first.'

        ng_log.logInfo(Constants.PKI_OWNER, "Exporting MC Root Certificate", path)
        CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE, rootSN,
                                       path)

        msg = f"MC Root certificate exported to '{path}'"
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCRootCertDeleteAct(ngAction):
    def do(self) -> None:
        d = Dialog(dialog="dialog")
        code = d.yesno('Internal MC certificate will be deleted. Connection to MC will be lost. Do you want to continue?',
                       width=0, height=0)
        if code == Dialog.OK:
            _, msg = self.process()
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Deleting Internal MC Root certificate", "")
        rootCertSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootCertSN is not None and rootCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, rootCertSN)

        try:
            CertoolInteract.certCleanStorage(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE)
        except CertoolException as e:
            # If storage does not exists - it's Ok.
            ng_log.logErr(Constants.PKI_OWNER, "Can't clean " + Constants.PKI_MC_CA_STORAGE + " storage",
                              repr(e))

        CertConfigManager.get_config().mcRootCertSN = None  # type: ignore
        CertConfigManager.save()  # type: ignore

        msg = 'Internal MC Root certificate deleted.'
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCRootCertAndContDeleteAct(ngAction):
    def do(self) -> None:
        d = Dialog(dialog="dialog")
        code = d.yesno('Internal MC certificate and key container will be deleted. '
                       'Connection to all nodes will be lost. Do you want to continue?', width=0, height=0)
        if code == Dialog.OK:
            _, msg = self.process()
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Deleting Internal MC certificate and key", "")
        rootCertSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootCertSN is not None and rootCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_SUPERUSER, Constants.PKI_ROOT_STORAGE, rootCertSN)

        try:
            CertoolInteract.certCleanStorage(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE)
        except CertoolException as e:
            # If storage does not exists - it's Ok.
            ng_log.logErr(Constants.PKI_OWNER, "Can't clean " + Constants.PKI_MC_CA_STORAGE + " storage",
                              repr(e))

        CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_CA_CONTAINER)
        CertConfigManager.get_config().mcRootCertSN = None  # type: ignore
        CertConfigManager.save()  # type: ignore

        msg = 'Internal MC certificate and key deleted.'
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCRootCertShowAct(CertShowActBase):
    def __init__(self):
        CertShowActBase.__init__(self, "root")
        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is not None and rootSN != '':
            with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_CA_STORAGE, rootSN, fout.name)
                self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)["Certificate"])

# ================================================================

class MCServerCertGenReqAct(ngAction):

    def __init__(self, values: tp.Sequence[str]):
        self.values = values

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            d.msgbox('There is not enough external gamma for MC Server Request generation.', width=0, height=0)
            return

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_CONTAINER):
                code = d.yesno('Existing MC Server certificate will be deleted. Connectivity with MC will be lost. '
                               'Do you want to continue?', width=0, height=0)
            else:
                code = Dialog.OK

            if code == Dialog.OK:
                ng_log.logInfo(Constants.PKI_OWNER, "Generating MC Server certificate request", "")
                req = CertRequest(self.values)
                CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_CONTAINER)
                serverCertSN = CertConfigManager.get_config().mcServerCertSN  # type: ignore
                if serverCertSN is not None and serverCertSN != '':
                    CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_STORAGE, serverCertSN)
                CertConfigManager.get_config().mcServerCertSN = None  # type: ignore
                CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
                CertConfigManager.save()  # type: ignore

                CertoolInteract.reqMake(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_CONTAINER, False,
                                        req, LAST_PATH, True)

                msg = f"MC Server Certificate Request generated in file '{LAST_PATH}'."
                ng_log.logInfo(Constants.PKI_OWNER, msg, "")
                d.msgbox(msg, width=0, height=0)


class MCServerCertImportAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        serverCertSN = CertConfigManager.get_config().mcServerCertSN  # type: ignore
        if serverCertSN is not None and serverCertSN != '':
            d.msgbox("Certificate already imported.")
            return
        global LAST_PATH
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Importing MC Server certificate", LAST_PATH)
            if not os.path.isfile(LAST_PATH):
                raise RuntimeError("Path to certificate should be a file.")

            # Copy certificate to /tmp/
            with InputCopyFile(Constants.PKI_OWNER, LAST_PATH, True) as fcertcopy:
                # Check certificate format.
                parsedCert = CertoolInteract.certParseCert(Constants.PKI_OWNER, fcertcopy.name)

                serverCertSN = CertoolInteract.reqImport(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_STORAGE,
                                                         Constants.PKI_MC_SERVER_CONTAINER, fcertcopy.name)

            CertConfigManager.get_config().mcServerCertSN = serverCertSN  # type: ignore
            CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
            CertConfigManager.save()  # type: ignore

            if Constants.EKU_SERVER_AUTH_OID not in parsedCert['Certificate']['EKU']:
                msg = f"Certificate with serial '{serverCertSN}', imported from file '{LAST_PATH}', is not a server authentication certificate."
            else:
                msg = f"MC Server Certificate with serial '{serverCertSN}' imported from file '{LAST_PATH}'."
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class MCServerCertGenerateAct(ngAction):

    def __init__(self, values: tp.Sequence[str]):
        self.values = values

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Generate ROOT MC certificate first.', width = 0, height = 0)
            return

        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            d.msgbox('There is not enough external gamma for MC Server Key and Certificate generation.', width=0, height=0)
            return
        if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_CONTAINER):
            code = d.yesno('Previous MC Server certificate and key container (if present) will be deleted. '
                           'Connection to MC will be lost. Do you want to continue?', width=0, height=0)
        else:
            code = Dialog.OK

        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Generating MC Server certificate", "")
            CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_CONTAINER)
            serverCertSN = CertConfigManager.get_config().mcServerCertSN  # type: ignore
            if serverCertSN is not None and serverCertSN != '':
                CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_STORAGE, serverCertSN)
            req = CertRequest(self.values)
            certSN = CertoolInteract.reqMakeCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_CONTAINER,
                                                 Constants.PKI_MC_SERVER_STORAGE, False, req, rootSN,
                                                 Constants.PKI_MC_CA_STORAGE, True)
            CertConfigManager.get_config().mcServerCertSN = certSN  # type: ignore
            CertConfigManager.get_config().caMode = Constants.INTERNAL_CA_MODE  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = f"MC Server Certificate with serial '{certSN}' generated."
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class MCServerCertDeleteAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        code = d.yesno('MC Server certificate and key container will be deleted. Connection to MC will be lost. Do you want to continue?', width=0, height=0)
        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Deleting MC Server certificate and key", "")
            CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_CONTAINER)
            serverCertSN = CertConfigManager.get_config().mcServerCertSN  # type: ignore
            if serverCertSN is not None and serverCertSN != '':
                CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_STORAGE, serverCertSN)

            CertConfigManager.get_config().mcServerCertSN = None  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = 'MC Server certificate and key deleted.'
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class MCServerCredCheckAct(ngAction):

    def do(self) -> None:
        ng_log.logInfo(Constants.PKI_OWNER, "Checking MC Server credentials", "")
        d = Dialog(dialog="dialog")
        certSN = CertConfigManager.get_config().mcServerCertSN  # type: ignore
        if certSN is None or certSN == '':
            d.msgbox('Generate MC Server certificate first.', width=0, height=0)
            return
        CertoolInteract.credCheck(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_STORAGE, certSN, Constants.PKI_MC_CA_STORAGE)

        msg = 'MC Server credentials check Ok.'
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        d.msgbox(msg, width=0, height=0)

class MCServerCertShowAct(CertShowActBase):
    def __init__(self):
        CertShowActBase.__init__(self, "server")
        serverCertSN = CertConfigManager.get_config().mcServerCertSN  # type: ignore
        if serverCertSN is not None and serverCertSN != '':
            with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVER_STORAGE, serverCertSN, fout.name)
                self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)["Certificate"])

# ================================================================

class MCServiceCertGenReqAct(ngAction):

    def __init__(self, values: tp.Sequence[str]):
        self.values = values

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            d.msgbox('There is not enough external gamma for MC Service Request generation.', width=0, height=0)
            return

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_CONTAINER):
                code = d.yesno('Existing MC Service certificate will be deleted. Connectivity with Nodes will be lost. '
                               'Do you want to continue?', width=0, height=0)
            else:
                code = Dialog.OK

            if code == Dialog.OK:
                _, msg = self.process(LAST_PATH, self.values[0], self.values[1], self.values[2], self.values[3])
                d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str, cn: str, o: str, ou: str, c: str) -> tp.Tuple[bool, str]:
        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            return False, 'There is not enough external gamma for MC Service Request generation.'

        ng_log.logInfo(Constants.PKI_OWNER, "Generating MC Service certificate request", "")
        req = CertRequest((cn, o, ou, c))
        CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_CONTAINER)
        serviceCertSN = CertConfigManager.get_config().mcServiceCertSN  # type: ignore
        if serviceCertSN is not None and serviceCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_STORAGE, serviceCertSN)
        CertConfigManager.get_config().mcServiceCertSN = None  # type: ignore
        CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
        CertConfigManager.save()  # type: ignore

        CertoolInteract.reqMake(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_CONTAINER,
                                True, req, path, True)

        msg = f"MC Service Certificate Request generated in file '{path}'."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCServiceCertImportAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        serviceCertSN = CertConfigManager.get_config().mcServiceCertSN  # type: ignore
        if serviceCertSN is not None and serviceCertSN != '':
            d.msgbox("Certificate already imported.")
            return
        global LAST_PATH
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        serviceCertSN = CertConfigManager.get_config().mcServiceCertSN
        if serviceCertSN is not None and serviceCertSN != '':
            return False, "Certificate already imported."

        ng_log.logInfo(Constants.PKI_OWNER, "Importing MC Service certificate", path)
        if not os.path.isfile(path):
            return False, "Path to certificate should be a file."

        # Copy certificate to /tmp/
        with InputCopyFile(Constants.PKI_OWNER, path, True) as fcertcopy:
            # Check certificate format.
            parsedCert = CertoolInteract.certParseCert(Constants.PKI_OWNER, fcertcopy.name)

            serviceCertSN = CertoolInteract.reqImport(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_STORAGE,
                                                      Constants.PKI_MC_SERVICE_CONTAINER, fcertcopy.name)

        CertConfigManager.get_config().mcServiceCertSN = serviceCertSN  # type: ignore
        CertConfigManager.get_config().caMode = Constants.EXTERNAL_CA_MODE  # type: ignore
        CertConfigManager.save()  # type: ignore

        if Constants.EKU_CLIENT_AUTH_OID not in parsedCert['Certificate']['EKU']:
            msg = f"Certificate with serial '{serviceCertSN}', imported from file '{path}', is not a client authentication certificate."
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            return False, msg

        msg = f"MC Service Certificate with serial '{serviceCertSN}' imported from file '{path}'."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCServiceCertExportAct(ngAction):

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        certSN = CertConfigManager.get_config().mcServiceCertSN  # type: ignore
        if certSN is None or certSN == '':
            d.msgbox('Generate MC Service certificate first.', width=0, height=0)
            return

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        certSN = CertConfigManager.get_config().mcServiceCertSN
        if certSN is None or certSN == '':
            return False, 'Generate MC Service certificate first.'

        ng_log.logInfo(Constants.PKI_OWNER, "Exporting MC Service certificate", path)
        CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_STORAGE,
                                       certSN, path)

        msg = f"Certificate exported to '{path}'"
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCServiceCertGenerateAct(ngAction):

    def __init__(self, values: tp.Sequence[str]) -> None:
        self.values = values

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_CONTAINER):
            code = d.yesno('Previous MC Service certificate and key container (if present) will be deleted. '
                           'Connection to all nodes will be lost. Do you want to continue?', width=0, height=0)
        else:
            code = Dialog.OK

        if code == Dialog.OK:
            _, msg = self.process(self.values[0], self.values[1], self.values[2], self.values[3])
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(cn: str, o: str, ou: str, c: str) -> tp.Tuple[bool, str]:
        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            return False, 'Generate ROOT MC certificate first.'

        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            return False, 'There is not enough external gamma for MC Service Key and Certificate generation.'

        ng_log.logInfo(Constants.PKI_OWNER, "Generating MC Service certificate", "")
        req = CertRequest((cn, o, ou, c))
        CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_CONTAINER)
        serviceCertSN = CertConfigManager.get_config().mcServiceCertSN  # type: ignore
        if serviceCertSN is not None and serviceCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_STORAGE, serviceCertSN)
        certSN = CertoolInteract.reqMakeCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_CONTAINER,
                                             Constants.PKI_MC_SERVICE_STORAGE, True, req, rootSN,
                                             Constants.PKI_MC_CA_STORAGE, True)
        CertConfigManager.get_config().mcServiceCertSN = certSN  # type: ignore
        CertConfigManager.get_config().caMode = Constants.INTERNAL_CA_MODE  # type: ignore
        CertConfigManager.save()  # type: ignore

        msg = f"MC Service Certificate with serial '{certSN}' generated."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCServiceCertBindAct(UnBindAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Import Root MC or External CA certificate first.', width=0, height=0)
            return

        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is None or nodeCertSN == '':
            d.msgbox('Generate Node Management Server certificate first.', width=0, height=0)
            return

        mgmIP = CertConfigManager.getMgmIfaceIP()  # type: ignore
        if mgmIP is None or mgmIP == '':
            msg = 'Specify management interface with ng-netcfg tool first.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            d.msgbox(msg, width=0, height=0)
            return

        d.msgbox('Select file with MC Service certificate.', width=0, height=0)
        global LAST_PATH
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

            # Restart nginx and uwsgi now or later
            code = d.yesno('You can restart Web and uWSGI services now or do it later.'
                           'Do you want to restart them now?', width=0, height=0)

            if code != Dialog.OK:
                msg = self.notRestartWebUwsgiServices()
            else:
                msg = self.restartWebUwsgiServices()

            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        rootSN = CertConfigManager.get_config().mcRootCertSN
        if rootSN is None or rootSN == '':
            return False, 'Import Root MC or External CA certificate first.'

        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is None or nodeCertSN == '':
            return False, 'Generate Node Management Server certificate first.'

        mgmIP = CertConfigManager.getMgmIfaceIP()  # type: ignore
        if mgmIP is None or mgmIP == '':
            msg = 'Specify management interface with ng-netcfg tool first.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            return False, msg

        ng_log.logInfo(Constants.PKI_SUPERUSER, "Generate bindings for MC Service certificate", path)
        if not os.path.isfile(path):
            return False, "Path to certificate should be a file."

        ng_log.logInfo(Constants.PKI_SUPERUSER, "MC Service certificate from file", path)
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Node Management Server IP", mgmIP)

        parsedCert = CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, path)
        UnBindAction.processMCServiceCert(Constants.NODE_CONFIG_NGINX_TEMPLATE, Constants.NODE_CONFIG_NGINX_CONFIG,
                                          mgmIP, nodeCertSN, Constants.PKI_MC_CA_STORAGE, parsedCert["Certificate"]["RawCert"])

        parsedCertSN = parsedCert["Certificate"]["Serial"]
        msg = f"Certificate with serial '{parsedCertSN}' bound as MC Service certificate. " \
              "Restart Web-Service to apply changes."
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        return True, msg


class MCServiceCertUnbindAct(UnBindAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        code = d.yesno('MC Service certificate will be unbound. Access to this node will be lost. '
                       'Do you want to continue?', width=0, height=0)
        if code == Dialog.OK:
            _, msg = self.process()
            d.msgbox(msg, width=0, height=0)

            # Restart nginx and uwsgi now or later
            code = d.yesno('You can restart Web and uWSGI services now or do it later.'
                           'Do you want to restart them now?', width=0, height=0)

            if code != Dialog.OK:
                msg = self.notRestartWebUwsgiServices()
            else:
                msg = self.restartWebUwsgiServices()

            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Unbinding MC Service certificate", "")
        os.remove(Constants.NODE_CONFIG_NGINX_CONFIG)

        msg = 'MC Service certificate unbound. Restart Web-Service to apply changes.'
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
        return True, msg


class MCServiceCertDeleteContainerAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        code = d.yesno(
            'MC Service certificate and key container will be deleted. Connection to all nodes will be lost.'
            ' Do you want to continue?',
            width=0, height=0)
        if code == Dialog.OK:
            _, msg = self.process()
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Deleting MC Service certificate and key", "")
        CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_CONTAINER)
        serviceCertSN = CertConfigManager.get_config().mcServiceCertSN  # type: ignore
        if serviceCertSN is not None and serviceCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_STORAGE, serviceCertSN)
        CertConfigManager.get_config().mcServiceCertSN = None  # type: ignore
        CertConfigManager.save()  # type: ignore

        msg = 'MC Service certificate and key deleted.'
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCServiceCredCheckAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        _, msg = self.process()
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Checking MC Service client credentials", "")
        certSN = CertConfigManager.get_config().mcServiceCertSN  # type: ignore
        if certSN is None or certSN == '':
            return False, 'Generate MC Service certificate first.'
        CertoolInteract.credCheck(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_STORAGE, certSN, Constants.PKI_MC_CA_STORAGE)

        msg = 'MC Service credentials check Ok.'
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class MCServiceCertShowAct(CertShowActBase):
    def __init__(self):
        CertShowActBase.__init__(self, "service")
        certSN = CertConfigManager.get_config().mcServiceCertSN  # type: ignore
        if certSN is not None and certSN != '':
            with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_SERVICE_STORAGE, certSN, fout.name)
                self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)["Certificate"])

# ================================================================

class NodeServerCertGenReqAct(ngAction):

    def __init__(self, values: tp.Sequence[str]):
        self.values = values

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            d.msgbox('There is not enough external gamma for Node Server Certificate Request generation.', width=0, height=0)
            return

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_NODE_CONTAINER):
                code = d.yesno('Existing Node certificate will be deleted. Connectivity with MC will be lost. '
                               'Do you want to continue?', width=0, height=0)
            else:
                code = Dialog.OK

            if code == Dialog.OK:
                _, msg = self.process(LAST_PATH, self.values[0], self.values[1], self.values[2], self.values[3])
                d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str, cn: str, o: str, ou: str, c: str) -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Generating Node server certificate request", "")
        req = CertRequest((cn, o, ou, c))
        CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_NODE_CONTAINER)
        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is not None and nodeCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_NODE_STORAGE, nodeCertSN)
        CertConfigManager.get_config().NodeMgmCertSN = None  # type: ignore
        CertConfigManager.save()  # type: ignore

        CertoolInteract.reqMake(Constants.PKI_OWNER, Constants.PKI_NODE_CONTAINER,
                                False, req, path, True)

        msg = f"Node Certificate Request generated in file '{path}'."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class NodeServerSignReqAndExportCertAct(ngAction):

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")
        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Generate ROOT MC certificate first.', width=0, height=0)
            return

        ng_log.logInfo(Constants.PKI_OWNER, "Issuing Node server certificate on internal MC", "")

        d.msgbox('First, select file with certificate request from Node.', width=0, height=0)
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        if code == Dialog.OK:
            LAST_PATH = self.getAbsPath(path)
            reqPath = LAST_PATH

            d.msgbox('Now, select file where Node certificate should be stored.', width=0, height=0)
            (code, path) = d.fselect(LAST_PATH, width=60, height=14)
            if code == Dialog.OK:
                LAST_PATH = self.getAbsPath(path)
                certPath = LAST_PATH
                _, msg = self.process(reqPath, certPath)
                d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(reqPath: str, certPath: str) -> tp.Tuple[bool, str]:
        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            return False, 'Generate ROOT MC certificate first.'

        certSN = CertoolInteract.reqSign(Constants.PKI_OWNER, reqPath, certPath, rootSN,
                                         Constants.PKI_MC_CA_STORAGE)

        msg = f"Node Certificate with serial '{certSN}'exported to '{certPath}' file. Import it on Node."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class NodeServerCertImportAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is not None and nodeCertSN != '':
            d.msgbox("Certificate already imported.")
            return
        global LAST_PATH
        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            _, msg = self.process(LAST_PATH)
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process(path: str) -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Importing Node server certificate", path)
        if not os.path.isfile(path):
            return False, "Path to certificate should be a file."

        # Copy certificate to /tmp/
        with InputCopyFile(Constants.PKI_OWNER, path, True) as fcertcopy:
            # Check certificate format.
            parsedCert = CertoolInteract.certParseCert(Constants.PKI_OWNER, fcertcopy.name)

            nodeCertSN = CertoolInteract.reqImport(Constants.PKI_OWNER, Constants.PKI_NODE_STORAGE,
                                                   Constants.PKI_NODE_CONTAINER, fcertcopy.name)

        CertConfigManager.get_config().NodeMgmCertSN = nodeCertSN  # type: ignore
        CertConfigManager.save()  # type: ignore

        if Constants.EKU_SERVER_AUTH_OID not in parsedCert['Certificate']['EKU']:
            msg = f"Certificate with serial '{nodeCertSN}', imported from file '{path}', is not a server authentication certificate."
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            return False, msg

        msg = f"Node Certificate with serial '{nodeCertSN}' imported from file '{path}'."
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class NodeServerCertDeleteAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_NODE_CONTAINER):
            code = d.yesno('Node certificate and key container (if present) will be deleted. '
                           'Connectivity with MC will be lost. Do you want to continue?', width=0, height=0)
        else:
            code = Dialog.OK

        if code == Dialog.OK:
            _, msg = self.process()
            d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_OWNER, "Deleting Node certificate and key", "")
        CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_NODE_CONTAINER)
        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is not None and nodeCertSN != '':
            CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_NODE_STORAGE, nodeCertSN)
        CertConfigManager.get_config().NodeMgmCertSN = None  # type: ignore
        CertConfigManager.save()  # type: ignore

        msg = 'Node certificate and key deleted.'
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class NodeServerCredCheckAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        _, msg = self.process()
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is None or nodeCertSN == '':
            return False, 'Generate Node certificate first.'

        ng_log.logInfo(Constants.PKI_OWNER, "Checking Node server credentials", "")
        CertoolInteract.credCheck(Constants.PKI_OWNER, Constants.PKI_NODE_STORAGE, nodeCertSN,
                                  Constants.PKI_MC_CA_STORAGE)

        msg = 'Node server credentials check Ok.'
        ng_log.logInfo(Constants.PKI_OWNER, msg, "")
        return True, msg


class NodeServerCertShowAct(CertShowActBase):
    def __init__(self):
        CertShowActBase.__init__(self, "node server")
        nodeCertSN = CertConfigManager.get_config().NodeMgmCertSN  # type: ignore
        if nodeCertSN is not None and nodeCertSN != '':
            with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_NODE_STORAGE, nodeCertSN, fout.name)
                self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)["Certificate"])

# ================================================================

class AdminCertGenReqAct(ngAction):

    def __init__(self, values: tp.Sequence[str]):
        self.values = values

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        gammaStatus = CertoolInteract.gammaStatus(Constants.PKI_SUPERUSER)
        validKeys = gammaStatus['Gamma']['ValidForKeys']
        status = gammaStatus['Gamma']['Status']
        if status != 0 or validKeys == 0:
            d.msgbox('There is not enough external gamma for Admin Certificate Request generation.', width=0, height=0)
            return

        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Generate Root MC certificate first.', width=0, height=0)
            return
        if CertoolInteract.contCheckPresent(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_CONTAINER):
            code = d.yesno('Previous Administrator certificate and key container (if present) will be deleted. '
                           'Do you want to continue?', width=0, height=0)
        else:
            code = Dialog.OK

        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Generating Admin certificate request", "")
            CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_CONTAINER)
            adminCertSN = CertConfigManager.get_config().AdminCertSN  # type: ignore
            if adminCertSN is not None and adminCertSN != '':
                CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_STORAGE, adminCertSN)
            req = CertRequest(self.values)
            certSN = CertoolInteract.reqMakeCert(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_CONTAINER,
                                                 Constants.PKI_MC_ADMIN_STORAGE, True, req, rootSN,
                                                 Constants.PKI_MC_CA_STORAGE, True)
            CertConfigManager.get_config().AdminCertSN = certSN  # type: ignore
            CertConfigManager.get_config().caMode = Constants.INTERNAL_CA_MODE  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = f"Administartor's Certificate with serial '{certSN}' generated."
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class AdminCertBindAct(UnBindAction):

    def __init__(self, *args, **kwargs):
        self.superadmin = kwargs.pop('superadmin')
        super(UnBindAction, self).__init__(*args, **kwargs)

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
        if rootSN is None or rootSN == '':
            d.msgbox('Generate Root MC or import External CA certificate first.', width=0, height=0)
            return

        mcServerSN = CertConfigManager.get_config().mcServerCertSN  # type: ignore
        if mcServerSN is None or mcServerSN == '':
            d.msgbox('Generate MC Server certificate first.', width=0, height=0)
            return

        mgmIP = CertConfigManager.getMgmIfaceIP()  # type: ignore
        if mgmIP is None or mgmIP == '':
            msg = 'Specify management interface with ng-netcfg tool first.'
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
            d.msgbox(msg, width=0, height=0)
            return

        if self.superadmin:
            d.msgbox('Select file with Administrator certificate.', width=0, height=0)
            global LAST_PATH
            (code, path) = d.fselect(LAST_PATH, width=60, height=14)
            LAST_PATH = self.getAbsPath(path)
            if code == Dialog.OK:
                ng_log.logInfo(Constants.PKI_SUPERUSER, "Generating settings for superadmin portal", "...")
                parsedCert = CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, LAST_PATH)
                self.processAdminCert(self.superadmin, mgmIP, mcServerSN, Constants.PKI_MC_CA_STORAGE,
                                      parsedCert["Certificate"]["RawCert"])

                # Generate params in ng-admin settings.py
                genSecureParams = gen_secure_params.GenNGAdminSecureParams()
                genSecureParams.genSecureParams()

                msg = "ng-admin secure params were set. Web and uWSGI services must be restarted in order to apply changes."
                ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")

                parsedCertSN = parsedCert["Certificate"]["Serial"]
                msg = f"Certificate with serial '{parsedCertSN}' bound as Administrator certificate. ng-admin secure params created. " \
                      "Restart Web and uWSGI Services to apply changes."
                ng_log.logInfo(Constants.PKI_SUPERUSER, "Generating settings for superadmin portal", msg)

                d.msgbox(msg, width=0, height=0)
        else:
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Generating settings for admin portal", "...")
            self.processAdminCert(self.superadmin, mgmIP, mcServerSN, Constants.PKI_MC_CA_STORAGE, None)
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Generating settings for admin portal", 'OK')

        # Restart nginx and uwsgi now or later
        code = d.yesno('You can restart Web and uWSGI services now or do it later.'
                       'Do you want to restart them now?', width=0, height=0)

        if code != Dialog.OK:
            msg = self.notRestartWebUwsgiServices()
        else:
            msg = self.restartWebUwsgiServices()

        d.msgbox(msg, width=0, height=0)


class AdminCertUnbindAct(UnBindAction):

    def __init__(self, *args, **kwargs):
        self.superadmin = kwargs.pop('superadmin')
        super(UnBindAction, self).__init__(*args, **kwargs)

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        code = d.yesno('Administrator certificate will be unbound. Access to MC Web-interface will be lost. '
                       'Do you want to continue?', width=0, height=0)
        if code == Dialog.OK:

            ng_log.logInfo(Constants.PKI_SUPERUSER, "Unbinding Admin certificate", "")
            if self.superadmin:
                os.remove(Constants.NG_SUPERADMIN_NGINX_CONFIG)
            else:
                os.remove(Constants.NG_ADMIN_NGINX_CONFIG)

            # Restart nginx and uwsgi now or later
            code = d.yesno('You can restart Web and uWSGI services to apply changes now or do it later. '
                           'Do you want to restart them now?', width=0, height=0)

            if code != Dialog.OK:
                msg = self.notRestartWebUwsgiServices()
            else:
                msg = self.restartWebUwsgiServices()

            d.msgbox(msg, width=0, height=0)


class AdminCertDeleteContainerAct(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")
        code = d.yesno('Administrator certificate and key container (if present) will be deleted. '
                       'Do you want to continue?', width=0, height=0)

        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Deleting Admin certificate and key", "")
            CertoolInteract.contDeleteContainer(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_CONTAINER)
            adminCertSN = CertConfigManager.get_config().AdminCertSN  # type: ignore
            if adminCertSN is not None and adminCertSN != '':
                CertoolInteract.certDeleteCert(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_STORAGE, adminCertSN)

            CertConfigManager.get_config().AdminCertSN = None  # type: ignore
            CertConfigManager.save()  # type: ignore

            msg = 'Administrator certificate and key deleted.'
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class AdminCertExportCertAct(ngAction):

    def do(self) -> None:
        global LAST_PATH
        d = Dialog(dialog="dialog")

        adminCertSN = CertConfigManager.get_config().AdminCertSN  # type: ignore
        if adminCertSN is None or adminCertSN == '':
            d.msgbox('Generate Administrator certificate first.', width=0, height=0)
            return

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Exporting Admin certificate", "")
            CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_STORAGE, adminCertSN,
                                           LAST_PATH)

            msg = f"Certificate exported to '{LAST_PATH}'"
            ng_log.logInfo(Constants.PKI_OWNER, msg, "")
            d.msgbox(msg, width=0, height=0)


class AdminCertExportContAct(ngAction):

    def do(self) -> None:
        global LAST_PATH

        d = Dialog(dialog="dialog")
        d.msgbox('AdminCertExportContAct', width=0, height=0)

        (code, path) = d.fselect(LAST_PATH, width=60, height=14)
        LAST_PATH = self.getAbsPath(path)
        if code == Dialog.OK:
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Exporting Admin container", "")

            msg = f"Admin container exported to {LAST_PATH}"
            ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")


class AdminCertShowAct(CertShowActBase):
    def __init__(self):
        CertShowActBase.__init__(self, "admin")
        adminCertSN = CertConfigManager.get_config().AdminCertSN  # type: ignore
        if adminCertSN is not None and adminCertSN != '':
            with OutputFile(Constants.PKI_SUPERUSER, True) as fout:
                CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.PKI_MC_ADMIN_STORAGE, adminCertSN, fout.name)
                self.certs.append(CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, fout.name)["Certificate"])


class GeneralCertImportExport:

    def importCreatedCert(self, d: Dialog, cont_name_owner_dict: dict, name: str) -> None:
        """
        import containers from a flash drive
        :param d: Dialog: dialog to display menus and messages in
        :param cont_name_owner_dict: dict: list of containers to be imported, without the HDIMAGE prefix, and their
        respective owners
        :param name: string: verbose name of containers being imported, shown to user
        :return: Nonetype
        """

        usb_device_commands = export_generated_cert.USBDevicesCommands()

        usb_device = export_generated_cert.USBDevice()

        usb_dev_name_list = usb_device.findUSBFlashDevice()

        if not usb_dev_name_list:
            raise ValueError("No USB devices were found")

        code, tag = d.menu(Constants.USB_DEVICES_LIST, choices=sorted(usb_dev_name_list),
                           title="Select USB Device to import key")

        if code == Dialog.OK:
            (ch_status, ch_reply) = usb_device_commands.isFlashMountDir()

            if ch_status:
                ng_log.logInfo(Constants.PKI_SUPERUSER, f"Mounting USB device {tag}", "")
                (m_status, m_reply) = usb_device_commands.mountUSBDevice(tag)
                # Remount flash if that has already been mounted
                if (not m_status) or (Constants.USB_MOUNTED_TRIGGER in m_reply):

                    ng_log.logInfo(Constants.PKI_SUPERUSER, f"Unmounting USB device {tag}", "")
                    self.callUnmountUSBDevice(d, usb_device_commands)

                    ng_log.logInfo(Constants.PKI_SUPERUSER, f"Mounting again USB device {tag}", "")
                    (m_status, m_reply) = usb_device_commands.mountUSBDevice(tag)

                if m_status:
                    # Either an empty string or pwd
                    action = SetPinPassword()
                    # Get pwd
                    pinsrc = action.setPasswdImport()

                    if any(CertoolInteract.contCheckPresent(user, Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.
                            format(cont_name)) for cont_name, user in cont_name_owner_dict.items()):
                        if d.yesno('If the keys have been imported already, they will be '
                                   'deleted. Are you sure?', width=0, height=0) != Dialog.OK:
                            return

                        for cont_name, user in cont_name_owner_dict.items():
                            machine_cont_name = Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(cont_name)
                            if CertoolInteract.contCheckPresent(user, machine_cont_name):
                                msg = f"Deleting {machine_cont_name}"

                                ng_log.logInfo(user, msg, "")
                                CertoolInteract.contDeleteContainer(user, machine_cont_name)

                    (ex_status, ex_reply) = usb_device_commands.importCont(pinsrc, cont_name_owner_dict)

                    if not ex_status:
                        msg = f"Importing {name} failed: {ex_reply}"

                        ng_log.logErr(Constants.PKI_SUPERUSER, msg, "")
                        d.msgbox(msg, width=0, height=0)

                    else:
                        msg = f"Imported {name} from USB device {tag}"
                        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, "")
                        d.msgbox(msg, width=0, height=0)

        self.callUnmountUSBDevice(d, usb_device_commands)

    def exportCreatedCert(self, d: Dialog, cont_name_owner_dict: dict, name: str, add_date_postfix: bool) -> bool:
        """
        export containers onto a flash drive
        :param d: Dialog: dialog to display menus and messages in
        :param cont_name_owner_dict: dict: list of containers to be exported, without the HDIMAGE prefix, and their
        respective owners
        :param name: string: verbose name of containers being exported, shown to user
        :param add_date_postfix: bool: whether a postfix with date should be appended to the container name on flash
        :return: bool
        """

        usb_device_commands = export_generated_cert.USBDevicesCommands()

        usb_device = export_generated_cert.USBDevice()

        usb_dev_name_list = usb_device.findUSBFlashDevice()

        if not usb_dev_name_list:
            raise ValueError("No USB devices were found")

        code, tag = d.menu(Constants.USB_DEVICES_LIST, choices=sorted(usb_dev_name_list),
                           title="Select USB Device to export key")

        if code == Dialog.OK:
            (ch_status, ch_reply) = usb_device_commands.isFlashMountDir()

            if ch_status:
                ng_log.logInfo(Constants.PKI_SUPERUSER, f"Mounting USB device {tag}", "")
                (m_status, m_reply) = usb_device_commands.mountUSBDevice(tag)
                # Remount flash if that has already been mounted
                if (not m_status) or (Constants.USB_MOUNTED_TRIGGER in m_reply):

                    ng_log.logInfo(Constants.PKI_SUPERUSER, f"Unmounting USB device {tag}", "")
                    self.callUnmountUSBDevice(d, usb_device_commands)

                    ng_log.logInfo(Constants.PKI_SUPERUSER, f"Mounting again USB device {tag}", "")
                    (m_status, m_reply) = usb_device_commands.mountUSBDevice(tag)

                if m_status:
                    free_space = usb_device_commands.getUSBDeviceFreeSpace()
                    if free_space < Constants.MINIMUM_AVAILABLE_SPACE:
                        d.msgbox('There might not be enough free space on the device')
                    # Either an empty string or pwd
                    action = SetPinPassword()
                    action.do()
                    # Get pwd
                    pindest = action.contPasswd()

                    has_on_flash = False
                    for cont_name, user in cont_name_owner_dict.items():
                        cont_name_copy = cont_name + '_copy'
                        if CertoolInteract.contGetFlashName(user, cont_name_copy) is not None:
                            has_on_flash = True
                            break

                    if has_on_flash:
                        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Old containers was found on FLASH',
                                       'Asking user to delete them')
                        if d.yesno('Keys have been exported to this flash device already, so they will be '
                                   'deleted. Are you sure?', width=0, height=0) != Dialog.OK:
                            return False

                        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Deleting old containers found on FLASH', '')
                        for cont_name, user in cont_name_owner_dict.items():
                            cont_name_copy = cont_name + '_copy'
                            flash_cont_name = CertoolInteract.contGetFlashName(user, cont_name_copy)
                            if flash_cont_name:
                                msg = f"Deleting {cont_name_copy}"
                                ng_log.logInfo(user, msg + ": " + str(flash_cont_name), "")
                                CertoolInteract.contDeleteContainer(user, flash_cont_name)

                    (ex_status, ex_reply) = usb_device_commands.exportCont(pindest, cont_name_owner_dict, add_date_postfix)

                    if not ex_status:
                        msg = f"Exporting {name} failed: {ex_reply}"
                        ng_log.logErr(Constants.PKI_SUPERUSER, msg, "")
                        d.msgbox(msg, width=0, height=0)
                        raise ValueError("Export failed.")

                    ng_log.logInfo(Constants.PKI_SUPERUSER, f"Exported {name} on USB device {tag}", "")
                    d.msgbox(f"Exported {name} on USB device {tag}", width=0, height=0)

            self.callUnmountUSBDevice(d, usb_device_commands)
            return True
        return False

    def callUnmountUSBDevice(self, d: Dialog, usb_device_commands: export_generated_cert.USBDevicesCommands) -> None:
        (u_status, u_reply) = usb_device_commands.unmountUSBDevice()
        if not u_status:
            msg = f'Unmounting USB flash device error: {str(u_reply)}'
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, "")
            d.msgbox(msg, width=0, height=0)


class AdminCertExportToUSBDrive(ngAction):

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        try:
            export_cert = GeneralCertImportExport()
            export_cert.exportCreatedCert(d, {Constants.PKI_MC_ADMIN_CONTAINER_NO_PREFIX: Constants.PKI_OWNER},
                                          'Admin certificate', True)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, f"Failed while mounting USB flash device and exporting Administrator certificate {repr(e)}", "")
            d.msgbox(f"Failed while mounting USB flash device and exporting Administrator certificate {repr(e)}", width=0, height=0)


class CheckServiceKeys(ngAction):
    def do(self) -> None:
        d = Dialog(dialog='dialog')
        _, msg = self.process()
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        presence_statuses = getServiceKeysPresenceStatuses(check_psk_storage_key=True)
        valid_statuses = getServiceKeysValidStatuses(presence_statuses, check_psk_storage_key=True)
        exp_statuses = getServiceKeysExpStatus(valid_statuses, check_psk_storage_key=True)

        sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()

        for container in sk_list:
            if exp_statuses[container] == Constants.PK_STATE.OK:
                status = Constants.PK_STATE.OK if checkKeyExpirationInMonth(container) else Constants.PK_STATE.EXPIRING_IN_ONE_MONTH
                exp_statuses[container] = status
            
        ret_msg = ''
        for container, status in exp_statuses.items():
            ret_msg += f'{Constants.CONTAINERS_NAME[container]}: {Constants.STATE_TO_STR[status]}\n'


        return True, ret_msg


class CreateServiceKeys(ngAction):
    def do(self) -> None:
        d = Dialog(dialog='dialog')
        _, msg = self.process()
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()
        sk_list.pop(Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX, None)
        sk_amount = len(sk_list)
        if getGammaAmount() < sk_amount:
            return False, f'Not enough external gamma! You need enough gamma for {sk_amount} keys.'
        try:
            for container in sk_list:
                user = sk_list[container]
                cont_name = Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(container)
                ng_log.logDebug(user, f'Processing container {cont_name}', '...')
                if CertoolInteract.contCheckPresent(user, container):
                    ng_log.logInfo(user, f'Deleting old {container}', '...')
                    CertoolInteract.contDeleteContainer(user, cont_name)
                ng_log.logInfo(user, f'Creating {container}', '...')
                CertoolInteract.createPersistentKey(user, cont_name)
            su_sync_cont_path = f'{Constants.KEYS_SUPERUSER_PATH}mcrsyncr.000'
            ng_log.logDebug(Constants.PKI_SUPERUSER, f'Processing container {su_sync_cont_path}', '...')
            if os.path.exists(su_sync_cont_path):
                ng_log.logInfo(Constants.PKI_SUPERUSER, f'Deleting old {su_sync_cont_path}', '...')
                shutil.rmtree(su_sync_cont_path)
            shutil.copytree(f'{Constants.KEYS_PKI_OWNER_PATH}mcrsyncr.000/', su_sync_cont_path, dirs_exist_ok=True)
            ng_log.logDebug(Constants.PKI_SUPERUSER, 'mc_sync_key copied to root', '...')
        except Exception as e:
            return False, f'Could not generate service keys: {repr(e)}.'
        return True, 'Service keys generated.'

class CreateRefreshPSKStorageKey(ngAction):
    def do(self) -> None:
        d = Dialog(dialog='dialog')
        try:
            self.process()
            msg = 'Done'
        except Exception as e:
            msg = str(e)
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> None:
        if getGammaAmount() < 1:
            raise Exception('Not enough external gamma! You need enough gamma for 1 key.')
        
        oldContainer = Constants.PKI_PSK_STORAGE_CONTAINER
        keyExists = CertoolInteract.contCheckPresent(Constants.PKI_SUPERUSER, oldContainer)

        if not keyExists:
            CertoolInteract.createPersistentKey(Constants.PKI_SUPERUSER, oldContainer)
        else:
            with OutputFile(Constants.PKI_SUPERUSER, True) as f:
                retcode, procdata = run_process(
                    ['python-ng-admin', '/opt/ngate/ng-admin/manage.py', 'list_psk', '--path', f.name]
                )
        
                if retcode != 0:
                    ng_log.logErr(Constants.PKI_SUPERUSER, 'ng-admin error while getting PSK list', str(procdata))
                    raise Exception('Could not generate PSK storage key: ng-admin error')
                
                try:
                    pskList = f.read_as_json()
                except json.JSONDecodeError as exc:
                    ng_log.logErr(Constants.PKI_SUPERUSER, 'ng-admin error while getting PSK list', 'Invalid output json format')
                    raise Exception('Could not generate PSK storage key: ng-admin JSON error') from exc

            if not pskList:
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Deleting old PSK storage key', '...')
                CertoolInteract.contDeleteContainer(Constants.PKI_SUPERUSER, oldContainer)
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Creating new PSK storage key', '...')
                CertoolInteract.createPersistentKey(Constants.PKI_SUPERUSER, oldContainer)
            else:
                pskList = [CertoolInteract.PSK.from_dict(pskDict) for pskDict in pskList]
                newContainer = oldContainer + '_new'
                CertoolInteract.createPersistentKey(Constants.PKI_SUPERUSER, newContainer)

                for psk in pskList:
                    psk.reencrypt(Constants.PKI_SUPERUSER, oldContainer, newContainer)

                pskList = [{
                    'key': psk.key,
                    'keyID': psk.id,
                    'seed': psk.seed,
                    'nonce': psk.nonce,
                    'authTag': psk.authTag
                } for psk in pskList]

                CertoolInteract.contDeleteContainer(Constants.PKI_SUPERUSER, oldContainer)
                args = ["sudo", "-u", Constants.PKI_SUPERUSER, f"/opt/cprocsp/bin/{Constants.ARCH_NAME}/csptest", "-keycopy",
                        "-contsrc", newContainer, "-contdest", oldContainer, "-typesrc", "80", "-typedest", "80",
                        "-silent"]
                retcode, procdata = run_process(args)
                if retcode:
                    ng_log.logErr(Constants.PKI_SUPERUSER, 'Error while replacing PSK storage key',
                                  str(procdata))
                    raise Exception('Could not generate new PSK transfer key: key copy error')
                CertoolInteract.contDeleteContainer(Constants.PKI_SUPERUSER, newContainer)

                with InputJsonFile(Constants.PKI_SUPERUSER, pskList, True) as f:
                    retcode, procdata = run_process(
                        ['python-ng-admin', '/opt/ngate/ng-admin/manage.py', 'update_psk', '--path', f.name]
                    )
                    if retcode != 0:
                        ng_log.logErr(Constants.PKI_SUPERUSER, 'ng-admin error while updating PSK',
                                      str(procdata))
                        raise Exception('Could not import re-encrypted PSK: ng-admin error')

class ExportServiceKeys(ngAction):
    def do(self) -> None:
        d = Dialog(dialog='dialog')
        if not checkServiceKeysExpiration(check_psk_storage_key=False):
            d.msgbox('Service keys have expired. Please, renew them', width=0, height=0)
            return
        export_cert = GeneralCertImportExport()
        try:
            sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()
            sk_list.pop(Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX, None)
            if export_cert.exportCreatedCert(d, sk_list, 'service keys', False):
                d.msgbox('Exported service keys to the flash')
            else:
                d.msgbox('Export cancelled')
        except ValueError as e:
            d.msgbox(f'Could not export service keys: {repr(e)}', width=0, height=0)
        except Exception as e:
            d.msgbox(f'Could not export service keys: {repr(e)}', width=0, height=0)


class ImportServiceKeys(ngAction):
    def do(self) -> None:
        d = Dialog(dialog='dialog')
        export_cert = GeneralCertImportExport()
        try:
            export_cert.importCreatedCert(d, Constants.PKI_SERVICE_KEYS_USERS, 'service keys')
            shutil.copytree(f'{Constants.KEYS_PKI_OWNER_PATH}mcrsyncr.000/',
                            f'{Constants.KEYS_SUPERUSER_PATH}mcrsyncr.000', dirs_exist_ok=True)
            d.msgbox('Imported service keys', width=0, height=0)
        except ValueError as e:
            d.msgbox(f'Could not import service keys: {repr(e)}', width=0, height=0)
        except Exception as e:
            d.msgbox(f'Could not import service keys: {repr(e)}', width=0, height=0)


class DeleteServiceKeys(ngAction):
    def do(self) -> None:
        d = Dialog(dialog='dialog')
        _, msg = self.process()
        d.msgbox(msg, width=0, height=0)

    @staticmethod
    def process() -> tp.Tuple[bool, str]:
        try:
            sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()
            sk_list.pop(Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX, None)

            for container in sk_list:
                cont_name = Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(container)
                if CertoolInteract.contCheckPresent(sk_list[container], cont_name):
                    ng_log.logInfo(Constants.PKI_SUPERUSER, f'Deleting old {container}', '...')
                    CertoolInteract.contDeleteContainer(sk_list[container], cont_name)
            # delete mc_sync_key from root
            if CertoolInteract.contCheckPresent(Constants.PKI_SUPERUSER, Constants.PKI_LONG_TIME_SYNC_CONTAINER):
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Deleting mc_sync_key from root', '...')
                CertoolInteract.contDeleteContainer(Constants.PKI_SUPERUSER, Constants.PKI_LONG_TIME_SYNC_CONTAINER)
        except Exception as e:
            return False, f'Could not delete service keys: {repr(e)}'
        return True, 'Service keys deleted.'


class SetPinPassword(ngAction):

    passwd1 = ""
    passwd2 = " "

    def __del__(self):
        SetPinPassword.passwd1 = ""
        SetPinPassword.passwd2 = " "

    def do(self) -> None:
        d = Dialog(dialog="dialog")

        while SetPinPassword.passwd1 != SetPinPassword.passwd2:
            (code1, passwd1) = d.passwordbox("Please input a new password for the container", width=60, height=14)
            if code1 == Dialog.OK:
                ng_log.logInfo(Constants.PKI_OWNER, "Setting a new password for the container, a first input", "")
                SetPinPassword.passwd1 = passwd1

                (code2, passwd2) = d.passwordbox("Please repeat the new password for the container", width=60, height=14)
                if code2 == Dialog.OK:
                    ng_log.logInfo(Constants.PKI_OWNER, "Setting a new password for the container, a second input", "")
                    SetPinPassword.passwd2 = passwd2

            else:
                raise ValueError("Password for the container was not set.")


    def contPasswd(self) -> str:
        if SetPinPassword.passwd1 == SetPinPassword.passwd2:
            return SetPinPassword.passwd1

        raise ValueError("Password for the container was not confirmed.")


    def setPasswdImport(self) -> str:

        d = Dialog(dialog="dialog")

        (code1, passwd1) = d.passwordbox("Please input the current password for the container", width=60, height=14)
        if code1 == Dialog.OK:
            ng_log.logInfo(Constants.PKI_OWNER, "Checking the current password for the container, a first input", "")
            SetPinPassword.passwd1 = passwd1

        return SetPinPassword.passwd1
