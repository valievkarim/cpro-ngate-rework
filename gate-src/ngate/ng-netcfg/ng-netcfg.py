#!/usr/bin/python3

import ipaddress
import netifaces
import typing as tp
import os
import os.path
import sys
from debinterface.interfaces import Interfaces
from dialog import Dialog

from constants import NetCfgConstants
from ngate_common import Constants, run_process


class InterfaceNameDescription:
    def __init__(self, name: str, description: str):
        self.name = name
        self.description = description


def clearquit() -> None:
    os.system('clear')
    sys.exit(0)


def get_iface(iface_name: str):
    interfaces = Interfaces(interfaces_path=Constants.INTERFACES_PATH, backup_path=Constants.BACKUP_PATH)
    adapters = interfaces.adapters
    for adapter in adapters:
        item = adapter.export()
        if item['name'] == iface_name:
            return item
    return None


def up_adapter(if_name: str):
    ret_code, pRes = run_process(["ifup", if_name])
    return ret_code, pRes


def down_adapter(if_name: str):
    ret_code, pRes = run_process(["ifdown", if_name])
    return ret_code, pRes


def delete_vlan_iface(if_name: str):
    ret_code, pRes = run_process(["ip", "link", "delete", if_name])
    return ret_code, pRes


# Select and write management and internal interfaces in separate files
def select_and_write_iface(d: Dialog, iface_type: int) -> None:
    available_adapters = available_ifaces()
    choices = []
    management_iface_name = ''

    if iface_type == NetCfgConstants.ISMANAGEMENT:
        management_iface_name = read_iface_from_file(Constants.MANAGEMENT_IFACE_PATH)
    else:
        pass

    for adapter in available_adapters:
        selected_iface = get_iface(adapter.name)
        # Can not assign bond slaves
        if selected_iface and (selected_iface['source'] == NetCfgConstants.STATIC) and 'bond-master' not in selected_iface:
            if adapter.name == management_iface_name:
                choices.append((adapter.name, adapter.description, True))
            else:
                choices.append((adapter.name, adapter.description, False))

    choices.append(('', "Deselect management interface", not management_iface_name))

    # Only configured interface can be marked as management
    # If there is no one show message
    # Management interface
    if iface_type == NetCfgConstants.ISMANAGEMENT:
        if not choices:
            d.msgbox(text="No interfaces configured and can be marked as management. Only static IP interfaces allowed.", colors=True)
        else:
            code, tag = d.radiolist(NetCfgConstants.TXT_SELECT_INTERFACE, choices=sorted(choices), title="Management interface", width=55)

            if (code == d.OK) and (tag == ''):
                if os.path.exists(Constants.MANAGEMENT_IFACE_PATH):
                    try:
                        os.remove(Constants.MANAGEMENT_IFACE_PATH)
                    except Exception as e:
                        d.msgbox(text=str(e), colors=True)
            elif (code == d.OK) and (tag != ''):
                try:
                    # Write management interface name in file
                    write_iface_to_file(Constants.MANAGEMENT_IFACE_PATH, tag)
                    d.msgbox("Interface " + tag + " has been set as management")
                except IOError as e:
                    d.msgbox(text=str(e), colors=True)
            else:
                pass
    # Cluster interface, sorely missed
    # Internal interface was here, rip in pepperoni et in quattro formaggi
    # Health check interface, lord rest its soul
    # Nothing to do
    else:
        pass


