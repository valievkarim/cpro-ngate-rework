import argparse
import datetime
import glob
import json
import os
import shutil
import socket
import subprocess
import sys
import tarfile
import typing as tp
import requests
from contextlib import contextmanager

from certool_interact import certool

from constants import StatusInfoConstants as Constants
from ngate_common import run_process


def get_directory_service_addr_port() -> tp.Tuple[str, int]:
    src_path = Constants.CONFIG_CURRENT_CNF_FNAME
    try:
        with open(src_path) as f:
            data = json.loads(f.read())["ServerConfig"]
            return data["backendAddr"], data["backendPort"]
    except Exception:
        return "localhost", 7000


def get_dpdk_lcore_wcore_sum() -> int:
    src_path = Constants.CONFIG_CURRENT_CNF_FNAME
    try:
        with open(src_path) as f:
            data = json.loads(f.read())["ServerConfig"]["Cluster"]
            return data["dpdkCores"] + data["dpdkSchedulerCores"] - 1
    except Exception:
        return 0


@contextmanager
def ensureDir() -> tp.Generator:
    try:
        shutil.rmtree(Constants.NG_INFO_DIR_PATH)
    except OSError as e:
        if e.errno != 2:
            raise

    os.makedirs(Constants.NG_INFO_DIR_PATH)

    try:
        yield
    except:
        raise
    finally:
        shutil.rmtree(Constants.NG_INFO_DIR_PATH)


