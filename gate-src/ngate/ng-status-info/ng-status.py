#!/usr/bin/env python3

import datetime
import getpass
import json
import os
import subprocess
import sys
import typing as tp

from certool_interact import certool
import netifaces  # type: ignore

from constants import StatusInfoConstants as Constants
from ngate_common import is_mc, is_node
from ngate_common.constants import MC_VERSION_FILE, NODE_VERSION_FILE

def printDateTime() -> None:
    print('Current date and time: ' + str(datetime.datetime.now()))
    try:
        process = subprocess.Popen(['timedatectl', 'status'], stdout=subprocess.PIPE)
        process_data = process.communicate()
        data = strToDict(process_data[0].decode('utf-8'), '\n', ': ')
        ntpSyncStatus = data.get(Constants.NTP_SYNC) or 'Unknown'
        print(Constants.NTP_SYNC + ': ' + str(ntpSyncStatus))
    except Exception as e:
        print('Unable to get NTP sync status:', e)


def getType(mc: bool, node: bool) -> str:
    if not os.path.isfile(Constants.TYPE_FILE):
        if mc and node:
            return 'Complete'
        if mc:
            return 'Management'
        if node:
            return 'Node'
        return 'Unknown'

    with open(Constants.TYPE_FILE) as typeFile:
        typeIn = typeFile.read().strip().lower()

    # if more special prefixes appear, will move it to constants as a list.
    if typeIn.startswith('vm'):
        return 'VM ' + typeIn[2:].capitalize()
    if typeIn.startswith('wl'):
        return 'Wallarm ' + typeIn[2:].capitalize()

    return typeIn.capitalize()


def installationData() -> tp.Tuple[tp.List[tp.List[str]], bool, bool]:
    result = []
    instIsMC = is_mc()
    instIsNode = is_node()

    result.append(['Installation type', getType(instIsMC, instIsNode)])

    if instIsMC:
        with open(MC_VERSION_FILE) as verMCFile:
            result.append(['MC version', verMCFile.read().strip()])

    if instIsNode:
        with open(NODE_VERSION_FILE) as verNodeFile:
            result.append(['Node version', verNodeFile.read().strip()])

    if os.path.isfile(Constants.VERSION_FILE):
        with open(Constants.VERSION_FILE) as verFile:
            result.append(['Ngate version', verFile.read().strip()])

    return result, instIsNode, instIsMC


def strToDict(src: str, lineDelim: str = '\n', keyDelim: str = '=') -> tp.Dict[str, str]:
    result = {}  # type: tp.Dict[str, str]
    intermediate = src.split(lineDelim)
    for line in intermediate:
        if keyDelim in line:
            key, val = line.split(keyDelim, 1)
            result[key.strip()] = val.strip()

    return result


def checkStatus(serviceName: str) -> tp.Dict[str, str]:
    try:
        process = subprocess.Popen(['systemctl', 'show', serviceName], stdout=subprocess.PIPE)
        fullStatus = strToDict(process.communicate()[0].decode())
    except Exception as e:
        return {'Error': 'Could not get data about service ' + serviceName + ': ' + str(e)}

    return fullStatus


def printColumns(data: tp.Any, header: tp.Any = None, padding: int = 2) -> None:
    if data is None:
        data = []
    data.append(['.'])
    columnWidth = max(len(str(word)) for line in data for word in line) + padding

    if header is not None:
        print(header)

    for line in data:
        print(''.join(str(word).ljust(columnWidth) for word in line))

    print('')


def extractServiceData(fullData: tp.Dict[str, str], target: tp.Any) -> None:
    for name, service in fullData.items():
        datum = checkStatus(service)
        if 'LoadError' in datum:
            target.append([name, 'Not loaded'])
        elif 'Error' in datum:
            target.append([name, datum['Error']])
        else:
            state = datum.get('ActiveState', '') + ' (' + datum.get('SubState', '') + ')'
            tasks = datum.get('TasksCurrent', '')
            target.append([name, state, tasks])