def configure_static_iface(d, iface_sel_name, interfaces, val_ip_addr, val_netm, val_gatew):
    r_code = False
    ret_code = False
    pRes = ''
    proc_data = ''
    selected_iface = get_iface(iface_sel_name)
    if selected_iface is not None:
        try:
            ip_addr = selected_iface['address']
            netmask = selected_iface['netmask']
        except KeyError:
            ip_addr = ''
            netmask = ''
        except TypeError:
            ip_addr = ''
            netmask = ''

        # Gateway can be empty, in this case you get no ip_address and netmask
        # That's why it try another block
        try:
            gateway = selected_iface['gateway']
        except KeyError:
            gateway = ''
        except TypeError:
            gateway = ''
    else:
        ip_addr = val_ip_addr
        netmask = val_netm
        gateway = val_gatew

    if selected_iface is not None:  # if_iface_configured
        interfaces.removeAdapterByName(iface_sel_name)
    try:
        code, values = d.form(NetCfgConstants.TXT_CONFIG_STATIC_TITLE, [
            # title, row_1, column_1, field, row_1, column_20, field_length, input_length
            ('IP Address', 1, 1, ip_addr, 1, 20, 15, 15),
            # title, row_2, column_1, field, row_2, column_20, field_length, input_length
            ('Netmask', 2, 1, netmask, 2, 20, 15, 15),
            # title, row_3, column_1, field, row_3, column_20, field_length, input_length
            ('Gateway', 3, 1, gateway, 3, 20, 15, 15)
        ], width=50)

        if code == d.OK:
            # remove other default gateways
            if values[2]:
                gateways_to_remove = []
                for adapter in interfaces.adapters:
                    item = adapter.export()
                    if item['source'] == NetCfgConstants.STATIC and item.get('gateway'):
                        gateways_to_remove.append(adapter)
                if gateways_to_remove:
                    if d.yesno("There can only be one default gateway. Remove it from other interfaces?") == d.OK:
                        args = ["ip", "route", "delete", "default"]
                        retcode, proc_data = run_process(args)
                        for item in gateways_to_remove:
                            item.setGateway(None)  # dirty, dirty hack. probably. i dunno, seems reasonable.
                        write_result(interfaces)
                    else:
                        return

            try:
                ipaddress.ip_address(values[0])
                ipaddress.ip_address(values[1])
            except:
                raise ValueError("IP or Netmask address is incorrect.")

            if gateway is not None and gateway != '':
                try:
                    ipaddress.ip_address(values[2])
                except:
                    raise ValueError("Gateway IP address is incorrect.")

            interfaces.addAdapter({
                'name': iface_sel_name,
                'auto': True,
                'addrFam': 'inet',
                'source': NetCfgConstants.STATIC,
                'address': values[0],
                'netmask': values[1],
                'gateway': values[2]}, 0)
            # adapter configured, down it, apply new changes, up it
            try:
                interfaces.downAdapter(iface_sel_name)
                write_result(interfaces)
                interfaces.upAdapter(iface_sel_name)
                # Add def gateway for current interface if values[2] is not empty
                if values[2]:
                    ret_code, proc_data = apply_default_gateway(iface_sel_name, values[2])
            # adapter not configured, apply first changes
            except TypeError:
                write_result(interfaces)

            if ret_code:
                d.msgbox('Error: ' + str(proc_data))

    except (KeyError, ValueError, TypeError) as e:
        d.msgbox(text="Interface has not been configured: " + str(e), colors=True)
        configure_static_iface(d, iface_sel_name, interfaces, values[0], values[1], values[2])
    except IndexError:
        menu_interface_configure_type(d, iface_sel_name, selected_iface, interfaces)


def apply_default_gateway(netiface_name: str, def_gateway):
    args = ["ip", "route", "replace", "default", "via", str(def_gateway), "dev", netiface_name]
    retcode, proc_data = run_process(args)
    return retcode, proc_data


def configure_dhcp_iface(d, iface_sel_name: str, interfaces):
    r_code = False
    pRes = ''
    selected_iface = get_iface(iface_sel_name)
    try:
        if selected_iface is not None:  # if_iface_configured delete old iface
            interfaces.removeAdapterByName(iface_sel_name)

        interfaces.addAdapter({
            'name': iface_sel_name,
            'auto': True,
            'addrFam': 'inet',
            'source': NetCfgConstants.DHCP
        }, 0)
        # adapter configured, down it, apply new changes, up it
        try:
            r_code, pRes = down_adapter(iface_sel_name)
            write_result(interfaces)
            r_code, pRes = up_adapter(iface_sel_name)
        # adapter not configured, apply first changes
        except TypeError:
            write_result(interfaces)
        if r_code:
            d.msgbox("Error: " + str(pRes))

    except TypeError as e:
        d.msgbox(text="Interface has not been configured: " + str(e), colors=True)
        configure_dhcp_iface(d, iface_sel_name, interfaces)
    except IndexError:
        menu_interface_configure_type(d, iface_sel_name, selected_iface, interfaces)


