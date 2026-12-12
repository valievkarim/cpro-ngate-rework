import json
import typing as tp

from ngate_common import ng_log, Constants


class ConfdConfig:
    def __init__(self):
        self.managementAddr = None
        self.managementPort = None


class ConfdCnfManager:
    confdCnf = None  # type: ConfdConfig
    json_data = None  # type: tp.Any

    def __init__(self, config_file):
        self.confdCnf = ConfdConfig()
        self.config_file = config_file

    def parseConfigFile(self) -> None:
        try:
            json_file = open(self.config_file)
            json_str = json_file.read()
            self.json_data = json.loads(json_str)
            if not self.parseGeneralSettings():
                raise TypeError("Unable to parse general configuration.")
            if not self.parseNodeSettings():
                raise TypeError("Unable to parse node configuration.")
        except Exception as e:
            msg = "Unable to parse configuration"
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise TypeError(("Unable to parse configuration: %s." % str(e)))

    def parseGeneralSettings(self) -> bool:
        version = self.json_data['Version']
        if '1' != version:
            raise TypeError("Version '1' of configd config file expected, while '" + version + "' found.")

        return True

    def parseNodeSettings(self) -> bool:
        nodeCnf = self.json_data['NodeConfig']
        try:
            self.confdCnf.managementAddr = nodeCnf["ManagementAddr"]
            self.confdCnf.managementPort = nodeCnf["ManagementPort"]
        except KeyError as e:
            msg = "Invalid confd configuration file: " + str(e) + " is absent"
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))
            return False
        return True
