#!/usr/bin/env python3

import os
import sys
import argparse
import json
import shutil

import typing as tp

from jinja2 import Environment, FileSystemLoader, select_autoescape  # type: ignore

from ngate_common import Constants
from ngate_common import run_process
from ngate_common import CertConfigManager, is_mc
from certool_interact import certool

HSM_CHANNEL = ''
HSM_USER_I = ''
HSM_CONFIG_CMD = f'/opt/cprocsp/sbin/{Constants.ARCH_NAME}/cpconfig'
HSM_CONFIG_INI_SECTION = '\\cryptography\\Defaults\\Provider\\'
HSM_PKI_OWNER = 'stunnel'

HSM_SERVICES = [
    'systemctl stop stunnel',
    'systemctl start stunnel',
    'systemctl restart stunnel@ng_remote_hsm',
    'systemctl status stunnel@ng_remote_hsm',
]

DEPEND_SERVICES = [
    'systemctl restart ng-nginx',
]
if is_mc():
    DEPEND_SERVICES.append('systemctl restart uwsgi')


class IllegalArgumentError(ValueError):
    pass


def run_cmd(cmd):
    retcode, proc_data = run_process(cmd)
    if retcode:
        raise RuntimeError('Error during execution of ' + ' '.join(cmd) + ':\n' + proc_data)


class CspProvRegistrar:
    register: tp.Dict[str, tp.Dict[str, tp.Union[int, str]]] = {}

    def __init__(self):
        # @todo Remove hardcooded value!
        with open('/opt/ngate/ng-cprocsp-hsm-pack/csp-provider-mapping.json', 'r') as f_in:
            reg_tmp = json.load(f_in)
            self.__make_register(reg_tmp)

    def __make_register(self, registry_in: tp.Dict[str, tp.Dict[str, tp.Union[int, str]]]) -> None:
        res = {}
        for key in registry_in.keys():
            prov_info_entry = registry_in[key]
            new_prov_info_entry = {}
            for entry_key in prov_info_entry.keys():
                val = prov_info_entry[entry_key]
                if isinstance(val, str):
                    val = self.__replace_meta(val)
                new_entry_key = self.__replace_meta(entry_key)
                new_prov_info_entry[new_entry_key] = val

            new_key = self.__replace_meta(key)
            res[new_key] = new_prov_info_entry

        self.register = res

    @staticmethod
    def __replace_meta(s: str):
        s = s.replace('$ARCH$', Constants.ARCH_NAME)
        s = s.replace('$CHANNEL$', HSM_CHANNEL)
        s = s.replace('$NUM$', HSM_USER_I)
        return s

    def register_provs(self):
        rk = list(self.register.keys())
        rk.sort()
        for key in rk:
            prov_info_entry = self.register[key]
            for entry_key in prov_info_entry.keys():
                cmd = [HSM_CONFIG_CMD, '-ini', HSM_CONFIG_INI_SECTION + key]
                val = prov_info_entry[entry_key]
                if isinstance(val, str):
                    cmd.extend(['-add', 'string', entry_key, val])
                elif isinstance(val, int):
                    cmd.extend(['-add', 'long', entry_key, str(val)])
                else:
                    raise IllegalArgumentError('Illegal value ' + str(val) + ' of type ' + type(val).__name__)

                run_cmd(cmd)


class StunnelConfigGenerator:
    template = None

    def __init__(self):
        # @todo Remove hardcooded value!
        env = Environment(loader=FileSystemLoader("/opt/ngate/templates/"),
                          autoescape=select_autoescape(),
                          extensions=[
                              'jinja2.ext.loopcontrols',  # add 'continue' tag
                          ],
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                          )
        # @todo Remove hardcooded value!
        self.template = env.get_template("ng_remote_hsm.conf")

    def generate(self, hsm_ip, hsm_port, hsm_cont_pin):
        try:
            return self.template.render(generator=self,
                                        channel=HSM_CHANNEL,
                                        user_i=HSM_USER_I,
                                        hsm_ip=hsm_ip,
                                        hsm_port=hsm_port,
                                        pin=hsm_cont_pin
                                        )
        except Exception as e:
            print('Error when generating stunnel config: ', type(e).__name__ + ': ' + repr(e))
            raise e