def configure_vlan_iface(d, iface_sel_name: str, interfaces, val_vlan_id, val_ip_addr, val_netm, val_gatew):
    r_code = False
    pRes = ''
    available_adapters = available_ifaces()
    if iface_sel_name.count('.') > 0:
        selected_iface = get_iface(iface_sel_name)
    else:
        selected_iface = None

    if selected_iface is not None:
        try:
            vlan_name = selected_iface['name']
            vlan_id = vlan_name.split('.', 1)[1]
        except KeyError:
            vlan_id = ''
        except TypeError:
            vlan_id = ''

        try:
            ip_addr = selected_iface['address']
            netmask = selected_iface['netmask']
        except KeyError:
            ip_addr = ''
            netmask = ''
        except TypeError:
            ip_addr = ''
            netmask = ''

        # Gateway can be empty, in this case you get no ip_address and netmask
        # That's why it try another block
        try:
            gateway = selected_iface['gateway']
        except KeyError:
            gateway = ''
        except TypeError:
            gateway = ''
    else:
        vlan_id = val_vlan_id
        ip_addr = val_ip_addr
        netmask = val_netm
        gateway = val_gatew

    try:
        code, values = d.form(NetCfgConstants.TXT_CONFIG_STATIC_TITLE, [
            ('VLAN ID', 1, 1, vlan_id, 1, 20, 15, 15),
            ('IP Address', 2, 1, ip_addr, 2, 20, 15, 15),
            ('Netmask', 3, 1, netmask, 3, 20, 15, 15),
            ('Gateway', 4, 1, gateway, 4, 20, 15, 15)
        ], width=50)

        if code == d.OK:
            # VLAN ID, IP Address and Netmask must be entered, Gateway is optional
            if not values[0]:
                raise ValueError("VLAN ID is a required option")
            try:
                int(values[0])
            except:
                raise ValueError("VLAN ID must be an integer, only digits are allowed.")

            try:
                ipaddress.ip_address(values[1])
                ipaddress.ip_address(values[2])
            except:
                raise ValueError("IP or Netmask address is incorrect.")

            if values[3] is not None and values[3] != '':
                try:
                    ipaddress.ip_address(values[3])
                except:
                    raise ValueError("Gateway IP address is incorrect.")

            new_iface_sel_name = iface_sel_name.split('.', 1)[0]

            check_vlan_id_range(values[0], iface_sel_name)

            name = new_iface_sel_name + '.' + str(values[0])
            if ((selected_iface is not None) and (selected_iface['name'] != str(name))) or (selected_iface is None):
                check_iface_repeaded_vlan_id(available_adapters, new_iface_sel_name, values[0])

            if selected_iface is not None:  # if_iface_configured
                interfaces.removeAdapterByName(iface_sel_name)

            interfaces.addAdapter({
                'name': name,
                'auto': True,
                'addrFam': 'inet',
                'source': NetCfgConstants.STATIC,
                'address': values[1],
                'netmask': values[2],
                'gateway': values[3],
            }, 0)

            try:
                (r_code, pRes) = down_adapter(name)
                write_result(interfaces)
                (r_code, pRes) = up_adapter(name)
            # adapter not configured, apply first changes
            except TypeError as e:
                write_result(interfaces)
            if r_code:
                d.msgbox('Error: ' + str(pRes))
            # Delete previous iface settings from system if iface is editing
            if (selected_iface is not None) and (selected_iface['name'] != str(name)):
                (r_code, pRes) = delete_vlan_iface(selected_iface['name'])
                if r_code:
                    d.msgbox('Error: ' + str(pRes))

    except (KeyError, ValueError, TypeError) as e:
        d.msgbox(text="Interface has not been configured: " + str(e), colors=True)
        configure_vlan_iface(d, iface_sel_name, interfaces, values[0], values[1], values[2], values[3])
    except IndexError:
        menu_interface_configure_type(d, iface_sel_name, selected_iface, interfaces)


