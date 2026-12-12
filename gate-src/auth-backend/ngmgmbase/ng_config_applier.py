import json
import os
import traceback
import typing as tp

import netifaces  # type: ignore
from debinterface import Interfaces, InterfacesValidation

from ngate_common import ng_log, Constants, NetIfaceAddrType
from ngate_common import run_process, is_node
from ngconfigbase.dpdk import bindDriver, get_devices_dict
import ipaddress


class NGMgmCnfApplier:

    def applyRoutingConfig(self, routeConfData: tp.Dict[str, tp.Any]) -> tp.Tuple[bool, str]:
        try:
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Generating route config", "...")
            routesArray = routeConfData.get("Routing", ())
            rConfig = ""
            dpdkInterfacesRoutingConfig = ""
            defActConfig = ""

            for routing_domain_id in routesArray:
                # Get every route according to its routing domain id
                routesData = routesArray[routing_domain_id].get("Routes")
                # String or None
                default_action = routesArray[routing_domain_id].get("DefaultAction")

                if routing_domain_id == "default":
                    if default_action is not None:
                        msg = "Default action for default routing domain must be None, but got " + str(default_action)
                        ng_log.logErr(Constants.PKI_SUPERUSER, "Unexpected default action for default routing domain", msg)
                        return False, msg

                    routing_domain_table_name = '-'
                else:
                    routing_domain_table_name = Constants.ROUTING_DOMAIN_PREFIX + str(routing_domain_id)

                try:
                    default_action_label = Constants.ROUTING_DEFAULT_ACTION_TYPES[default_action]
                except Exception:
                    msg = "Default action must be continue, unreachable, prohibit or blackhole, but got " + str(
                        default_action) + " for routing domain " + str(routing_domain_id)
                    ng_log.logErr(Constants.PKI_SUPERUSER, "Unexpected default action for routing domain", msg)
                    return False, msg

                rConfig = '\n'.join('{} {} {} {} {}'.format(
                    route['Destination'],
                    route['Netmask'],
                    route.get('Gateway', '-'),
                    route.get('Interface', '-'),
                    routing_domain_table_name
                ) for route in filter(lambda route: route['Type'] == 0, routesData)) + '\n'

                dpdkInterfacesRoutingConfig = '\n'.join('{} {} {}'.format(
                    route['Destination'],
                    route['Netmask'],
                    route['Gateway'],
                ) for route in filter(lambda route: route['Type'] == 1, routesData)) + '\n'

                # Generate /etc/opt/ngate/network/defactions
                if default_action_label is not None:
                    defActConfig += Constants.ROUTING_DOMAIN_PREFIX + str(routing_domain_id) + " " + default_action_label + "\n"

            args = ["systemctl", "stop", "ng-route"]
            retcode, proc_data = run_process(args)

            if retcode:
                return False, proc_data

            if is_node():
                args = ["systemctl", "stop", "ng-route-ipsec"]
                retcode, proc_data = run_process(args)
                # Ignore error. Some platforms does not support this service
                # if retcode:
                #     return False, proc_data

            # /etc/opt/ngate/network/routes
            with open(Constants.NG_ROUTES_CONF_FNAME, 'w') as f:
                f.write(rConfig)

            if is_node():
                with open(Constants.NG_IPSEC_ROUTES_CONF_FNAME, 'w') as f:
                    f.write(dpdkInterfacesRoutingConfig)

            with open(Constants.NG_ROUTING_DEFAULT_ACTION_FNAME, 'w') as f:
                f.write(defActConfig)

            args = ["systemctl", "start", "ng-route"]
            retcode, proc_data = run_process(args)

            if retcode:
                return False, proc_data

            if is_node():
                args = ["systemctl", "start", "ng-route-ipsec"]
                retcode, proc_data = run_process(args)
                # Ignore error. Some platforms does not support this service
                # if retcode:
                #     return False, proc_data

            return True, "OK"

        except Exception as e:
            msg = "Failed to write route config"
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))
            return False, msg + ": " + str(e)

    def applyAPITokensConfig(self, tokens: tp.Dict[str, int]) -> tp.Tuple[bool, str]:
        try:
            if not os.path.exists(Constants.NG_KEYS_PATH):
                os.mkdir(Constants.NG_KEYS_PATH)
            with open(Constants.API_TOKENS_PATH, 'w') as f:
                json.dump(tokens, f, indent=2, sort_keys=True)

            # Restart Session-killer
            args = ["systemctl", "restart", "ng-session-killer"]
            retcode, proc_data = run_process(args)

            if retcode:
                return False, proc_data

            return True, "OK"
        except Exception as e:
            return False, str(e)

    def applySSHSettings(self, SSHSettings: tp.Dict[str, tp.Any]) -> tp.Tuple[bool, str]:
        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Applying SSH settings', '...')
        allowed_ssh_list = SSHSettings.get('AllowedInterfaces', ())
        found = False

        permitRootLogin = Constants.SSHD_PERMITROOTLOGIN + ' ' + ('no' if not SSHSettings.get('PermitRootLogin') else 'yes') + '\n'
        found_permit = False

        lines = []
        try:
            with open(Constants.SSHD_CONFIG_PATH, 'r') as f:
                for i, line in enumerate(f):
                    if Constants.SSHD_LISTEN_PREFIX in line and not found:
                        found = True
                        for address in allowed_ssh_list:
                            lines.append(Constants.SSHD_LISTEN_PREFIX + ' ' + address + '\n')
                    elif Constants.SSHD_PERMITROOTLOGIN in line and not found_permit:
                        found_permit = True
                        lines.append(permitRootLogin)
                    else:
                        lines.append(line)

                if not found_permit:
                    lines.append(permitRootLogin)

                if not found:
                    for address in allowed_ssh_list:
                        lines.append(Constants.SSHD_LISTEN_PREFIX + ' ' + address + '\n')

            with open(Constants.SSHD_CONFIG_PATH, 'w') as f:
                f.write(''.join(lines))
        except EnvironmentError as e:
            ng_log.logErr(Constants.PKI_SUPERUSER,
                          'Error while changing sshd_config file', str(e))
            return False, str(e)

        retcode, proc_data = run_process(Constants.SSHD_RESTART_ARGS)
        if retcode:
            ng_log.logErr(Constants.PKI_SUPERUSER,
                          'Error while restarting sshd', proc_data)
            return False, proc_data

        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Applying SSH settings', 'OK')
        return True, 'Success'


    def isVlan(self, netiface_name: str) -> bool:
        return netiface_name.count('.') != 0

    def validateNetifaceSettings(self, netifacesArray: tp.Dict[str, tp.Dict[str, tp.Any]]) -> None:

        netiface_addr_name_dict = {}  # type: tp.Dict[str, tp.List[str]]

        for netiface_name in netifacesArray:
            if not netifacesArray[netiface_name]['enabled']:
                continue

            if netifacesArray[netiface_name]['addrType'] not in (NetIfaceAddrType.STATIC, NetIfaceAddrType.DHCP,
                                                                 NetIfaceAddrType.BOND_SLAVE, NetIfaceAddrType.OFF,
                                                                 NetIfaceAddrType.MANUAL, NetIfaceAddrType.IPSEC):
                ng_log.logErr(Constants.PKI_SUPERUSER, "Unknown interface type for interface: " + netiface_name, None)
                raise ValueError("Unknown interface type")

            if netifacesArray[netiface_name]['addrType'] == NetIfaceAddrType.STATIC:
                try:
                    ipaddress.ip_address(netifacesArray[netiface_name]['address'])
                    ipaddress.ip_address(netifacesArray[netiface_name]['netmask'])
                except:
                    ng_log.logErr(Constants.PKI_SUPERUSER, "Invalid IP address and(or) netmask for static interface: " + netiface_name, None)
                    raise ValueError("Invalid IP address and(or) netmask for static interface: " + netiface_name)

                if netifacesArray[netiface_name]['gateway'] is not None:
                    try:
                        ipaddress.ip_address(netifacesArray[netiface_name]['gateway'])
                    except:
                        ng_log.logErr(Constants.PKI_SUPERUSER, "Invalid gateway for static interface: " + netiface_name, None)
                        raise ValueError("Invalid gateway for static interface: " + netiface_name)

        # Make a dict where key is ip addr and value is hardware netiface names
        for netiface_name in netifacesArray:
            if (not self.isVlan(netiface_name)) and (netifacesArray[netiface_name]['address'] is not None):
                netiface_addr_name_dict.setdefault(netifacesArray[netiface_name]['address'], []).append(netiface_name)

        for address in netiface_addr_name_dict:
            if not address:
                continue
            iface_name_list = netiface_addr_name_dict[address]
            if len(iface_name_list) > 1:
                equal_ip_netiface_names = ", ".join(elem for elem in iface_name_list)
                ng_log.logErr(Constants.PKI_SUPERUSER, "Interfaces " + equal_ip_netiface_names + " have equal ip addresses", None)
                raise ValueError("Interfaces " + equal_ip_netiface_names + " have equal ip addresses")

    def getNodeMgmtIface(self) -> tp.Tuple[bool, tp.Optional[str]]:
        try:
            if os.path.isfile(Constants.MANAGEMENT_IFACE_PATH):
                with open(Constants.MANAGEMENT_IFACE_PATH) as f:
                    mgmName = f.read().strip()
                return True, mgmName
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "Failed to get management iface info", str(e))

        return False, None


    def applyDefaultGateway(self, netiface_name: str, def_gateway: str) -> tp.Tuple[int, str]:
        args = ["ip", "route", "replace", "default", "via", str(def_gateway), "dev", str(netiface_name)]
        return run_process(args)


    def deleteNetifacesExceptMgmt(self, interfaces: tp.Any, mgmtIfaceRelatedNames: tp.List[str], dpdkInterfaceNames: tp.Set[str]) -> tp.Tuple[bool, tp.Union[str, tp.Dict[str, str]]]:
        netiface_errors_dict = {}  # type: tp.Dict[str, str]
        # Skip netifaces that were disabled and have no settings, but seen by the system
        all_netifaces = set(netifaces.interfaces())
        all_netifaces.update(iface.attributes["name"] for iface in interfaces.adapters)
        for netiface_name in all_netifaces:
            if "lo" == netiface_name:
                continue
            if "tunhub" in netiface_name:
                continue
            # Do not delete management interface
            if netiface_name in mgmtIfaceRelatedNames:
                continue

            # Do not delete interfaces that have already been deleted
            if netiface_name in dpdkInterfaceNames:
                continue
            try:
                args = ["ifdown", netiface_name]
                retcode, proc_data = run_process(args)
                if retcode:
                    ng_log.logErr(Constants.PKI_SUPERUSER, "Unable to ifdown interface: " + netiface_name, None)

                adptr = interfaces.getAdapter(netiface_name)
                if adptr:
                    # If interface is bond master run some extra commands
                    if 'bond-slaves' in adptr.attributes:
                        # ifdown then delete link to fully delete bond iface
                        # ignore ifdown msg
                        run_process(['ifdown', netiface_name])
                        args = ['ip', 'link', 'delete', netiface_name]
                        retcode, proc_data = run_process(args)
                        if retcode:
                            ng_log.logErr(Constants.PKI_SUPERUSER, "Unable to delete bond interface: " + netiface_name,
                                          None)
                interfaces.removeAdapterByName(netiface_name)

            except Exception as e:
                ng_log.logErr(Constants.PKI_SUPERUSER, "Netiface error while disable/delete: " + netiface_name, str(e))
                netiface_errors_dict[netiface_name] = str(e) + '; '

        interfaces.writeInterfaces()

        if netiface_errors_dict == {}:
            return True, "OK"
        return False, netiface_errors_dict


    def checkDefGatewayForMgmtIface(self, netifacesArray: tp.Dict[str, tp.Dict[str, tp.Any]], mgmtIfaceName: str) -> bool:
        if mgmtIfaceName is not None and netifacesArray[mgmtIfaceName]['gateway'] is not None:
            return True

        return False

    # Returns list of all interfaces that can not be changed if iface can not be changed
    def getDependsOfInterface(self, iface: str, interfaces: Interfaces) -> tp.List[str]:
        related_names = [iface]
        adaptr = interfaces.getAdapter(iface)
        if adaptr:
            if 'bond-slaves' in adaptr.attributes:
                slaves = adaptr.attributes['bond-slaves']
                if isinstance(slaves, str):
                    slaves = slaves.split()
                related_names += slaves
        if '.' in iface:
            # Add wlan parent iface
            parent_iface_name = iface[:iface.find('.')]
            related_names += self.getDependsOfInterface(parent_iface_name, interfaces)
        return related_names

    def applyNetifacesConfig(self, netifacesConfigData: tp.Dict[str, tp.Any]) -> tp.Tuple[bool, str]:
        interfaces = Interfaces(interfaces_path=Constants.INTERFACES_PATH, backup_path=Constants.BACKUP_PATH,
                                header_comment="""# Autogenerated
# (c) NGate Labs, CryptoPro LLC
# Do not edit manually; use the web interface or ng-netcfg instead.""")

        status, mgmtIfaceName = self.getNodeMgmtIface()
        if not status or mgmtIfaceName is None:
            return False, "Node has no management interface"

        mgmtIfaceRelatedNames = self.getDependsOfInterface(mgmtIfaceName, interfaces)

        removing_gateways = []   # tp.List[NetworkAdapter]
        try:
            all_netifaces_error_msg_dict = {}  # type: tp.Dict[str, str]
            ng_log.logInfo(Constants.PKI_SUPERUSER, "Applying node netinter"
                                                       "faces network settings", "...")
            netifacesArray = netifacesConfigData.get("Netifaces", {})
            dpdk_interface_settings = self.readDPDKInterfaceSettings()
            device_settings = get_devices_dict()

            self.validateNetifaceSettings(netifacesArray)

            status, result = self.deleteNetifacesExceptMgmt(interfaces, mgmtIfaceRelatedNames, {iface['name'] for slot, iface in dpdk_interface_settings.items()})
            if not status:
                all_netifaces_error_msg_dict = result  # type: ignore

            # Check if Management inteface has defgw
            mgmt_iface_defgw = self.checkDefGatewayForMgmtIface(netifacesArray, mgmtIfaceName)

            # Delete management interface and all depends from list of interfaces which will be saved
            for iface in mgmtIfaceRelatedNames:
                netifacesArray.pop(iface, None)

            for adapter in interfaces.adapters:
                item = adapter.export()

                if mgmt_iface_defgw and item['name'] == mgmtIfaceName:
                    continue

                if item['source'] == 'static' and item.get('gateway'):
                    removing_gateways.append(adapter)

            # Ifup order, same as config order: bond masters, hw ifaces, vlans
            netiface_names_sorted = list(netifacesArray.keys())
            netiface_names_sorted.sort(key=lambda netiface_name: ('bondMode' not in netifacesArray[netiface_name],
                                                                  netiface_name.count('.')))

            for adapter in removing_gateways:
                adapter.setGateway('')

            ng_log.logDebug(Constants.PKI_SUPERUSER,
                            "Generating netifaces settings in order: " + ', '.join(netiface_names_sorted), None)

            for netiface_name in netiface_names_sorted:
                netiface_dict = netifacesArray[netiface_name]
                netiface_error_mgs = ''

                def_gateway = None
                added_interface = None
                iface_params = {
                    'name': netiface_name,
                    'auto': True,
                    'addrFam': 'inet',
                    'mtu': netiface_dict['mtu']
                }

                self.tryDeconfigureDPDKInterface(netiface_name, netiface_dict, dpdk_interface_settings)

                if netiface_dict['addrType'] == NetIfaceAddrType.STATIC:
                    # Set default gateway for exact STATIC Hardware interface
                    if netiface_dict['gateway'] is not None:
                        def_gateway = netiface_dict['gateway']

                    iface_params['source'] = 'static'
                    iface_params['address'] = netiface_dict['address']
                    iface_params['netmask'] = netiface_dict['netmask']
                    iface_params['gateway'] = def_gateway
                elif netiface_dict['addrType'] == NetIfaceAddrType.DHCP:
                    iface_params['source'] = 'dhcp'
                elif netiface_dict['addrType'] == NetIfaceAddrType.BOND_SLAVE:
                    iface_params['source'] = 'manual'
                    iface_params['bond-master'] = netiface_dict['bondMaster']
                elif netiface_dict['addrType'] == NetIfaceAddrType.OFF:
                    iface_params['source'] = 'manual'
                elif netiface_dict['addrType'] == NetIfaceAddrType.MANUAL:
                    iface_params['source'] = 'manual'
                    if netiface_dict.get('address'):
                        iface_params['address'] = netiface_dict['address']
                    if netiface_dict.get('netmask'):
                        iface_params['netmask'] = netiface_dict['netmask']
                elif netiface_dict['addrType'] == NetIfaceAddrType.IPSEC:
                    iface_params.clear()
                    self.configureDPDKInterface(netiface_name, netiface_dict, dpdk_interface_settings, device_settings)
                else:
                    iface_params.clear()
                    netiface_error_mgs += "Unknown addrType on interface " + str(netiface_name) + " " + str(netiface_dict['addrType'])

                if iface_params:
                    added_interface = interfaces.addAdapter(iface_params)

                if added_interface is not None:
                    if 'bondSlaves' in netifacesArray[netiface_name]:
                        added_interface.setBondSlaves(netifacesArray[netiface_name]['bondSlaves'])
                    if 'bondMode' in netifacesArray[netiface_name]:
                        added_interface.setBondMode(netifacesArray[netiface_name]['bondMode'])
                    if 'bondPrimary' in netifacesArray[netiface_name]:
                        added_interface.setBondPrimary(netifacesArray[netiface_name]['bondPrimary'])
                    if 'bondMiimon' in netifacesArray[netiface_name]:
                        if netifacesArray[netiface_name]['bondMiimon'] != 0:
                            added_interface.setBondMiimon(netifacesArray[netiface_name]['bondMiimon'])
                    if 'bondUpDelay' in netifacesArray[netiface_name]:
                        if netifacesArray[netiface_name]['bondUpDelay'] != 0:
                            added_interface.setBondUpDelay(netifacesArray[netiface_name]['bondUpDelay'])
                    if 'bondDownDelay' in netifacesArray[netiface_name]:
                        if netifacesArray[netiface_name]['bondDownDelay'] != 0:
                            added_interface.setBondDownDelay(netifacesArray[netiface_name]['bondDownDelay'])
                    if 'bondLacpRate' in netifacesArray[netiface_name]:
                        added_interface.setUnknown('bond-lacp-rate', netifacesArray[netiface_name]['bondLacpRate'])
                    if 'bondXmitHashPolicy' in netifacesArray[netiface_name]:
                        added_interface.setUnknown('bond-xmit-hash-policy', netifacesArray[netiface_name]['bondXmitHashPolicy'])
                    if 'Extra' in netifacesArray[netiface_name]:
                        added_interface.set_options(netifacesArray[netiface_name]['Extra'])

                if netiface_error_mgs:
                    all_netifaces_error_msg_dict[netiface_name] = \
                        all_netifaces_error_msg_dict.get(netiface_name, '') + netiface_error_mgs

            self.writeDPDKInterfaceSettings(dpdk_interface_settings)

            ng_log.logDebug(Constants.PKI_SUPERUSER, "Validating netifaces settings.", None)

            InterfacesValidation(interfaces).validate_bonding()
            interfaces.writeInterfaces()

            ng_log.logDebug(Constants.PKI_SUPERUSER, "Applying netifaces settings.", None)

            for netiface_name in netiface_names_sorted:
                netiface_error_mgs = ''
                proc_data = ''

                if not netifacesArray[netiface_name]['enabled']:
                    continue
                # Do not ifup bond slaves
                if 'bondMaster' in netifacesArray[netiface_name]:
                    continue

                # Do not ifup DPDK interfaces, either
                if netifacesArray[netiface_name]['addrType'] == NetIfaceAddrType.IPSEC:
                    continue
                try:
                    args = ["ifup", netiface_name]
                    retcode, proc_data = run_process(args)
                    if retcode:
                        netiface_error_mgs += proc_data

                    # Replace default gateway
                    if (netifacesArray[netiface_name]['addrType'] is not None) and \
                        (netifacesArray[netiface_name]['addrType'] == NetIfaceAddrType.STATIC) and \
                            (netifacesArray[netiface_name]['gateway'] is not None):
                        retcode, proc_data = self.applyDefaultGateway(netiface_name, netifacesArray[netiface_name]['gateway'])
                        if retcode:
                            netiface_error_mgs += proc_data

                    if netiface_error_mgs:
                        all_netifaces_error_msg_dict[netiface_name] = \
                            all_netifaces_error_msg_dict.get(netiface_name, '') + netiface_error_mgs

                # adapter not configured, apply first changes
                except Exception as e:
                    all_netifaces_error_msg_dict[netiface_name] = all_netifaces_error_msg_dict.get(netiface_name, '') +\
                                                                  str(e)
                    msg = "Netiface " + netiface_name + " has not been configured: " + proc_data + ". " + str(e)
                    ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))

            if all_netifaces_error_msg_dict == {}:
                return True, "OK"
            all_netifaces_error_msg_str = '; '.join('%s: %s' % (k, str(all_netifaces_error_msg_dict[k])) for k in all_netifaces_error_msg_dict)
            return False, all_netifaces_error_msg_str

        except Exception as e:
            msg = "Error when applying network interface settings"
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e) + " " + repr(traceback.format_exc()))
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Interfaces data: ', json.dumps(netifacesConfigData))
            return False, msg + ": " + str(e)

    def readDPDKInterfaceSettings(self):
        all_devices = get_devices_dict()
        if not os.path.isfile(Constants.NG_IPSEC_INTERFACES_FNAME):
            return {}
        with open(Constants.NG_IPSEC_INTERFACES_FNAME, 'r') as f:
            data = f.read().strip()
            if not data:
                return {}
            return {slot: interface for slot, interface in json.loads(data).items() if slot in all_devices}

    def writeDPDKInterfaceSettings(self, dpdk_interface_settings):
        with open(Constants.NG_IPSEC_INTERFACES_FNAME, 'w') as f:
            f.write(json.dumps(dpdk_interface_settings, sort_keys=True, indent=2))

    def configureDPDKInterface(self, netiface_name, netiface_dict, dpdk_interface_settings, device_settings):
        driver = dpdk_interface_settings.get(netiface_dict['pciAddress'], {}).get('kernel_driver', None) or \
                 device_settings[netiface_dict['pciAddress']]['Driver_str']
        network = ipaddress.ip_network(netiface_dict['address'] + '/' + netiface_dict['netmask'], False)
        dpdk_interface_settings[netiface_dict['pciAddress']] = {
            'name': netiface_name,
            'address': netiface_dict['address'],
            'netmask': netiface_dict['netmask'],
            'kernel_driver': driver,
            'dpdk_driver': Constants.IPSEC_KERNEL_DRIVER_TO_DPDK_DRIVER[driver],
            'gateway': str(network[1]),
            'broadcast': str(network.broadcast_address),
            'mtu': netiface_dict['mtu']
        }

    def tryDeconfigureDPDKInterface(self, netiface_name, netiface_dict, dpdk_interface_settings):
        if netiface_dict['pciAddress'] in dpdk_interface_settings and netiface_dict['addrType'] != 4:
            dpdk_interface_settings = dpdk_interface_settings.pop(netiface_dict['pciAddress'], None)
            if dpdk_interface_settings:
                bindDriver(netiface_dict['pciAddress'], dpdk_interface_settings['kernel_driver'])