def servicesData() -> tp.List:
    result = [['Name', 'State', 'Tasks']]

    extractServiceData(Constants.commonServices, result)

    if is_mc():
        extractServiceData(Constants.MCServices, result)

    if is_node():
        extractServiceData(Constants.nodeServices, result)

    return result


def getFreeSpace() -> tp.List:
    result = [['Partition', 'Available space (megabytes)']]  # type: tp.List

    try:
        varStat = os.statvfs('/var')
        varSize = varStat.f_bavail * varStat.f_frsize / 1024 / 1024
        result.append(['/var', varSize])
    except OSError as e:
        result.append(['/var', 'Error while getting disk statistics: ' + str(e)])

    try:
        dataStat = os.statvfs('/data')
        dataSize = dataStat.f_bavail * dataStat.f_frsize / 1024 / 1024
        result.append(['/data', dataSize])
    except OSError as e:
        result.append(['/data', 'Error while getting disk statistics: ' + str(e)])

    return result


def getIfaceAddresses(ifaceName: str) -> tp.Dict:
    result = {}  # type: tp.Dict

    ifaceAddrList = netifaces.ifaddresses(ifaceName)

    IPs = []  # type: tp.List
    if netifaces.AF_INET not in ifaceAddrList:
        IPs.append(['No IP addresses'])
    else:
        IPs.append(['Number', 'Address', 'Netmask'])
        for i, IPAddr in enumerate(ifaceAddrList[netifaces.AF_INET]):
            IPs.append([i, IPAddr['addr'], IPAddr['netmask']])

    MACs = []  # type: tp.List
    if netifaces.AF_LINK not in ifaceAddrList:
        MACs.append(['No MAC addresses'])
    else:
        MACs.append(['Number', 'Address'])
        for i, MACAddr in enumerate(ifaceAddrList[netifaces.AF_LINK]):
            MACs.append([i, MACAddr['addr']])

    result['Name'] = ifaceName
    result['IP'] = IPs
    result['MAC'] = MACs

    return result


def printIfaceData(iface: str, displayName: str) -> None:
    try:
        f = open(iface, 'r')
    except Exception as e:
        print('Could not get information about ' + displayName + ' interface:\n' + str(e) + '\n.\n')
        return
    ifaceFileData = f.read().strip()
    f.close()

    if ifaceFileData is None or ifaceFileData == '':
        print('Could not get information about ' + displayName + ' interface:\nFile empty\n.\n')
        return
    elif iface == Constants.IP_WS_IFACE_PATH:
        ifaceName = strToDict(ifaceFileData).get('interfacename')
    else:
        ifaceName = ifaceFileData

    if ifaceName is None:
        print('Could not get information about ' + displayName + ' interface:\nFile empty\n.\n')
        return

    try:
        data = getIfaceAddresses(ifaceName)
    except Exception as e:
        print('Iface ' + displayName + ' (' + ifaceName + ') is not set:\n' + str(e))
        return

    ifaceheader = displayName + ' interface name: ' + data['Name']
    ifacedata = [['IPs']] + data['IP'] + [['MACs']] + data['MAC']
    printColumns(ifacedata, ifaceheader, 3)


def takeFromString(src: tp.Optional[str], start: str, finish: str) -> tp.Optional[str]:
    if src is None:
        return None
    if start not in src:
        return None
    intermediate = src[src.find(start) + len(start):]

    if finish not in intermediate:
        return None
    return intermediate[:intermediate.find(finish)]