def check_iface_repeaded_vlan_id(available_adapters, selected_iface_name: str, vlan_id) -> None:
    for adapter in available_adapters:
        if adapter.name == str(selected_iface_name) + '.' + str(vlan_id):
            raise ValueError("VLAN ID cannot be repeated for exact interface: " + str(selected_iface_name))


def check_vlan_id_range(vlan_id: int, selected_iface_name: str) -> None:
    if int(vlan_id) < 2 or int(vlan_id) > 4094:
        raise ValueError("VLAN ID must be from 2 to 4094 for interface: " + str(selected_iface_name))


def available_ifaces() -> tp.List[InterfaceNameDescription]:
    hardw_ifaces = netifaces.interfaces()
    available_adapters = []
    configured_interfaces = Interfaces(interfaces_path=Constants.INTERFACES_PATH, backup_path=Constants.BACKUP_PATH).adapters
    # Hardware interfaces
    for elem in hardw_ifaces:
        if 'lo' == elem:
            continue
        if 'tunhub' in elem:
            continue

        addrs = netifaces.ifaddresses(elem)
        current_iface = get_iface(elem)

        try:
            description = addrs[netifaces.AF_LINK][0]['addr']
        except IndexError:
            description = ''
        except KeyError:
            description = ''
        try:
            if current_iface['source'] == NetCfgConstants.STATIC:
                try:
                    address = current_iface['address']
                    description += ' (' + address + ')'
                except KeyError:
                    description += ' No IP Assigned'

            elif current_iface['source'] == NetCfgConstants.DHCP:
                if netifaces.AF_INET not in addrs:
                    description += ' No IP Assigned'
                else:
                    description += ' ('
                    for ip_addr in addrs[netifaces.AF_INET]:
                        description += ip_addr['addr'] + ' '
                    description += ')'
            elif current_iface['source'] == NetCfgConstants.MANUAL:
                if 'bond-master' in current_iface:
                    description += ' Bond slave'
                else:
                    description += ' No IP Assigned'
            else:
                description += ' Unknown interface type'
        except TypeError:
            description += ' No IP Assigned'

        iface = InterfaceNameDescription(elem, description)
        available_adapters.append(iface)

    # Configured VLANs
    for elem in configured_interfaces:
        try:
            elem_name = elem.attributes['name']
        except IndexError:
            elem_name = ''
        except KeyError:
            elem_name = ''

        if elem_name in hardw_ifaces:
            continue

        try:
            elem_addr = elem.attributes['address']
        except IndexError:
            elem_addr = ''
        except KeyError:
            elem_addr = ''

        if elem_addr is None:
            description = ' No IP Assigned'
        else:
            description = '(' + elem_addr + ')'

        iface = InterfaceNameDescription(elem_name, description)
        available_adapters.append(iface)

    return available_adapters


# Read interface name from file
def read_iface_from_file(path):
    try:
        f = open(path, 'r')
    # create Iface file
    except IOError:
        f = open(path, 'w+')
    iface_name = f.read().strip()
    f.close()
    return iface_name


# Write interface name to file
def write_iface_to_file(path, tag):
    # create file if it does not exist
    try:
        with open(path, 'w+') as f:
            f.write(tag)
    except IOError as e:
        raise IOError("Selected interfaces file writing error: " + str(e))


def config_network_view(available_adapters):
    interfaces = Interfaces(interfaces_path=Constants.INTERFACES_PATH, backup_path=Constants.BACKUP_PATH)

    choices = []
    for adapter in available_adapters:
        # Mark interface in view menu according to assigned labels
        iface_labels = isMgmt(adapter.name)
        current_iface = interfaces.getAdapter(adapter.name)
        if current_iface is not None:
            if current_iface.attributes['source'] == NetCfgConstants.STATIC:
                current_iface_type = 'S'
            elif current_iface.attributes['source'] == NetCfgConstants.DHCP:
                current_iface_type = 'D'
            else:
                current_iface_type = 'OFF'
            adapter_info = adapter.name + ' ' + adapter.description
            if iface_labels != '':
                choices.append((adapter_info, '' + current_iface_type + '   ' + iface_labels))
            else:
                choices.append((adapter_info, '' + current_iface_type))
            # Add if it is available adapter (not configured)
        else:
            if iface_labels != '':
                choices.append((adapter.name + ' ' + adapter.description, 'OFF' + iface_labels))
            else:
                choices.append((adapter.name + ' ' + adapter.description, 'OFF' + ''))
    return choices