def getFileViaCmd(procArgs: tp.List[str], outputFileName: str, processingFunction: tp.Any = lambda x: x) -> None:
    print('Processing file ' + outputFileName + ': ', end='')

    try:
        proc = subprocess.Popen(procArgs, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        output, error = proc.communicate()

        if error:
            print('Error: ' + error.decode())
            with open(outputFileName + '_errors', 'wb') as ef:
                ef.write(error)

        with open(outputFileName, 'wb') as f:
            processedOutput = processingFunction(output)
            f.write(processedOutput)
    except Exception as e:
        print('Error: ' + str(e))

    print('Done')


def getFileViaURL(url: str, outputFileName: str, timeout=20) -> None:
    print('Processing file ' + outputFileName + ': ', end='')

    try:
        resp = requests.get(url, timeout=timeout)

        with open(outputFileName, 'wb') as f:
            f.write(resp.content)
    except Exception as e:
        try:
            with open(outputFileName + '_errors', 'w') as f_errors:
                f_errors.write(str(type(e)) + ': ' + str(e))
        except Exception as inner_e:
            print('Error: ' + str(inner_e) + ' while processing ' + str(e))

    print('Done')


def getFileViaCmdWildcard(procArgs: tp.List[str], wildcardPath: str, outputFileName: str,
                          processingFunction: tp.Any = lambda x: x) -> None:
    print('Processing file ' + outputFileName + ': ', end='')

    try:
        outputList = []
        errorList = []
        for path in glob.glob(wildcardPath):
            procArgs.append(path)
            proc = subprocess.Popen(procArgs, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            output, error = proc.communicate()
            outputList.append(output.decode())
            if error:
                errorList.append(error.decode())

        result = '\n'.join(outputList)
        errors = '\n'.join(errorList)

        if errors is not None and errors != '':
            print('Error: ' + errors)
            with open(outputFileName + '_errors', 'w') as ef:
                ef.write(errors)

        with open(outputFileName, 'w') as f:
            f.write(processingFunction(result))
    except Exception as e:
        print('Error: ' + str(e))

    print('Done')


def getAllCmdFiles():
    for cmd_dest in Constants.CMDS_AND_OUTPUT_DESTINATIONS:
        if len(cmd_dest) > 2:
            getFileViaCmd(cmd_dest[0], Constants.NG_INFO_DIR_PATH + cmd_dest[1], cmd_dest[2])
        else:
            getFileViaCmd(cmd_dest[0], Constants.NG_INFO_DIR_PATH + cmd_dest[1])
    
    ff_top_cmd = (['ff_top', '-n3', f'-P{get_dpdk_lcore_wcore_sum()}'], 'ipsec__ff_top_cores')
    getFileViaCmd(ff_top_cmd[0], Constants.NG_INFO_DIR_PATH + ff_top_cmd[1])

    for cmd_dest in Constants.CMDS_WITH_WILDCARDS:
        if len(cmd_dest) > 3:
            getFileViaCmdWildcard(cmd_dest[0], cmd_dest[1], Constants.NG_INFO_DIR_PATH + cmd_dest[2], cmd_dest[3])
        else:
            getFileViaCmdWildcard(cmd_dest[0], cmd_dest[1], Constants.NG_INFO_DIR_PATH + cmd_dest[2])

    for cmd_dest in Constants.CMDS_EXPIRATION_CHECK:
        no_config = not os.path.exists(Constants.CONFIG_CURRENT_CNF_FNAME)
        getFileViaCmd(cmd_dest[0] + (['--no-config'] if no_config else []), Constants.NG_INFO_DIR_PATH + cmd_dest[1])

def getFileCopies() -> None:
    for file_dest in Constants.COPIED_FILES:
        print('Processing file ' + file_dest[1] + ': ', end='')
        try:
            shutil.copy(file_dest[0], Constants.NG_INFO_DIR_PATH + file_dest[1])
            print('Done')
        except Exception as e:
            print('Error: ' + str(e))


def getHardwareData() -> None:
    res = ''
    print('Processing hardware data:')
    for obj in Constants.HARDWARE_PREFIXES:
        for aspect in Constants.HARDWARE_SUFFIXES:
            fpath = Constants.HARDWARE_PATH + obj + '_' + aspect
            print('\tReading ' + fpath + ': ', end='')
            if not os.path.isfile(fpath):
                print('Does not exist')
                continue
            res += obj + ' ' + aspect + ': '

            try:
                with open(fpath) as f:
                    res += f.read() + '\n'
                print('Done')
            except Exception as e:
                res += 'Error: ' + str(e) + '\n'
                print('Error: ' + str(e))

    with open(Constants.NG_INFO_DIR_PATH + Constants.HARDWARE_OUTPUT_FNAME, 'w') as f:
        f.write(res)
        print('Done')


def getDataCopies(arch: tarfile.TarFile) -> None:
    for i, dirPath in enumerate(Constants.LOG_COPIES):
        print('Processing directory ' + dirPath + ': ')
        try:
            # there might be a better way to one-line this, but i don't know it yet
            pathList = [y for x in os.walk(dirPath) for y in
                        (glob.glob(os.path.join(x[0], '*.log')) + glob.glob(os.path.join(x[0], '*.log.1')))]
        except Exception as e:
            print('\tFailed to get log file list: ' + str(e))
            continue

        resDirPath = os.path.split(dirPath)[1]

        for logPath in pathList:
            resFileName = '32_' + str(i) + '_' + os.path.split(logPath)[1]
            print('\tProcessing file ' + resFileName + ': ', end='')
            try:
                arcname = Constants.NG_INFO_ARCHNAME + '/' + resDirPath + '/' + resFileName
                arch.add(logPath, arcname=arcname)
                print('Done')
            except Exception as e:
                print('Error: ' + str(e))

        print('\tDone\n')

    for dirPath in [Constants.POST_UPDATE_VER_DIR, Constants.POST_UPDATE_LOG_DIR]:
        pathList = []
        print('Processing directory ' + dirPath + ' : ')
        try:
            pathList = glob.glob(dirPath + '*.txt')
        except Exception as e:
            print('\tFailed to get file list: ' + str(e))

        for logPath in pathList:
            resFileName = os.path.split(logPath)[1]
            print('\tProcessing file ' + resFileName + ': ', end='')
            try:
                arcname = Constants.NG_INFO_ARCHNAME + '/post-update/' + resFileName
                arch.add(logPath, arcname=arcname)
                print('Done')
            except Exception as e:
                print('Error: ' + str(e))

        print('\tDone\n')


def getStoresCertsContainers(userName: str, startNumber: int) -> None:
    print('Processing user ' + userName + ': ')
    try:
        storesList = [store.get('Name') for store in
                      certool.CertoolInteract.storeListStores(userName).get('StoragesList')]
        with open(Constants.NG_INFO_DIR_PATH + str(startNumber) + Constants.STORES_FNAME + userName, 'w') as fb:
            for storeName in storesList:
                fb.write(storeName + '\n')

        with open(Constants.NG_INFO_DIR_PATH + str(startNumber + 1) + Constants.CERTS_FNAME + userName, 'w') as f:
            for storeName in storesList:
                try:
                    certList = certool.CertoolInteract.certListCerts(userName, storeName).get('CertificatesList')
                    for cert in certList:
                        f.write(json.dumps(cert, indent=2, sort_keys=True) + '\n')
                except Exception as e:
                    print('\tFailed to enumerate storage ' + storeName + ': ' + str(e))

    except Exception as e:
        print('\tError: ' + str(e))

    try:
        contList = [cont.get('Name') for cont in
                    certool.CertoolInteract.contListContainers(userName).get('ContainersList')]
        with open(Constants.NG_INFO_DIR_PATH + str(startNumber + 2) + Constants.CONTAINERS_FNAME + userName, 'w') as fb:
            for contName in contList:
                fb.write(contName + '\n')

    except Exception as e:
        print('\tError: ' + str(e))


def getHumanReadableCerts() -> None:
    os.makedirs(Constants.HUMAN_READABLE_CERTIFICATES_DIR, exist_ok=True)

    with open(Constants.HUMAN_READABLE_CERTIFICATES_DIR + 'root_store_certs', 'w') as f:
        store_to_certs = {store: run_process([Constants.CERTMGR_PATH, '-list', '-cert', '-store', store])[1] for store in Constants.HUMAN_READABLE_ROOT_STORES}
        f.write('\n\n'.join(f'{store}:\n{certs}' for store, certs in store_to_certs.items() if certs))
    
    with open(Constants.HUMAN_READABLE_CERTIFICATES_DIR + 'root_store_crl', 'w') as f:
        store_to_crl = {store: run_process([Constants.CERTMGR_PATH, '-list', '-crl', '-store', store])[1] for store in Constants.HUMAN_READABLE_ROOT_STORES}
        f.write('\n\n'.join(f'{store}:\n{crl}' for store, crl in store_to_crl.items() if crl))

    provider_type_to_names = certool.CertoolInteract.provListProv(Constants.PKI_SUPERUSER)  # type: tp.Dict[int, tp.List[str]]
    with open(Constants.HUMAN_READABLE_CERTIFICATES_DIR + 'providers', 'w') as f:
        f.write('\n\n'.join('provider {}: \n\t{}'.format(provider_type, '\n\t'.join(provider_names))
                            for provider_type, provider_names in provider_type_to_names.items()))

    for user in Constants.PKI_USERS:
        with open(Constants.HUMAN_READABLE_CERTIFICATES_DIR + f'user_{user}_certs', 'w') as f:
            store_to_certs = {store: run_process(['sudo', '-u', user, Constants.CERTMGR_PATH, '-list', '-cert', '-store', store])[1] for store in Constants.HUMAN_READABLE_USER_STORES}
            f.write('\n\n'.join(f'{store}:\n{certs}' for store, certs in store_to_certs.items() if certs))

        with open(Constants.HUMAN_READABLE_CERTIFICATES_DIR + f'user_{user}_crl', 'w') as f:
            store_to_crl = {store: run_process(['sudo', '-u', user, Constants.CERTMGR_PATH, '-list', '-crl', '-store', store])[1] for store in Constants.HUMAN_READABLE_USER_STORES}
            f.write('\n\n'.join(f'{store}:\n{crl}' for store, crl in store_to_crl.items() if crl))

        containers_for_provider = []  # type: tp.List[str]

        for provider_type, provider_names in provider_type_to_names.items():
            for provider_name in provider_names:
                containers = run_process([
                    'sudo', '-u', user,
                    Constants.CSPTEST_PATH, '-keyset', '-enum_cont', '-verifycontext', '-fqcn',
                    '-provtype', str(provider_type),
                    '-provider', provider_name
                ])[1]
                if containers:
                    containers_for_provider.append(f'{provider_name} ({provider_type}):\n' + containers)
        
        with open(Constants.HUMAN_READABLE_CERTIFICATES_DIR + f'user_{user}_containers_by_provider', 'w') as f:
            f.write('\n\n'.join(containers_for_provider))

        getFileViaCmd(['sudo', '-u', user, Constants.CERTMGR_PATH, '-enum', "machine"], f'{Constants.HUMAN_READABLE_CERTIFICATES_DIR}user_{user}_machine_stores')
        getFileViaCmd(['sudo', '-u', user, Constants.CERTMGR_PATH, '-enum', "user"], f'{Constants.HUMAN_READABLE_CERTIFICATES_DIR}user_{user}_user_stores')

        try:
            stores_for_user = [storeData['Name'] for storeData in certool.CertoolInteract.storeListStores(user)['StoragesList']]  # type: tp.List[str]
        except KeyError as e:
            print(f'Error: unable to get stores for user {user}')
            return

        for store in stores_for_user:
            user_store = f'u{store}'
            getFileViaCmd(['sudo', '-u', user, Constants.CERTMGR_PATH, '-list', '-cert', '-store', user_store],
                          f'{Constants.HUMAN_READABLE_CERTIFICATES_DIR}user_{user}_store_{store}_certs')

            getFileViaCmd(['sudo', '-u', user, Constants.CERTMGR_PATH, '-list', '-crl', '-store', user_store],
                          f'{Constants.HUMAN_READABLE_CERTIFICATES_DIR}user_{user}_store_{store}_crl')


def makeTarName(arch_path: str) -> str:
    comp_arch_path = argValidation(arch_path)
    todayData = datetime.datetime.today()
    archName = comp_arch_path
    if archName is None or archName == "":
        archName = Constants.NG_INFO_ARCH_PREFIX

    archName += 'ng-info-' + str(todayData.year).zfill(4) + str(todayData.month).zfill(2) + str(todayData.day).zfill(2)
    archName += '-' + str(todayData.hour).zfill(2) + str(todayData.minute).zfill(2) + str(todayData.second).zfill(2)
    archName += '-' + socket.getfqdn() + '.tar.gz'

    return archName


def removeSecrets(obj: tp.Union[tp.Dict, tp.List], secretsList: tp.List) -> None:
    # a bit overkill as of yet, but makes sense for later, i guess
    if isinstance(obj, dict):
        for k, v in obj.items():
            if isinstance(v, dict):
                removeSecrets(v, secretsList)
            elif isinstance(v, list):
                removeSecrets(v, secretsList)
            else:
                for secret in secretsList:
                    if k == secret:
                        obj[k] = Constants.SECRET_REMOVAL_TAG
                        break
    elif isinstance(obj, list):
        for v in obj:
            removeSecrets(v, secretsList)
    else:
        return


def getConfigById(cnf_id: int, resName: str) -> None:
    print('\tGetting config with id ' + str(cnf_id) + ':')

    os.makedirs(resName, exist_ok=True)

    try:
        srcPath = Constants.NGCONFIG_DIR + str(cnf_id) + '/' + Constants.NGINX_CONF_SRC
        shutil.copy(srcPath, resName + os.path.split(srcPath)[1])
    except Exception as e:
        print('\t\tError while getting NGINX conf: ' + str(e))

    try:
        srcPath = Constants.NGCONFIG_DIR + str(cnf_id) + '/' + Constants.IP_WS_PROXY_CONF_SRC
        shutil.copy(srcPath, resName + os.path.split(srcPath)[1])
    except Exception as e:
        print('\t\tError while getting ng-ip-ws-proxy conf: ' + str(e))

    try:
        srcPath = Constants.NGCONFIG_DIR + str(cnf_id) + '/' + Constants.TNT_CONF_SRC
        with open(srcPath) as tntConfFile:
            tntConf = json.loads(tntConfFile.read())
            removeSecrets(tntConf, Constants.TNT_SECRETS)
            with open(resName + os.path.split(srcPath)[1], 'w') as outFile:
                outFile.write(json.dumps(tntConf, indent=2, sort_keys=True))
    except Exception as e:
        print('\t\tError while getting/processing tnt conf: ' + str(e))

    try:
        srcPath = Constants.NGCONFIG_DIR + str(cnf_id) + '/' + Constants.NG_CONF_SRC
        with open(srcPath) as ngConfFile:
            ngConf = json.loads(ngConfFile.read())
            removeSecrets(ngConf, Constants.NG_CONF_SECRETS)
            with open(resName + os.path.split(srcPath)[1], 'w') as outFile:
                outFile.write(json.dumps(ngConf, indent=2, sort_keys=True))
    except Exception as e:
        print('\t\tError while getting/processing main ng conf: ' + str(e))

    try:
        srcPath = Constants.NGCONFIG_DIR + str(cnf_id) + '/' + Constants.SWANCTL_CONF_SRC
        shutil.copy(srcPath, resName + os.path.split(srcPath)[1])
    except Exception as e:
        print('\t\tError while getting/processing swanctl conf: ' + str(e))

    try:
        srcPath = Constants.NGCONFIG_DIR + str(cnf_id) + '/' + Constants.FSTACK_CONF_SRC
        shutil.copy(srcPath, resName + os.path.split(srcPath)[1])
    except Exception as e:
        print('\t\tError while getting/processing fstack conf: ' + str(e))

    srcPath = Constants.SSL_CONFIG_DIR + str(cnf_id) + '/'
    for fType in Constants.SSL_CONF_TYPES:
        try:
            pathList = [y for x in os.walk(srcPath) for y in glob.glob(os.path.join(x[0], fType))]
        except Exception as e:
            print('\t\tError while getting path list for ' + fType + ' SSL files: ' + str(e))
            continue
        for fPath in pathList:
            try:
                shutil.copy(fPath, resName + os.path.split(fPath)[1])
            except Exception as e:
                print('\t\tError while getting file ' + fPath + ': ' + str(e))

    print('\t\tDone')


def getConfigs() -> None:
    print('Getting config files:')

    current_cnf_path = Constants.CONFIG_CURRENT_PATH
    if os.path.islink(current_cnf_path):
        current_cnf_id = os.path.basename(os.path.realpath(current_cnf_path))
        if not current_cnf_id.isdigit():
            print('\tWarning while getting current config: Real path is not pointing to an integer ('
                  + str(os.path.realpath(current_cnf_path)) + ')')
        else:
            resFileName = Constants.NG_INFO_DIR_PATH + '30_' + str(current_cnf_id) + '_config_current/'
            try:
                getConfigById(int(current_cnf_id), resFileName)
            except Exception as e:
                print('\tError while getting current config: ' + str(e))

    try:
        with open(Constants.NGCONFIG_DIR + 'next_id') as idFile:
            nextID = int(idFile.read().strip())
    except Exception as e:
        print('\tError while getting next ID: ' + str(e))
        return

    for ID in range(max(1, nextID - 3), nextID):
        resFileName = Constants.NG_INFO_DIR_PATH + '30_' + str(ID) + '_config/'
        try:
            getConfigById(ID, resFileName)
        except Exception as e:
            print('\tError while getting config with ID ' + str(ID) + ': ' + str(e))

    resFileName = Constants.NG_INFO_DIR_PATH + '31_' + str(nextID) + '_config_next/'
    try:
        getConfigById(nextID, resFileName)
    except Exception as e:
        print('\tError while getting config with ID ' + str(nextID) + ': ' + str(e))

    print('\tDone')


def getURLs():
    host, port = get_directory_service_addr_port()
    url = f"http://{host}:{port}/ng_stat"
    getFileViaURL(url, Constants.NG_INFO_DIR_PATH + Constants.NG_DIRECTORY_SERVICE_STAT)


def genResInfo(args: argparse.Namespace) -> str:
    with ensureDir():
        # tar name is generated before everything else, in case there will be more objects that require copying straight
        # to the archive because of big file sizes
        resultArchName = makeTarName(args.output)

        getAllCmdFiles()
        getHardwareData()
        getFileCopies()
        getStoresCertsContainers(Constants.PKI_SUPERUSER, 24)
        getStoresCertsContainers(Constants.PKI_OWNER, 27)
        getHumanReadableCerts()
        getConfigs()
        getURLs()
        with tarfile.open(resultArchName, 'w:gz') as arch:
            arch.add(Constants.NG_INFO_DIR_PATH, Constants.NG_INFO_ARCHNAME)
            getDataCopies(arch)

        return resultArchName


def argValidation(arch_path: str) -> str:
    try:
        if arch_path[0] != '/':
            arch_path = '/' + arch_path

        if arch_path[-1] != '/':
            arch_path = arch_path + '/'
    except IndexError:
        return ""

    return arch_path


@contextmanager
def disableStdout() -> tp.Generator:
    with open(os.devnull, "w") as devnull:
        old_stdout = sys.stdout
        sys.stdout = devnull
        try:
            yield
        finally:
            sys.stdout = old_stdout


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument("-j", "--json", action="store_true", default=False, help="Short output.")
    parser.add_argument("-o", "--output", action="store", type=str, default='/root/',
                        help="Directory where the resulting archive is stored.")

    args = parser.parse_args(sys.argv[1:])

    try:
        if os.getuid() != 0:
            print('Sorry, root privileges required.')
            sys.exit(Constants.RESULT_PROCESS_ERROR)

        if args.json:
            reply = {}
            with disableStdout():
                resultArchName = genResInfo(args)
            reply["Result"] = resultArchName

            print(json.dumps(reply))

        else:
            resultArchName = genResInfo(args)

            print('Resulting archive is ' + resultArchName)

    except Exception as e:
        print('Error: ' + str(e))
        sys.exit(Constants.RESULT_PROCESS_ERROR)

    sys.exit(Constants.RESULT_OK)
