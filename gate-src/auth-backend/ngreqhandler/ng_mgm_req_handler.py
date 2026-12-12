import json
import os
import typing as tp
from socket import getfqdn

import netifaces  # type: ignore
from certool_interact import CertoolInteract
from debinterface.interfaces import Interfaces

from ngate_common import ng_log, Constants, CertConfigManager
from ngate_common import run_process
from ngmgmbase.mgmbase_constants import MGMBaseConstants
from ngmgmbase.ng_config_applier import NGMgmCnfApplier
from ngmgmbase.ng_license_applier import LicenseApplier
from ngmgmbase.ng_ntpserverconfgen import NTPServerConfigGenerator
from ngmgmbase.ng_resolvconfgen import ResolvConfGenerator
from ngmgmbase.ng_syslog_fwdconfgen import SyslogServerFWDConfigGenerator
from ngreqhandler.req_handler import NGReqHandler
from ngconfigbase.dpdk import get_devices_dict


class NGMgmReqHandler(NGReqHandler):

    def getNetIfacesList(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501

        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_ifaces_list_get', None)
            reply = {}
            reply["IfacesList"] = self.ifaces_list()
            replyData["Reply"] = reply
            replyData["Result"] = 0
            resp_status = 200
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_ifaces_list_get', None)
        except Exception as e:
            msg = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_ifaces_list_get', msg)
            resp_status = 500
            replyData["Result"] = 3
            replyData["Reply"] = msg

        return resp_status, replyData


    def applySSHConfig(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501

        cnfWriter = NGMgmCnfApplier()
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_ssh_config_apply', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to upload SSH config: " + info)

            SSHConfigData = json.loads(post_data)
            r, replyData['Reply'] = cnfWriter.applySSHSettings(SSHConfigData)
            if r:
                replyData["Result"] = 0
                resp_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_ssh_config_apply', 'Success')
            else:
                replyData["Result"] = 4
                resp_status = 500
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_ssh_config_apply', replyData['Reply'])
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            replyData["Reply"] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_ssh_config_apply', str(e))

        return resp_status, replyData


    def applyNetifacesConfig(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501

        cnfApplier = NGMgmCnfApplier()
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_netifaces_config_apply', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to upload netifaces config: " + info)

            netifacesConfigData = json.loads(post_data)
            r, replyData["Reply"] = cnfApplier.applyNetifacesConfig(netifacesConfigData)
            if r:
                replyData["Result"] = 0
                resp_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_netifaces_config_apply', 'Success')
            else:
                replyData["Result"] = 4
                resp_status = 500
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_netifaces_config_apply', str(replyData['Reply']))
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            replyData["Reply"] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_netifaces_config_apply', str(e))

        return resp_status, replyData


    def applyRouteConfig(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501

        cnfWriter = NGMgmCnfApplier()
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_route_config_apply', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to upload route config: " + info)

            routeConfData = json.loads(post_data)
            r, replyData["Reply"] = cnfWriter.applyRoutingConfig(routeConfData)
            if r:
                replyData["Result"] = 0
                resp_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_route_config_apply', 'Success')
            else:
                replyData["Result"] = 4
                resp_status = 500
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_route_config_apply', replyData['Reply'])
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            replyData["Reply"] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_route_config_apply', str(e))

        return resp_status, replyData


    def applyAPITokens(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501

        cnfWriter = NGMgmCnfApplier()
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_api_tokens_apply', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to upload api tokens: " + info)

            api_keys = json.loads(post_data)
            r, replyData["Reply"] = cnfWriter.applyAPITokensConfig(api_keys)
            if r:
                replyData["Result"] = 0
                resp_status = 200
                ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_api_tokens_apply', 'Success')
            else:
                replyData["Result"] = 4
                resp_status = 500
                ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_api_tokens_apply', replyData['Reply'])
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            replyData["Reply"] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_api_tokens_apply', str(e))

        return resp_status, replyData


    def getCertWithContainerList(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting building list of certificates', None)
            # Strip service containers and certificates
            cfg = CertConfigManager().get_config()

            serviceCerts = [cfg.mcRootCertSN,
                            cfg.mcServerCertSN,
                            cfg.mcServiceCertSN,
                            cfg.AdminCertSN,
                            cfg.NodeMgmCertSN,
                            cfg.hsmRootCertSN
                            ]

            serviceCerts.extend(cfg.mcIntermCertList)

            certListStrip = []

            reply = CertoolInteract.certListCerts(Constants.PKI_OWNER, Constants.PKI_OWNCERTS_STORAGE)
            for cert in reply["CertificatesList"]:
                if cert["Container"] \
                        and cert["Container"] not in Constants.SERVICE_CONTAINERS\
                        and cert["Serial"] not in serviceCerts:
                    cert['User'] = Constants.PKI_OWNER
                    certListStrip.append(cert)

            swanCertList = CertoolInteract.certListCerts(Constants.PKI_STRONGSWAN, Constants.PKI_OWNCERTS_STORAGE)
            for cert in swanCertList["CertificatesList"]:
                if cert["Container"] \
                        and cert["Container"] not in Constants.SERVICE_CONTAINERS\
                        and cert["Serial"] not in serviceCerts:
                    cert['User'] = Constants.PKI_STRONGSWAN
                    certListStrip.append(cert)

            reply["CertificatesList"] = certListStrip
            replyData["Reply"] = reply
            replyData["Result"] = 0
            resp_status = 200
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing building list of certificates', None)
        except Exception as e:
            msg = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error when building list of certificates', msg)
            resp_status = 500
            replyData["Result"] = 3
            replyData["Reply"] = msg

        return resp_status, replyData

    def importLicense(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501

        reason = None  # type: tp.Any

        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting license import', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to obtain license for applying: " + info)

            licenseDataJson = json.loads(post_data)
            restriction_ok, reply = True, ''
            if licenseDataJson.get('cspLicense', None):
                restriction_ok, reply = self.checkCSPRestrictions(licenseDataJson.get('cspLicense').get('restrictions'),
                                                                  licenseDataJson.get('connections_amount'))
                licenseDataJson = licenseDataJson.get('cspLicense', {})

            if restriction_ok:
                r, reason = LicenseApplier.applyCSPLicense(licenseDataJson)
            else:
                r = False
                reason = reply
            resp_status = 200

            if r and isinstance(reason, list):
                replyData["Result"] = 0
                reason = self.parseCSPLicense(reason)
            else:
                replyData["Result"] = 3
            replyData["Reply"] = {"LicenseInfo": reason}
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing license import: ' + str(replyData["Result"]), "OK")
        except KeyError as e:
            resp_status = 500
            replyData["Result"] = 4
            msg = "Incorrect SN file format:" + str(e)
            replyData["Reply"] = msg
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Failed license import: ' + str(replyData["Result"]), msg)
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            msg = str(e)
            replyData["Reply"] = msg
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Failed license import: ' + str(replyData["Result"]), msg)

        return resp_status, replyData

    def getCSPLicenseStatus(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {'Version': 1, 'Result': 1}  # type: tp.Dict[str, tp.Any]

        try:
            ok, text = LicenseApplier.getCSPLicense()
            replyData['Reply'] = text.split('\n')
            if not ok:
                replyData['Result'] = 2
            else:
                replyData['Result'] = 0
            resp_status = 200
        except Exception as e:
            resp_status = 500
            replyData['Result'] = 3
            replyData['Reply'] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Failed to get CSP license status: ' + str(replyData['Result']),
                          str(e))

        return resp_status, replyData

    def parseCSPLicense(self, data: tp.List[str]) -> tp.Dict[str, tp.Any]:
        reply = {}  # type: tp.Dict[str, tp.Any]
        if not len(data) or len(data) < Constants.CSP_LICENSE_FIELDS.LICENSE_RESTRICTIONS + 1:
            raise RuntimeError('Incorrect CSP license info')

        reply['Serial'] = data[Constants.CSP_LICENSE_FIELDS.LICENSE_SERIAL]
        reply['Expiration'] = data[Constants.CSP_LICENSE_FIELDS.LICENSE_EXPIRATION]
        restriction_string = data[Constants.CSP_LICENSE_FIELDS.LICENSE_RESTRICTIONS]
        if not ('Restrictions' in restriction_string):
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Incorrect license restriction string',
                          restriction_string)
            raise RuntimeError('Incorrect license restriction string')
        restriction_number = int(restriction_string[len('Restrictions') + 2:])
        reply['Restriction'] = restriction_number

        return reply

    def checkCSPRestrictions(self, csp_restrictions: int, ngate_restrictions: int) -> tp.Tuple[bool, str]:
        if not (csp_restrictions >= ngate_restrictions and
                ngate_restrictions or csp_restrictions == 0):
            return False, 'Invalid CSP restrictions'
        return True, ''

    def checkCSPLicense(self, SN: str) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {'Version': 1, 'Result': 1}  # type: tp.Dict[str, tp.Any]
        reply = None  # type: tp.Any

        try:
            ok, reply = LicenseApplier.checkCSPLicense(SN)

            if not ok or not isinstance(reply, list):
                replyData['Result'] = 2
            else:
                replyData['Result'] = 0
                reply = self.parseCSPLicense(reply)
            replyData['Reply'] = reply
            resp_status = 200
        except Exception as e:
            resp_status = 500
            replyData['Result'] = 3
            replyData['Reply'] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Failed to check CSP license: ' + str(replyData['Result']),
                          str(e))

        return resp_status, replyData

    @staticmethod
    def append_ip(ip_list: tp.List[tp.Dict[str, tp.Any]], address: tp.Any, netmask: tp.Any) -> bool:
        for ip in ip_list:
            if ip["IP"] == address and ip["netmask"] == netmask:
                # Duplication
                return False
        ip_list.append({"IP": address, "netmask": netmask})
        return True

    def ifaces_list(self) -> tp.Dict[str, tp.Any]:
        ng_log.logInfo(Constants.PKI_SUPERUSER, "Starting iface list generation", "...")
        interfaces_info = Interfaces()
        ifaces = {}  # type: tp.Dict[str, tp.Any]
        devices = get_devices_dict()
        all_interfaces = set(netifaces.interfaces())
        all_interfaces.update(set(iface.get_attr('name') for iface in interfaces_info.adapters))

        # Check ifaces statuses by sysfs read...
        active_ifaces = set()

        dpdk_ifaces = self.readDPDKInterfaceSettings()

        IFACE_PATH = '/sys/class/net'
        for ifacename in os.listdir(IFACE_PATH):
            if os.path.isdir(IFACE_PATH + '/' + ifacename):
                try:
                    with open(IFACE_PATH + '/' + ifacename + '/flags', 'r') as f:
                        flags = int(f.read(), 0)
                        if flags & 0x1:
                            with open(IFACE_PATH + '/' + ifacename + '/operstate', 'r') as state:
                                if state.read().strip() == 'up':
                                    active_ifaces.add(ifacename)
                except:
                    pass

        for device_slot, device_dict in devices.items():
            ifacename = device_dict.pop('Interface', None)
            adptr = interfaces_info.getAdapter(ifacename)
            if adptr:
                try:
                    if "lo" == ifacename:
                        continue
                    if "tunhub" in ifacename:
                        continue
                    iface_info = self.create_iface_dict(ifacename, adptr, active_ifaces)
                    iface_info.update(device_dict)
                except Exception as e:
                    ng_log.logErr(Constants.PKI_SUPERUSER, "Error while processing iface " + ifacename, str(e))
                    continue
            else:
                dpdk_iface_settings = dpdk_ifaces.get(device_slot, None)
                if dpdk_iface_settings:
                    ifacename = dpdk_iface_settings['name']
                    device_dict.update({
                        'Name': ifacename,
                        'Enabled': True,
                        'IPv4': [{'IP': dpdk_iface_settings['address'], 'netmask': dpdk_iface_settings['netmask']}],
                        'MAC': [],
                        'Type': 'IPsec',
                        'IsUp': True,
                        'mtu': dpdk_iface_settings.get('mtu', Constants.DEFAULT_MTU)
                    })
                elif ifacename:
                    device_dict.update({
                        'Name': ifacename,
                        'Enabled': False,
                        'IsUp': False,
                        'Type': 'OFF',
                        'IPv4': [],
                        'MAC': [],
                        'mtu': Constants.DEFAULT_MTU
                    })
                iface_info = device_dict

            if ifacename in ifaces:
                ng_log.logErr(Constants.PKI_SUPERUSER, f"Duplication for iface {ifacename!r}", f'{iface_info} and {ifaces[ifacename]}')

            if ifacename:
                ifaces[ifacename] = iface_info
            else:
                ng_log.logErr(Constants.PKI_SUPERUSER, f"Iface can not contain empty name {ifacename!r}", f'{iface_info}')

        # We also get data about old interfaces
        for ifacename in all_interfaces:
            if "lo" == ifacename:
                continue
            if "tunhub" in ifacename:
                continue

            if ifacename not in ifaces:
                adptr = interfaces_info.getAdapter(ifacename)
                iface_dict = self.create_iface_dict(ifacename, adptr, active_ifaces)
                iface_dict['Slot'] = ''
                ifaces[ifacename] = iface_dict

        result = {"Version": 1, "Ifaces": list(ifaces.values()), "Gateway": None}
        try:
            if "default" in netifaces.gateways():
                if netifaces.AF_INET in netifaces.gateways()["default"]:
                    result["Gateway"] = netifaces.gateways()["default"][netifaces.AF_INET][0]
                    # Default Gateway hardware interface
                    result["GatewayIface"] = netifaces.gateways()["default"][netifaces.AF_INET][1]
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "Failed to get default gateway info", str(e))

        try:
            result["Hostname"] = getfqdn()
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "Failed to get node hostname", str(e))

        mgmName = None
        try:
            if os.path.isfile(Constants.MANAGEMENT_IFACE_PATH):
                with open(Constants.MANAGEMENT_IFACE_PATH) as f:
                    mgmName = f.read().strip()
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "Failed to get management iface info", str(e))
        result["Management"] = mgmName

        ng_log.logInfo(Constants.PKI_SUPERUSER, "Finishing iface list generation", "Success")
        return result

    def create_iface_dict(self, ifacename, adptr, active_ifaces):
        addr_type = "OFF"
        bond_master_name = None
        enabled = False
        try:
            if adptr is not None and netifaces.AF_INET in netifaces.ifaddresses(ifacename):
                enabled = True
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "Error while processing addresses of iface " + ifacename,
                          str(e))
        # Do not check if iface is not off when it has not address on bond-slaves
        if adptr is not None:
            if adptr.get_attr("source") == "dhcp":
                addr_type = "DHCP"
            elif adptr.get_attr("source") == "static":
                addr_type = "Static"
            elif adptr.get_attr("source") == "manual":
                if 'bond-master' in adptr.attributes:
                    addr_type = "BondSlave"
                    bond_master_name = adptr.attributes['bond-master']
                    enabled = True
                elif enabled:
                    addr_type = "Manual"

        MAC = []
        IP = []  # type: tp.List[tp.Dict[str, tp.Any]]
        try:
            addr_list = netifaces.ifaddresses(ifacename)
            for MAC_addr in addr_list[netifaces.AF_LINK]:
                MAC.append({"addr": MAC_addr["addr"]})

            if addr_type != "OFF" and addr_type != "BondSlave":
                for IP_addr in addr_list[netifaces.AF_INET]:
                    self.append_ip(IP, IP_addr["addr"], IP_addr["netmask"])
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "Error while processing addresses of iface " + ifacename,
                          str(e))

        if adptr:
            self.append_ip(IP, adptr.attributes.get("address", None), adptr.attributes.get("netmask", None))

        iface_info = {"Name": ifacename, "MAC": MAC, "IPv4": IP, "Type": addr_type,
                      "IsUp": ifacename in active_ifaces, "Enabled": enabled}

        if bond_master_name:
            iface_info['BondMaster'] = bond_master_name
        if adptr:
            iface_info["mtu"] = adptr.attributes.get("mtu", 1500)
            if 'bond-mode' in adptr.attributes:
                mode = adptr.attributes['bond-mode']
                if not isinstance(mode, int):
                    mode = {'balance-rr': 0, 'active-backup': 1, 'balance-xor': 2, 'broadcast': 3,
                            '802.3ad': 4, 'balance-tlb': 5, 'balance-alb': 6}.get(mode, -1)
                iface_info['BondMode'] = mode
            if 'bond-primary' in adptr.attributes:
                iface_info['BondPrimary'] = adptr.attributes['bond-primary']
            if 'bond-miimon' in adptr.attributes:
                iface_info['BondMiimon'] = adptr.attributes['bond-miimon']
            if 'bond-updelay' in adptr.attributes:
                iface_info['BondUpDelay'] = adptr.attributes['bond-updelay']
            if 'bond-downdelay' in adptr.attributes:
                iface_info['BondDownDelay'] = adptr.attributes['bond-downdelay']
            if 'unknown' in adptr.attributes:
                if 'bond-lacp-rate' in adptr.attributes['unknown']:
                    iface_info['BondLacpRate'] = adptr.attributes['unknown']['bond-lacp-rate']
                if 'bond-xmit-hash-policy' in adptr.attributes['unknown']:
                    iface_info['BondXmitHashPolicy'] = adptr.attributes['unknown']['bond-xmit-hash-policy']
            if 'bond-slaves' in adptr.attributes:
                iface_info['BondSlaves'] = adptr.attributes['bond-slaves']

            # TODO: sync with netfacesview
            stop_list = ('addrFam', 'auto', 'name', 'source', 'address', 'netmask', 'bond-mode', 'bond-miimon',
                         'bond-primary', 'bond-updelay', 'bond-downdelay', 'bond-lacp-rate',
                         'bond-xmit-hash-policy', 'bond-master', 'bond-slaves')
            extra_params = dict()
            for param in adptr.attributes:
                if param in stop_list:
                    continue
                if param == 'unknown':
                    continue
                if adptr.attributes[param]:
                    extra_params[param] = adptr.attributes[param]
            for param in adptr.attributes.get('unknown', []):
                if param in stop_list:
                    continue
                if param == 'mtu':
                    try:
                        iface_info['mtu'] = int(adptr.attributes['unknown'][param])
                    except ValueError as e:
                        ng_log.logErr(Constants.PKI_SUPERUSER,
                                      "Error while processing extra parameters of iface " + ifacename, str(e))
                    continue
                if adptr.attributes['unknown'][param]:
                    extra_params[param] = adptr.attributes['unknown'][param]
            iface_info['Extra'] = extra_params

        return iface_info

    def readDPDKInterfaceSettings(self):
        all_devices = get_devices_dict()
        if not os.path.isfile(Constants.NG_IPSEC_INTERFACES_FNAME):
            return {}
        with open(Constants.NG_IPSEC_INTERFACES_FNAME, 'r') as f:
            return {slot: interface for slot, interface in json.loads(f.read()).items() if slot in all_devices}

    def applyNTPServersConfig(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501
        r = 0

        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_ntp_servers_config_apply', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to upload NTP config: " + info)

            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Generating timesyncd.conf', '...')

            fileGen = NTPServerConfigGenerator()
            post_dict = json.loads(post_data)
            r, confText = fileGen.genNTPServerConfig(post_dict)
            if not r or not isinstance(confText, str):
                raise RuntimeError('Failed to generate tymesyncd.conf')

            with open(MGMBaseConstants.NTP_CNF_FNAME, 'w') as f:
                f.write(confText)

            args = ["systemctl", "restart", "systemd-timesyncd"]
            r, reason = run_process(args)
            if r:
                raise RuntimeError("Unable to restart timesyncd: " + reason)

            args = ["ps", "aux"]
            r, reason = run_process(args)
            if r or 'systemd-timesyncd' not in reason:
                raise RuntimeError("timesyncd check failed: NTP down")

            replyData["Result"] = 0
            resp_status = 200
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_ntp_servers_config_apply', 'Success')
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            replyData["Reply"] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_ntp_servers_config_apply', str(e))

        return resp_status, replyData


    def applySyslogServersConfig(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501
        r = 0

        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_syslog_servers_config_apply', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to upload syslog config: " + info)

            fileGen = SyslogServerFWDConfigGenerator()
            post_dict = json.loads(post_data)
            forwardSyslogLogs = post_dict.get('forwardSyslogLogs')
            SyslogServers = post_dict.get('SyslogServer')
            r, confText = fileGen.genSyslogForwardingConfig(forwardSyslogLogs, SyslogServers)
            if not r:
                raise RuntimeError("Unable to generate syslog config")

            with open(MGMBaseConstants.NG_RSYSLOG_FWD_FNAME, 'w') as f:
                f.write(confText)

            args = ["systemctl", "restart", "rsyslog"]
            r, reason = run_process(args)

            if r:
                raise RuntimeError("Unable to restart syslog: " + reason)

            replyData["Result"] = 0
            resp_status = 200
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_syslog_servers_config_apply', 'Success')
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            replyData["Reply"] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_syslog_servers_config_apply', str(e))

        return resp_status, replyData


    def applyDNSConfig(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        replyData = {"Version": 1, "Result": 1}  # type: tp.Dict[str, tp.Any]
        # 501 Not Implemented
        resp_status = 501

        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Starting /ng_dns_settings_config_apply', None)
            r, info, post_data = self.deal_post_data()
            if not r:
                raise RuntimeError("Unable to upload DNS settings: " + info)

            fileGen = ResolvConfGenerator()

            r, confText = fileGen.genResolvConf(json.loads(post_data))
            if not r or not isinstance(confText, str):
                raise RuntimeError("Unable to apply DNS settings: could not generate config file")

            with open(MGMBaseConstants.NG_RESOLV_CONF_FNAME, 'w') as f:
                f.write(confText)

            replyData["Result"] = 0
            resp_status = 200
            ng_log.logInfo(Constants.PKI_SUPERUSER, 'Finishing /ng_dns_settings_config_apply', 'Success')
        except Exception as e:
            resp_status = 500
            replyData["Result"] = 5
            replyData["Reply"] = str(e)
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error in /ng_dns_settings_config_apply', str(e))

        return resp_status, replyData

    def getPubKeys(self) -> tp.Tuple[int, tp.Dict[str, tp.Any]]:
        reply = {}  # type: tp.Dict[str, tp.Any]
        replyData = {}  # type: tp.Dict[str, tp.Any]
        cookie = CertoolInteract.contExportPublicKey(Constants.PKI_SUPERUSER, Constants.PKI_MC_COOKIE_CONTAINER)
        reply["cookiePubKey"] = cookie["PubKey"]
        session = CertoolInteract.contExportPublicKey(Constants.PKI_SUPERUSER, Constants.PKI_MC_SESSION_CONTAINER)
        reply["sessionPubKey"] = session["PubKey"]
        try:
            # have to do this, as otherwise it would have to be two different methods and that's just weird
            sync = CertoolInteract.contExportPublicKey(Constants.PKI_OWNER,
                                                       Constants.PKI_LONG_TIME_SYNC_CONTAINER)
            reply["syncPubKey"] = sync["PubKey"]
        except:
            pass
        replyData["Reply"] = reply
        replyData["Result"] = 0
        response_status = 200
        return response_status, replyData