def isMgmt(adapter_name):
    iface_label = ''
    management_iface_name = read_iface_from_file(Constants.MANAGEMENT_IFACE_PATH)
    if adapter_name == management_iface_name:
        iface_label = ' M'

    return iface_label

def interface_restart(adapter_name):
    down_adapter(adapter_name)
    up_adapter(adapter_name)


def write_result(interfaces):
    interfaces.writeInterfaces()


def menu_network_config(d):
    available_adapters = available_ifaces()

    choices_mgmt = config_network_view(available_adapters)

    # If no network adapters available msgbox output
    if not choices_mgmt:
        d.msgbox(text=NetCfgConstants.TXT_NO_ADAPTERS_DETECTED, colors=True)
    else:
        code, tag = d.menu(NetCfgConstants.TXT_SELECT_INTERFACE,
                           choices=sorted(choices_mgmt),
                           title="View network configuration",
                           width=60)


def menu_configure_interface(d, interfaces):
    available_adapters = available_ifaces()
    if not available_adapters:
        d.msgbox(text=NetCfgConstants.TXT_NO_ADAPTERS_DETECTED, colors=True)
        return
    choices = []
    for adapter in available_adapters:
        choices.append((adapter.name, adapter.description))

    code, tag = d.menu(NetCfgConstants.TXT_SELECT_INTERFACE,
                       choices=sorted(choices),
                       title="Configure interface")
    if code == d.OK:
        iface_sel_name = tag  # Name of selected interface, that name writes to interfaces file

        selected_iface = get_iface(tag)
    # Hardware interfaces can be configured as static, dhcp or deleted/disabled
    if code == d.OK:
        menu_interface_configure_type(d, iface_sel_name, selected_iface, interfaces)


def menu_interface_configure_type(d, iface_sel_name, selected_iface, interfaces):
    if iface_sel_name.count('.') > 0:
        choices = [(NetCfgConstants.VLAN, 'Configure interface as VLAN'),
                   (NetCfgConstants.DISABLE, 'Disable interface')]
    elif selected_iface and ('bond-master' in selected_iface or 'bond-mode' in selected_iface):
        msg = ''
        if 'bond-master' in selected_iface:
            msg += 'Slave of ' + selected_iface['bond-master'] + '. '
        msg += 'To configure that interface use admin web interface'
        d.msgbox(msg)
        menu_configure_interface(d, interfaces)
        return
    elif selected_iface and 'bond-slaves' in selected_iface:
        choices = [(NetCfgConstants.STATIC, 'Configure static address'),
                   (NetCfgConstants.DHCP, 'Configure interface by DHCP'),
                   (NetCfgConstants.VLAN, 'Configure interface as VLAN')]
        # To manage bond use web interface
        # ('destroy', 'Destroy bond interface')]
    else:
        choices = [(NetCfgConstants.STATIC, 'Configure static address'),
                   (NetCfgConstants.DHCP, 'Configure interface by DHCP'),
                   (NetCfgConstants.VLAN, 'Configure interface as VLAN'),
                   (NetCfgConstants.DISABLE, 'Disable interface')]
    code, tag = d.menu(NetCfgConstants.TXT_SELECT_INTERFACE_CONF,
                       choices=choices,
                       title="Configure interface")

    if code == d.OK:
        vlan_id = ''
        ip_addr = ''
        netm = ''
        gatew = ''
        if tag == NetCfgConstants.STATIC:
            # Configute selected interface as Static
            configure_static_iface(d, iface_sel_name, interfaces, ip_addr, netm, gatew)
            # Configure selected interface as DHCP
        elif tag == NetCfgConstants.DHCP:
            configure_dhcp_iface(d, iface_sel_name, interfaces)
            # Configure selected interface as VLAN
        elif tag == NetCfgConstants.VLAN:
            configure_vlan_iface(d, iface_sel_name, interfaces, vlan_id, ip_addr, netm, gatew)
            # Disable selected interface (delete it from /etc/network/interfaces)
        elif tag == 'destroy':
            slaves = selected_iface['bond-slaves']
            down_adapter(iface_sel_name)
            for slave_name in slaves:
                interfaces.removeAdapterByName(slave_name)
            interfaces.removeAdapterByName(iface_sel_name)
            write_result(interfaces)
        elif tag == NetCfgConstants.DISABLE:
            r_code = False
            pRes = ''
            # Check either iface is configured or not
            # If iface has not been configured we can't use delete_vlan_iface correctly and an error occurs
            (ret_code, pRes) = down_adapter(iface_sel_name)
            interfaces.removeAdapterByName(iface_sel_name)
            write_result(interfaces)
            if iface_sel_name.count('.') > 0 and pRes != '':
                (r_code, pRes) = delete_vlan_iface(iface_sel_name)
            if r_code:
                d.msgbox('Error: ' + str(pRes))
            else:
                d.msgbox('Interface disabled', width=0, height=0)
    else:
        menu_configure_interface(d, interfaces)