class HsmContainer:
    force_override = False

    def __init__(self, force_override):
        self.force_override = force_override

    @staticmethod
    def __sanity_check(path) -> None:
        if not os.path.exists(path):
            raise IllegalArgumentError('Path to key container does not exist!')
        if not os.path.isdir(path):
            raise IllegalArgumentError('Path to key container must be a directory!')

        for dirpath, dirnames, filenames in os.walk(path):
            if dirnames:
                raise IllegalArgumentError('Key container directory must not contain subdirectories!')
            if not all(fname.endswith('.key') for fname in filenames):
                raise IllegalArgumentError('Key container must contain only .key files!')

    @staticmethod
    def __recursive_chown(path, owner, group) -> None:
        for dirpath, dirnames, filenames in os.walk(path):
            shutil.chown(dirpath, owner, group)
            for dname in dirnames:
                shutil.chown(os.path.join(dirpath, dname), owner, group)
            for filename in filenames:
                shutil.chown(os.path.join(dirpath, filename), owner, group)

    @staticmethod
    def __recursive_chmod(path, dir_mode, file_mode) -> None:
        for dirpath, dirnames, filenames in os.walk(path):
            os.chmod(dirpath, dir_mode)
            for dname in dirnames:
                os.chmod(os.path.join(dirpath, dname), dir_mode)
            for filename in filenames:
                os.chmod(os.path.join(dirpath, filename), file_mode)

    def __del_residuals(self) -> None:
        if not self.force_override:
            return
        print('Deleting previous containers...')
        hit_list = certool.CertoolInteract.contListContainers(HSM_PKI_OWNER)
        for cont in hit_list['ContainersList']:
            print('Deleting ', cont['Name'], ' ...')
            certool.CertoolInteract.contDeleteContainer(HSM_PKI_OWNER, cont['Name'])

    def install(self, key_container_path: str) -> None:
        self.__sanity_check(key_container_path)
        os.makedirs(f'/var/opt/cprocsp/keys/{HSM_PKI_OWNER}/', mode=0o700, exist_ok=True)
        if key_container_path.endswith('/'):
            key_container_path = key_container_path[:-1]
        pp = os.path.split(key_container_path)
        src_path = '/'.join(pp)
        dst_path = f'/var/opt/cprocsp/keys/{HSM_PKI_OWNER}/' + pp[-1]
        if not self.force_override and os.path.exists(dst_path):
            raise IllegalArgumentError('HSM access container with the same name already exists!')
        if self.force_override:
            self.__del_residuals()
        print('Installing container...')
        shutil.copytree(src_path, dst_path, dirs_exist_ok=self.force_override)
        self.__recursive_chown(f'/var/opt/cprocsp/keys/{HSM_PKI_OWNER}/', HSM_PKI_OWNER, HSM_PKI_OWNER)
        self.__recursive_chmod(f'/var/opt/cprocsp/keys/{HSM_PKI_OWNER}/', 0o700, 0o600)

    def check(self, key_container_pin) -> None:
        pk_check = f"sudo -u {{user}} /opt/cprocsp/bin/{Constants.ARCH_NAME}/csptestf -keyset -silent -check -container {{container}}"
        cmd_str = pk_check.format(user=HSM_PKI_OWNER, container=self.__get_fqcn())
        if key_container_pin:
            cmd_str += ' -password ' + key_container_pin
        #        print(cmd_str)
        cmd = cmd_str.split(' ')
        run_cmd(cmd)

    def __get_fqcn(self) -> str:
        # @todo Remove hardcoded value!
        cont_list = certool.CertoolInteract.contListContainers(user=HSM_PKI_OWNER)['ContainersList']
        if not cont_list or len(cont_list) > 1:
            raise RuntimeError('There is something wrong...')
        return cont_list[0]['Name']

    def __get_cert_serial(self, fname):
        serial = None
        parsed_cert = certool.CertoolInteract.certParseCert(HSM_PKI_OWNER, fname)
        serial = parsed_cert['Certificate']['Serial']
        if not isinstance(serial, str):
            raise RuntimeError("Wrong serial type (str expected): " + str(type(serial)))
        return serial

    def install_certs(self) -> None:
        os.makedirs('/tmp/hsmcert/', exist_ok=True)
        self.__recursive_chown('/tmp/hsmcert/', HSM_PKI_OWNER, HSM_PKI_OWNER)
        cmd_l = f"sudo -u {HSM_PKI_OWNER} /opt/cprocsp/bin/{Constants.ARCH_NAME}/csptestf -keys -cont {{container}} -saveext /tmp/hsmcert/HSMroot.cer"
        cmd_str = cmd_l.format(container=self.__get_fqcn())
        cmd = cmd_str.split(' ')
        run_cmd(cmd)

        self.__recursive_chown('/tmp/hsmcert/', Constants.PKI_OWNER, Constants.PKI_OWNER)
        cmd_str = f"/opt/cprocsp/bin/{Constants.ARCH_NAME}/certmgr -inst -store mroot -file /tmp/hsmcert/HSMroot.cer"
        cmd = cmd_str.split(' ')
        run_cmd(cmd)

        # Add HSM root cert to ng-certcfg config
        CertConfigManager.get_config().hsmRootCertSN = self.__get_cert_serial(
            '/tmp/hsmcert/HSMroot.cer')  # type: ignore
        CertConfigManager.save()  # type: ignore

        cmd_l = f"sudo -u {HSM_PKI_OWNER} /opt/cprocsp/bin/{Constants.ARCH_NAME}/certmgr -inst -cont {{container}}"
        cmd_str = cmd_l.format(container=self.__get_fqcn())
        cmd = cmd_str.split(' ')
        run_cmd(cmd)

        os.makedirs('/etc/opt/ngate/hsm-certs/', exist_ok=True)
        self.__recursive_chown('/etc/opt/ngate/hsm-certs/', HSM_PKI_OWNER, HSM_PKI_OWNER)
        cmd_l = f"sudo -u {HSM_PKI_OWNER} /opt/cprocsp/bin/{Constants.ARCH_NAME}/certmgr -exp -cont {{container}} -dest /etc/opt/ngate/hsm-certs/HSMuser.cer"
        cmd_str = cmd_l.format(container=self.__get_fqcn())
        cmd = cmd_str.split(' ')
        run_cmd(cmd)