def getBindingsStatus(instData: tp.List[tp.List[str]]) -> tp.Dict:
    result = {}
    try:
        if 'MC version' in instData:
            if not os.path.isfile(Constants.BINDINGS_CNF_DIR + Constants.BINDINGS_ADMIN):
                result['ng-admin status'] = 'Error: could not find the admin bindings file'
            else:
                adminBindFile = open(Constants.BINDINGS_CNF_DIR + Constants.BINDINGS_ADMIN)
                adminBindData = adminBindFile.read()
                adminBindFile.close()
                if 'sspi_certificate' in adminBindData:
                    result['ng-admin status'] = 'Secure'
                else:
                    result['ng-admin status'] = 'Not secure'

        if 'Node version' in instData:
            if not os.path.isfile(Constants.BINDINGS_CNF_DIR + Constants.BINDINGS_NODE):
                result['ng-bindings status'] = 'Error: could not find the node bindings file'
            else:
                MCBindFile = open(Constants.BINDINGS_CNF_DIR + Constants.BINDINGS_NODE)
                MCBindData = MCBindFile.read()
                MCBindFile.close()

                inLocation = takeFromString(MCBindData, 'location / {', '}')
                proxyPassLine = takeFromString(inLocation, 'proxy_pass ', ';')
                if proxyPassLine is None or 'https' not in proxyPassLine:
                    result['ng-bindings status'] = 'Not secure'
                else:
                    result['ng-bindings status'] = 'Secure'
    except Exception as e:
        result['Error'] = str(e)
    return result

def readJson(fie_name: str) -> tp.Any:
    with open(fie_name, "r") as json_file:
        return json.loads(json_file.read())


def getExpirationDates() -> tp.List:
    result = [['Name', 'Expires']]
    with certool.OutputFile(Constants.PKI_SUPERUSER, True) as cert_temp_file:
        try:
            SNData = readJson(Constants.CERTCFG_CONFIG_FILE)
        except Exception as e:
            return [['Error:', 'while reading ng-certcfg config file: ' + str(e)]]

        SNs = {}
        for name, SN in Constants.certSN.items():
            SNs[name] = SNData['certCfgConf'].get(SN[0])

        storesList = [store.get('Name') for store in certool.CertoolInteract.storeListStores(Constants.PKI_OWNER).get('StoragesList')]
        for name, SN in SNs.items():
            try:
                if SN is None:
                    result.append([name, 'Serial not found'])
                elif Constants.certSN[name][1].lower() not in storesList:
                    result.append([name, 'Could not open storage'])
                else:
                    certool.CertoolInteract.certExportCert(Constants.PKI_OWNER, Constants.certSN[name][1], SN, cert_temp_file.name)
                    date = certool.CertoolInteract.certParseCert(Constants.PKI_SUPERUSER, cert_temp_file.name)['Certificate']['CertValidTo']
                    result.append([name, date])
            except Exception as e:
                result.append([name, 'Could not get cert data: ' + str(e)])

    return result


def printSessionCount() -> None:
    try:
        args = ['tarantoolctl', 'eval', 'ng_tnt', '/opt/ngate/ng-status-info/tnt_stats.lua']
        process = subprocess.Popen(args, stdout=subprocess.PIPE)
        tntStatsString = process.communicate()[0].decode()
        tntStats = strToDict(tntStatsString, lineDelim='\n', keyDelim=': ')
        print('Current sessions count: ' + tntStats['session count'] + '\n')
    except Exception:
        print('Authentication database appears to be offline.\n')


if __name__ == '__main__':
    try:
        printDateTime()
        print('Current user: ' + getpass.getuser() + '\n.\n')

        if os.getuid() != 0:
            print('Sorry, root privileges required.')
            sys.exit(Constants.RESULT_PROCESS_ERROR)
        else:
            installData, instIsNode, instIsMC = installationData()
            if instIsNode:
                printSessionCount()
            printColumns(list(installData), 'Installation data:')

            printColumns(servicesData(), 'Services status:')

            space = getFreeSpace()
            printColumns(space, 'Free space:')

            if 'Node version' in installData:
                printIfaceData(Constants.MANAGEMENT_IFACE_PATH, 'Management')
                printIfaceData(Constants.IP_WS_IFACE_PATH, 'IP-WS-Proxy')

            bindState = getBindingsStatus(installData)
            printColumns(list(bindState), 'Bindings:')

            printColumns(getExpirationDates(), '\nCertificate expiration dates:')
    except Exception as e:
        print(e)
        sys.exit(Constants.RESULT_PROCESS_ERROR)

    sys.exit(Constants.RESULT_OK)
