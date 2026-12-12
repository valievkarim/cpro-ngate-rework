import json
import string
import typing as tp

from certool_interact.certool import InputJsonFile, OutputFile

from ngate_common import ng_log, Constants
from ngate_common import run_process
from ngmgmbase.mgmbase_constants import MGMBaseConstants


class LicenseApplier:

    @staticmethod
    def getCSPLicense() -> tp.Tuple[bool, str]:
        args = [Constants.CPCONFIG_EXECUTABLE, '--license', '--view']
        procRes, procData = run_process(args)

        if procRes != 0:
            return False, procData

        return LicenseApplier.checkCSPLicenseType(procData)

    @staticmethod
    def setCSPLicense(SN: tp.Optional[str]) -> None:
        if SN is None:
            raise RuntimeError('CSP license SN is empty.')

        allowedSymbols = string.ascii_letters + string.digits + "-"
        if len(SN) != Constants.CSP_LICENSE_LEN or any(char not in allowedSymbols for char in SN):
            raise RuntimeError('Incorrect CSP license SN format')

        args = [Constants.CPCONFIG_EXECUTABLE, '--license', '--set', SN]
        procRes, procData = run_process(args)
        if procRes != 0 or procData != '':
            raise RuntimeError(procData)

    @staticmethod
    def getCSPSerialFromReply(reply: str) -> str:
        """
        should only be called when license is okay (can be checked via return code)
        :param reply: license status reply
        :return: CSP serial string
        Example 'cpconfig --license --view' output when there is an active license:
            License validity:
            <CSP serial>
            license - permanent
            License type: Server.
        hence, return the second line to get the serial
        """
        reply_lines = reply.strip().split('\n')
        return reply_lines[1]

    @staticmethod
    def applyCSPLicense(licenseJson: tp.Dict[str, tp.Any]) -> tp.Tuple[bool, tp.Union[str, tp.List[str]]]:
        SN = licenseJson.get("CSPSN", None)

        try:
            previousStatus, previousReply = LicenseApplier.getCSPLicense()

            licenseOk, reply = LicenseApplier.checkCSPLicense(SN)
            if licenseOk:
                LicenseApplier.setCSPLicense(SN)
                newStatus, newReply = LicenseApplier.getCSPLicense()

                if not newStatus:
                    LicenseApplier.setCSPLicense(LicenseApplier.getCSPSerialFromReply(previousReply))
                    return False, 'Received incorrect new CSP license; keeping the old one for now'
            else:
                return False, reply
        except RuntimeError as e:
            return False, 'An error occurred while applying the license: ' + str(e)

        return True, newReply.split('\n')

    @staticmethod
    def applyNGateLicense(licenseJson: tp.Dict[str, tp.Any]) -> tp.Tuple[bool, tp.Union[str, dict]]:
        if not licenseJson.get("LicenseSN"):
            return False, "No serial number provided"

        tempOutFname = ''

        try:
            with InputJsonFile(Constants.PKI_SUPERUSER, licenseJson, True) as fin:
                with OutputFile(Constants.PKI_SUPERUSER, False) as fout:
                    args = [MGMBaseConstants.NG_LICENSE_CHECKER_PATH, fin.name, fout.name]
                    procRes, procData = run_process(args)

                    tempOutFname = fout.name
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Could not check license:', str(e))
            return False, {'Error': 'Could not check license: ' + str(e)}

        try:
            with open(tempOutFname, 'r') as f:
                licenseInfo = json.loads(f.read())
            if 'Error' in licenseInfo:
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Invalid license: ' +
                              str(licenseInfo['Error'].get('ErrorMessage')), str(licenseInfo['Error'].get('ErrorCode')))
                return False, licenseInfo['Error']

            if licenseInfo['Version'] != 3:
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Invalid license: ' +
                                  f"Invalid ng_license_parse version: {str(licenseInfo['Version'])}",
                                  'Required version is 3')
                return False, {'Error': 'Could not check license'}

        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Could not process parsed license:', str(e))
            return False, {'Error': 'Could not process parsed license: ' + str(e)}

        return True, licenseInfo

    @staticmethod
    def applyLicenses(licensesJson: tp.Dict[str, tp.Any]) -> tp.Tuple[bool, bool, tp.Dict[str, tp.Union[str, tp.List[str], tp.Dict[str, str]]]]:
        CSPOK, CSPMsg = LicenseApplier.applyCSPLicense(licensesJson)
        NGateOK, NGateMsg = LicenseApplier.applyNGateLicense(licensesJson)
        return CSPOK, NGateOK, {'CSP': CSPMsg, 'NGate': NGateMsg}

    @staticmethod
    def checkCSPLicense(SN: str) -> tp.Tuple[bool, tp.Union[str, tp.List[str]]]:
        args = [Constants.CPCONFIG_EXECUTABLE, '--license', '--check', SN]
        procRes, procData = run_process(args)

        if procRes != 0:
            return False, procData

        status, reply = LicenseApplier.checkCSPLicenseType(procData)
        if status:
            reply = reply.split('\n')  # type: ignore

        return status, reply

    @staticmethod
    def checkCSPLicenseType(data: str) -> tp.Tuple[bool, str]:
        if 'License type: TLS Server.' not in data:
            return False, 'Incorrect CSP license type (should be TLS Server).'
        return True, data
