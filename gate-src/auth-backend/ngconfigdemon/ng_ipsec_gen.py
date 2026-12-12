import json
import os
import re

import typing as tp

from ngconfigdemon import ng_generator
from ngate_common import ng_log,\
    IPSecCommunityAuthType, IPSecCommunity, IPSecGateway, IPSecPolicy, IPSecDHGroupTransform, Constants
from ngconfigbase.dpdk import get_devices_dict
from jinja2 import Environment, FileSystemLoader, select_autoescape


class IPSecConfigGenerator(ng_generator.ng_generator):
    secrets_counter = 0

    def __init__(self, *args, **kwargs):
        cnfID = kwargs.pop('cnfID')
        super().__init__(*args, **kwargs)
        self.cnfID = cnfID

    def genPSKConfig(self):
        '''
        generate the PSK file
        '''
        env = Environment(loader=FileSystemLoader(Constants.CONFIG_IPSEC_TEMPLATES_PATH),
                          autoescape=select_autoescape(),
                          extensions=[
                              'jinja2.ext.loopcontrols',  # add 'continue' tag
                          ],
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                         )
        template = env.get_template(Constants.CONFIG_IPSEC_PSK_TEMPLATE_NAME)
        try:
            return template.render(options=self.cnfMgr.serverCnf.cluster.ipsecOptions, config=self.cnfMgr.serverCnf)
        except Exception as e:
            ng_log.logInfo(Constants.PKI_OWNER, 'Generating IPsec setkey config', type(e).__name__ + ': ' + str(e))
            raise e

    def genSwanctlConfig(self):
        env = Environment(loader=FileSystemLoader(Constants.CONFIG_IPSEC_TEMPLATES_PATH),
                          autoescape=select_autoescape(),
                          extensions=[
                              'jinja2.ext.loopcontrols',  # add 'continue' tag
                          ],
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                          )
        template = env.get_template('swanctl.conf')
        try:
            return template.render(options=self.cnfMgr.serverCnf.cluster.ipsecOptions,
                                   config=self.cnfMgr.serverCnf,
                                   psk_path=Constants.CONFIG_IPSEC_PSK_FILE_PATH_CURRENT,
                                   IPSecCommunityAuthType=IPSecCommunityAuthType(),
                                   generator=self
                                  )
        except Exception as e:
            ng_log.logInfo(Constants.PKI_OWNER, 'Generating IPsec swanctl config', type(e).__name__ + ': ' + str(e))
            raise e

    def other_identifiers_str(self, community: IPSecCommunity) -> str:
        return ', '.join('"{}"'.format(gateway.identifier) for gateway in community.gateways)

    def my_identifier_str(self, gateway: IPSecGateway, community: IPSecCommunity) -> str:
        if community.authType == IPSecCommunityAuthType.Certificate:
            return gateway.certificate['subjectDN']
        else:
            return gateway.identifier

    def proposals_str(self, community: IPSecCommunity) -> str:
        cipherSuite = community.cipherSuite
        return cipherSuite.keyEncryptionAlgorithm + "-" + cipherSuite.hashAlgorithm + "-" + cipherSuite.dhGroupTransform_str

    def esp_proposals_str(self, community: IPSecCommunity) -> str:
        result = community.cipherSuite.espEncryptionAlgorithm
        if community.cipherSuite.pfsTransform != IPSecDHGroupTransform.No:
            result += '-' + community.cipherSuite.pfsTransform_str
        return result

    def gateways_str(self, community: IPSecCommunity) -> str:
        return ', '.join(gateway.address for gateway in community.gateways)

    def secrets_id_str(self):
        self.secrets_counter += 1
        return "ike_" + str(self.secrets_counter)

    def secrets_psk_str(self, gateway: IPSecGateway):
        return '"' + gateway.psk.key.lstrip("b\'").rstrip("\'") + '"'  # type: ignore

    def traffic_selectors_str(self, side: tp.List[str], policy: IPSecPolicy):
        result = []

        if policy.portFrom is None:
            result.extend(self._traffic_selectors_for_port(side, policy.upperSpec, ''))
        elif policy.portTo is None:
            result.extend(self._traffic_selectors_for_port(side, policy.upperSpec, str(policy.portFrom)))
        else:
            for port in range(policy.portFrom, policy.portTo):
                result.extend(self._traffic_selectors_for_port(side, policy.upperSpec, str(port)))

        return ','.join(result)

    def _traffic_selectors_for_port(self, side, protocols, port):
        result = []
        for selector in side:
            for protocol in protocols:
                suffix = ''
                if protocol or port:
                    if protocol and port:
                        suffix = f'{protocol}/{port}'
                    else:
                        suffix = protocol or port
                    suffix = f'[{suffix}]'

                result.append(f'{selector}{suffix}')

        return result

    def port_list_str(self, interfaces):
        return ','.join(str(i) for i in range(0, len(interfaces)))

    def psk_file_name(self, gateway: IPSecGateway) -> str:
        keyid = gateway.psk.id  # type: ignore
        return f"{gateway.address}_{keyid}"

    def genFStackConfig(self):
        env = Environment(loader=FileSystemLoader(Constants.CONFIG_IPSEC_TEMPLATES_PATH),
                          autoescape=select_autoescape(),
                          extensions=[
                              'jinja2.ext.loopcontrols',  # add 'continue' tag
                          ],
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                          )
        template = env.get_template('charon-fstack.conf')

        if not os.path.isfile(Constants.NG_IPSEC_INTERFACES_FNAME):
            ng_log.logWarning(Constants.PKI_OWNER, 'Generating IPsec fstack config', 'No IPsec interfaces configuration file')
            return None
        with open(Constants.NG_IPSEC_INTERFACES_FNAME, 'r') as f:
            dpdk_device_settings = json.loads(f.read())

        if not dpdk_device_settings:
            # Skip ipsec configuration when there are no ipsec interfaces
            ng_log.logWarning(Constants.PKI_OWNER, 'Generating IPsec fstack config', 'No IPsec interfaces')
            return None

        all_devices = get_devices_dict()
        dpdk_device_settings = [dpdk_device_settings[key] for key in sorted(dpdk_device_settings) if key in all_devices]

        return template.render(
            generator=self,
            interfaces=dpdk_device_settings,
            worker_cores=self.cnfMgr.serverCnf.cluster.dpdkCores,
            scheduler_cores=self.cnfMgr.serverCnf.cluster.dpdkSchedulerCores,
            energySaving=self.cnfMgr.serverCnf.cluster.dpdkEnergySaving,
            Constants=Constants
        )

    def makePSKFiles(self):
        id_to_key = {}
        pskTransferContainerName = Constants.PKI_PSK_TRANSFER_CONTAINER
        for ipsecOptions in self.cnfMgr.serverCnf.cluster.ipsecOptions:
            if ipsecOptions.gatewaySettings.psk:
                key = self.psk_file_name(ipsecOptions.gatewaySettings)
                if key not in id_to_key:
                    id_to_key[key] = ipsecOptions.gatewaySettings.psk.decrypt(Constants.PKI_SUPERUSER, pskTransferContainerName)

            for community in ipsecOptions.communities:
                for gateway in community.gateways:
                    if not gateway.psk:
                        continue
                    key = self.psk_file_name(gateway)
                    if key not in id_to_key:
                        id_to_key[key] = gateway.psk.decrypt(Constants.PKI_SUPERUSER, pskTransferContainerName)
        
        if not os.path.exists(Constants.PSK_FILE_DIRECTORY):
                os.mkdir(Constants.PSK_FILE_DIRECTORY, Constants.CONFIG_CREATE_MODE)

        for filename, filecontents in id_to_key.items():
            with open(Constants.PSK_FILE_DIRECTORY + filename, 'w') as f:
                f.write(filecontents)

    def getCoremask(self, core_number, offset):
        maskInteger = (2 ** core_number - 1) << offset
        return f'{maskInteger:x}'

    def interfaceJumboFramesStr(self, interface: tp.Dict[str, tp.Any]):
        return '1' if interface.get('mtu', Constants.DEFAULT_MTU) > Constants.JUMBO_FRAMES_CUTOFF_MTU else '0'

    def get_safe_identifier_string(self, gateway):
        return re.sub(r'[\.\,:\{\}="#\n\t ]', '-', gateway.identifier)

if __name__ == "__main__":
    lala = IPSecConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME, cnfID=0)
    with open('/tmp/swanctl.conf', 'w') as f:
        f.write(lala.genSwanctlConfig())