def menu_restart_network(d) -> None:
    available_adapters = available_ifaces()
    choices = []
    adapter_name_list = []  # List of names of all interfaces

    for adapter in available_adapters:
        choices.append((adapter.name, adapter.description))
        adapter_name_list.append(adapter.name)

    choices.append(('ALL', 'Restart all interfaces'))

    code, tag = d.menu(NetCfgConstants.TXT_SELECT_INTERFACE,
                       choices=sorted(choices),
                       title="Restart network")
    # Restart all interfaces
    if code == d.OK and tag == 'ALL':
        for elem in enumerate(adapter_name_list):
            interface_restart(elem[1])
    # Restart exact interface
    if code == d.OK and tag != 'ALL':
        interface_restart(str(tag))


def menu_section():
    d = Dialog(dialog='dialog')
    d.set_background_title("nGate Interfaces Configuration Tool")
    return d


def main_menu(d):
    code, tag = d.menu(NetCfgConstants.TXT_SELECT_MAIN_MENU,
                       choices=[(NetCfgConstants.NETWORK_CONFIG, ''),
                                (NetCfgConstants.CONFIGURE_INTERFACES, ''),
                                (NetCfgConstants.SELECT_MANAGEMENT_INTERFACE, ''),
                                (NetCfgConstants.RESTART_NETWORK, '')],
                       title="Main menu")
    if code == d.CANCEL or code == d.ESC:
        management_iface_name = read_iface_from_file(Constants.MANAGEMENT_IFACE_PATH)
        if management_iface_name == '':
            # Check that management iface is set before leaving
            if d.yesno('No interface marked as management, but it must be set before leaving. Continue without it?') == d.OK:
                d.msgbox('Management interface must be set for configuring NGate. Start ng-netcfg next time and choose management interface.')
            else:
                tag = NetCfgConstants.BACK_TO_MAIN_MENU

    return code, tag


if __name__ == '__main__':

    if os.getuid() != 0:
        print(NetCfgConstants.TXT_ERR_ROOT_REQUIRED)
        sys.exit(1)

    d = menu_section()
    available_adapters = available_ifaces()
    if not available_adapters:
        d.msgbox(text=NetCfgConstants.TXT_NO_ADAPTERS_DETECTED, colors=True)

    choices = []
    for adapter in available_adapters:
        choices.append((adapter.name, adapter.description))

    interfaces = Interfaces(interfaces_path=Constants.INTERFACES_PATH, backup_path=Constants.BACKUP_PATH)

    while True:

        menu = main_menu(d)
        code = menu[0]
        tag = menu[1]

        if tag == NetCfgConstants.NETWORK_CONFIG:
            menu_network_config(d)

        elif tag == NetCfgConstants.CONFIGURE_INTERFACES:
            menu_configure_interface(d, interfaces)

        elif tag == NetCfgConstants.SELECT_MANAGEMENT_INTERFACE:
            select_and_write_iface(d, NetCfgConstants.ISMANAGEMENT)

        elif tag == NetCfgConstants.RESTART_NETWORK:
            menu_restart_network(d)
        elif tag == NetCfgConstants.BACK_TO_MAIN_MENU:
            continue
        else:
            clearquit()