def enable_services():
    for srv in HSM_SERVICES:
        cmd = srv.split(' ')
        run_cmd(cmd)
    for srv in DEPEND_SERVICES:
        cmd = srv.split(' ')
        run_cmd(cmd)


if __name__ == '__main__':

    try:
        if os.getuid() != 0:
            print('Sorry, root privileges required.')
            sys.exit(7)

        parser = argparse.ArgumentParser(prog='ng-init-hsm', description='NGate HSM registrar')
        exclusive_group = parser.add_mutually_exclusive_group(required=True)
        reg_action = exclusive_group.add_argument('--register-prov-only', '-r', action='store_true',
                                                  help='Only register HSM providers in CSP and exit', required=False,
                                                  default=False)

        norm_args_group = exclusive_group.add_argument_group(title='Normal operations')
        exclusive_group.add_argument('--ip-address', '-i', dest='hsm_ip', help='HSM IP address', required=False)

        parser.add_argument('--key-container-path', '-k', dest='key_container_path',
                            help='Path to HSM access key container directory', required=False)

        parser.add_argument('--port', '-p', dest='hsm_port', help='HSM port', default=1501)
        parser.add_argument('--pin', dest='key_container_pin', help='HSM access key container pin', default="")
        parser.add_argument('--force-override', '-f', action="store_true",
                            help='Override and delete exiting HSM access containers', default=False)
        parser.add_argument('--verbose', '-v', action="store_true",
                            help='Produce extra verbose debug log', default=False)

        norm_args_group.add_argument_group(reg_action)  # this is the magic/hack
        args = parser.parse_args()

        if args.verbose:
            certool.log_to_console = True

        if not args.register_prov_only:
            if not args.key_container_path:
                print('Error: --key-container-path/-k is required', file=sys.stderr)
                exit(3)

            # Read and check ng-certcfg config file
            CertConfigManager.get_config()

            hsmc = HsmContainer(args.force_override)
            print('Processing HSM access container...')
            hsmc.install(args.key_container_path)

            print('Checking HSM access container...')
            hsmc.check(args.key_container_pin)

            print('Installing HSM access certificate...')
            hsmc.install_certs()

            print('Generating configs...')
            gen = StunnelConfigGenerator()
            stunnel_hsm_conf = gen.generate(args.hsm_ip, args.hsm_port, args.key_container_pin)

            # print(stunnel_hsm_conf)
            with open('/etc/opt/ngate/stunnel/thread/ng_remote_hsm.conf', 'w') as f_stc:
                f_stc.write(stunnel_hsm_conf)

        print('Registering providers...')
        reg = CspProvRegistrar()
        reg.register_provs()

        if not args.register_prov_only:
            print('Enabling HSM services...')
            enable_services()

        print('Done.')
    except Exception as e:
        print('Error while executing:\n', type(e).__name__ + ': ' + str(e))
        sys.exit(3)

    sys.exit(0)
