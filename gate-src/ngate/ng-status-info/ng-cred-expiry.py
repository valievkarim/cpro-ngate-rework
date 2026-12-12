#!/usr/bin/env python3

import argparse
import calendar
import json
import os
import re
import subprocess
import sys
import typing as tp
from datetime import datetime

from constants import StatusInfoConstants as Constants
from ngate_common import ConfigurationManager, authType, HTTPPortal, StreamPortal, resourceType, PortalBase, \
    ResourceBase, is_mc, is_node, CertConfigManager
from certool_interact import certool

global config_path


class Cred(dict):

    ST_OK, ST_EXPIRED, ST_UNDETERMINED, ST_UNKNOWN, ST_NO_CHECK, ST_DAMAGED = range(6)

    owner_user = None  # type: str
    name = None  # type: str
    cert_serial = None  # type: str
    container = None  # type: str
    cert_expiry = None  # type: datetime
    cert_status = None  # type: int
    pk_expiry = None  # type: datetime
    pk_status = None  # type: int
    prov_type = None  # type: int
    prov_name = None  # type: str

    def __init__(self, cred: tp.Dict, owner_user: str = Constants.PKI_OWNER) -> None:
        dict.__init__(self,
                      owner_user=owner_user,
                      name=cred['name'],
                      cert_serial=cred['serial'],
                      container=None,
                      cert_expiry=None,
                      cert_status=self.ST_UNDETERMINED,
                      pk_expiry=None,
                      pk_status=self.ST_UNDETERMINED,
                      prov_type=cred.get('prov_type'),
                      prov_name=cred.get('prov_name', ''),
                      )
        self.__dict__ = self

    def get_key_algo(self) -> str:
        return certool.CertoolInteract.getKeyExpiration(self.owner_user, self.container).get('PrivateKeyAlgorithm', '')


def datetime_converter(o: tp.Union[datetime, tp.Any]) -> tp.Optional[str]:
    if isinstance(o, datetime):
        return o.__str__()
    return None


class CredCollector:
    cnfMgr = None  # type: ConfigurationManager
    res = {} # type: tp.Dict

    def __init__(self, parse_config: bool, config_file: str) -> None:
        if parse_config and is_node():
            self.cnfMgr = ConfigurationManager(config_file)
            self.cnfMgr.parseConfigFile()

    def _get_site_description(self, site: PortalBase) -> str:
        if site.isHTTPPortal():
            return site.serverName + ':' + str(site.listenPort) + ' (' + site.name + ')'
        # else - Stream portal
        return (site.serverName or '') + ':' + str(site.listenPort) + ' (' + site.name + ')'

    def _get_res_description(self, resource: ResourceBase) -> str:
        if resource.resourceType == resourceType.Stream:
            return "Stream " + resource.name + ' (' + resource.hostname + ')'  # type: ignore
        return resource.name + ' (' + resource.remoteURI + ')'  # type: ignore

    def _get_cred_data(self, cred: tp.Dict) -> Cred:
        return Cred(cred)

    def isCSPKey(self, cred: tp.Dict) -> bool:
        if cred['privateKeyType'] == 1:
            return True
        return False

    def __get_service_keys(self) -> None:
        for container in Constants.PKI_SERVICE_KEYS_USERS:
            fake_cred = {
                'serial': container,
                'name': 'NGate Service Key'
            }

            owner_user = Constants.PKI_SERVICE_KEYS_USERS[container]
            cred_data = self._get_cred_data(fake_cred)
            stored_data = {
                'owner_desc': 'NGate Service Key - ' + container + ' (' + owner_user + ')',
                'type': 'Service Key'
            }

            cred_data.owner_user = owner_user
            cred_data.container = Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(container)
            cred_data.cert_status = Cred.ST_NO_CHECK

            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        # root's sync key
        fake_cred = {
            'serial': Constants.PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX + '_' + Constants.PKI_SUPERUSER,
            'name': 'NGate Service Key'
        }

        cred_data = self._get_cred_data(fake_cred)
        stored_data = {
            'owner_desc': 'NGate Service Key - ' + Constants.PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX +
                          ' (' + Constants.PKI_SUPERUSER + ')',
            'type': 'Service Key'
        }

        cred_data.owner_user = Constants.PKI_SUPERUSER
        cred_data.container = Constants.PKI_LONG_TIME_SYNC_CONTAINER
        cred_data.cert_status = Cred.ST_NO_CHECK

        self.res[cred_data.cert_serial] = {
            'cred': cred_data,
            'owners': [stored_data]
        }


    def __get_ipsec_creds(self) -> None:
        for ipsec_gateway in self.cnfMgr.serverCnf.cluster.ipsecOptions:
            if ipsec_gateway.gatewaySettings.certificate is not None:

                ipsec_cred = {
                    'name': 'IPsec Auth Cert',
                    'serial': ipsec_gateway.gatewaySettings.certificate.get('serial'),
                    'prov_type': ipsec_gateway.gatewaySettings.certificate.get('ProviderType'),
                    'prov_name': ipsec_gateway.gatewaySettings.certificate.get('ProviderName'),
               }

                cred_data = Cred(ipsec_cred, Constants.PKI_SUPERUSER)
                cred_data.container = ipsec_gateway.gatewaySettings.certificate.get('container')
                owner_user = Constants.PKI_SUPERUSER

                stored_data = {
                    'owner_desc': 'IPsec Gateway ' + ipsec_gateway.gatewaySettings.certificate.get('name', '<unknown>') + ' (' + owner_user + ')',
                    'type': 'IPsec Auth Cert'
                }
                if cred_data.cert_serial not in self.res:
                    self.res[cred_data.cert_serial] = {
                        'cred': cred_data,
                        'owners': [stored_data]
                    }
                else:
                    self.res[cred_data.cert_serial]['owners'].append(stored_data)

    def __get_tls_creds(self) -> None:
        for site in self.cnfMgr.serverCnf.sites:
            if site.ng_auth_type == authType.PLAINTEXT:
                continue
            for cred in site.ServerCredentials:
                if not self.isCSPKey(cred):
                    continue

                cred_data = self._get_cred_data(cred)
                cred_data['prov_type'] = cred.get('ProviderType')
                cred_data['prov_name'] = cred.get('ProviderName')

                stored_data = {
                    'owner_desc': self._get_site_description(site),
                    'type': 'HTTP Portal' if site.isHTTPPortal() else 'Stream Portal'
                }

                if cred_data.cert_serial not in self.res:
                    self.res[cred_data.cert_serial] = {
                        'cred': cred_data,
                        'owners': [stored_data]
                    }
                else:
                    self.res[cred_data.cert_serial]['owners'].append(stored_data)

            remote_res = []  # tp.List['RemoteResource']

            if isinstance(site, HTTPPortal):
                remote_res = site.remoteResources
            elif isinstance(site, StreamPortal):
                if site.upstream:
                    remote_res = [site.upstream]

            for resource in remote_res:
                if resource.useHTTPS not in [2, 4] or not resource.Credentials:
                    continue

                if not self.isCSPKey(resource.Credentials):
                    continue

                cred_data = self._get_cred_data(resource.Credentials)
                cred_data['prov_type'] = resource.Credentials.get('ProviderType')
                cred_data['prov_name'] = resource.Credentials.get('ProviderName')

                stored_data = {
                    'owner_desc': self._get_res_description(resource),
                    'type': 'Stream Resource' if resource.resourceType == resourceType.Stream else 'Resource'
                }

                if cred_data.cert_serial not in self.res:
                    self.res[cred_data.cert_serial] = {
                        'cred': cred_data,
                        'owners': [stored_data]
                    }
                else:
                    self.res[cred_data.cert_serial]['owners'].append(stored_data)


    def __get_infra_creds(self) -> None:
        certCfgCnf = CertConfigManager.get_config()
        caMode = certCfgCnf.caMode

        # ===================================================
        if certCfgCnf.mcRootCertSN is not None:
            infra_cred = {
                'serial': certCfgCnf.mcRootCertSN,
                'name': 'NGate MC ROOT Cert'
            }

            cred_data = self._get_cred_data(infra_cred)
            cred_data.container = Constants.PKI_MC_CA_CONTAINER
            owner_user = Constants.PKI_OWNER

            stored_data = {
                'owner_desc': 'NGate MC ROOT Cert - ' + cred_data.container + ' (' + owner_user + ')',
                'type': 'Infrastructure Key'
            }
            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        # ===================================================
        if certCfgCnf.hsmRootCertSN is not None:
            infra_cred = {
                'serial': certCfgCnf.hsmRootCertSN,
                'name': 'NGate HSM ROOT Cert'
            }

            cred_data = self._get_cred_data(infra_cred)
            cred_data.pk_status = Cred.ST_NO_CHECK
            cred_data.owner_user = Constants.PKI_HSM_OWNER

            stored_data = {
                'owner_desc': 'NGate HSM ROOT Cert - (' + cred_data.owner_user + ')',
                'type': 'Infrastructure Key'
            }
            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        # ===================================================
        if certCfgCnf.mcServerCertSN is not None:
            infra_cred = {
                'serial': certCfgCnf.mcServerCertSN,
                'name': 'NGate MC Server Cert'
            }

            cred_data = self._get_cred_data(infra_cred)
            cred_data.container = Constants.PKI_MC_SERVER_CONTAINER
            owner_user = Constants.PKI_OWNER

            stored_data = {
                'owner_desc': 'NGate MC Server Cert - ' + cred_data.container + ' (' + owner_user + ')',
                'type': 'Infrastructure Key'
            }
            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        # ===================================================
        if certCfgCnf.mcServiceCertSN is not None:
            infra_cred = {
                'serial': certCfgCnf.mcServiceCertSN,
                'name': 'NGate MC Service Cert'
            }

            cred_data = self._get_cred_data(infra_cred)
            cred_data.container = Constants.PKI_MC_SERVICE_CONTAINER
            owner_user = Constants.PKI_OWNER

            stored_data = {
                'owner_desc': 'NGate MC Service Cert - ' + cred_data.container + ' (' + owner_user + ')',
                'type': 'Infrastructure Key'
            }
            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        # ===================================================
        if certCfgCnf.NodeMgmCertSN is not None:
            infra_cred = {
                'serial': certCfgCnf.NodeMgmCertSN,
                'name': 'NGate Node Server Cert'
            }

            cred_data = self._get_cred_data(infra_cred)
            cred_data.container = Constants.PKI_NODE_CONTAINER
            owner_user = Constants.PKI_OWNER

            stored_data = {
                'owner_desc': 'NGate Node Server Cert - ' + cred_data.container + ' (' + owner_user + ')',
                'type': 'Infrastructure Key'
            }
            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        # ===================================================
        if certCfgCnf.AdminCertSN is not None:
            infra_cred = {
                'serial': certCfgCnf.AdminCertSN,
                'name': 'NGate Admin Cert'
            }

            cred_data = self._get_cred_data(infra_cred)
            cred_data.container = Constants.PKI_MC_ADMIN_CONTAINER
            owner_user = Constants.PKI_OWNER

            stored_data = {
                'owner_desc': 'NGate Admin Cert - ' + cred_data.container + ' (' + owner_user + ')',
                'type': 'Infrastructure Key'
            }
            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        # ===================================================
        if certCfgCnf.APICertSN is not None:
            infra_cred = {
                'serial': certCfgCnf.APICertSN,
                'name': 'NGate API Service Cert'
            }

            cred_data = self._get_cred_data(infra_cred)
            cred_data.container = Constants.PKI_API_SERVICE_CONTAINER
            owner_user = Constants.PKI_OWNER

            stored_data = {
                'owner_desc': 'NGate API Service Cert - ' + cred_data.container + ' (' + owner_user + ')',
                'type': 'Infrastructure Key'
            }
            self.res[cred_data.cert_serial] = {
                'cred': cred_data,
                'owners': [stored_data]
            }

        if caMode is None or caMode == Constants.INTERNAL_CA_MODE:
            if certCfgCnf.mcRootCertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.mcRootCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.mcServerCertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.mcServerCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.mcServerCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.mcServiceCertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.mcServiceCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.mcServiceCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.NodeMgmCertSN in self.res:
                if not is_node():
                    self.res[certCfgCnf.NodeMgmCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.NodeMgmCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.AdminCertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.AdminCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.AdminCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.APICertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.APICertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.APICertSN]['cred'].pk_status = Cred.ST_NO_CHECK


        elif caMode == Constants.EXTERNAL_CA_MODE:
            if certCfgCnf.mcRootCertSN in self.res:
                self.res[certCfgCnf.mcRootCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.mcServerCertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.mcServerCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.mcServerCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.mcServiceCertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.mcServiceCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.mcServiceCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.NodeMgmCertSN in self.res:
                if not is_node():
                    self.res[certCfgCnf.NodeMgmCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.NodeMgmCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.AdminCertSN in self.res:
                self.res[certCfgCnf.AdminCertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                self.res[certCfgCnf.AdminCertSN]['cred'].pk_status = Cred.ST_NO_CHECK
            if certCfgCnf.APICertSN in self.res:
                if not is_mc():
                    self.res[certCfgCnf.APICertSN]['cred'].cert_status = Cred.ST_NO_CHECK
                    self.res[certCfgCnf.APICertSN]['cred'].pk_status = Cred.ST_NO_CHECK
        else:
            raise RuntimeError("Invalid ng-certcfg configutration!")


    def collect_data(self, collect_config_keys: bool, collect_service_keys: bool, collect_infra_keys: bool) -> tp.Dict:
        if collect_config_keys and is_node():
            self.__get_tls_creds()
            self.__get_ipsec_creds()

        if collect_service_keys:
            self.__get_service_keys()

        if collect_infra_keys:
            self.__get_infra_creds()


        return self.res


class CredValidator:
    cred_data = {}  # type: tp.Dict

    analisys_metadata = {
        "date": None,
        "date_now": None,
        "config_path": None,
        "result": None
    }  # type: tp.Dict

    def fill_cred_info(self, cred_data: tp.Dict) -> None:
        self.cred_data = cred_data
        self._fill_cert_info()
        self._fill_PK_info()

    def prepare_results(self, now: tp.Optional[datetime]) -> int:
        self.analisys_metadata["date_now"] = now
        self.analisys_metadata["date"] = datetime.now()
        self.analisys_metadata["config_path"] = config_path

        found_expired = False
        found_unknown = False
        found_damaged = False
        for cert_sn in cred_data:
            cred = self.cred_data[cert_sn]['cred']
            if cred.cert_status != Cred.ST_NO_CHECK:
                if cred.cert_expiry is not None and cred.cert_expiry > now:
                    cred.cert_status = Cred.ST_OK
                elif cred.cert_expiry is not None and cred.cert_expiry <= now:
                    found_expired = True
                    cred.cert_status = Cred.ST_EXPIRED
                else:
                    found_unknown = True
                    cred.cert_status = Cred.ST_UNKNOWN

            if cred.pk_status not in (Cred.ST_NO_CHECK, Cred.ST_DAMAGED):
                if cred.container is not None and cred.pk_expiry is not None and cred.pk_expiry > now:
                    cred.pk_status = Cred.ST_OK
                elif cred.container is not None and cred.pk_expiry is not None and cred.pk_expiry <= now:
                    found_expired = True
                    cred.pk_status = Cred.ST_EXPIRED
                else:
                    found_unknown = True
                    cred.pk_status = Cred.ST_UNKNOWN
            elif cred.pk_status == Cred.ST_DAMAGED:
                found_damaged = True

        self.analisys_metadata["result"] = Constants.RESULT_OK
        if found_damaged:
            self.analisys_metadata["result"] = Constants.RESULT_CONT_DAMAGED
        elif found_unknown:
            self.analisys_metadata["result"] = Constants.RESULT_EXPIRATION_UNKNOWN
        elif found_expired:
            self.analisys_metadata["result"] = Constants.RESULT_KEY_EXPIRED

        return self.analisys_metadata["result"]

    def present_results(self, show_all: bool = False) -> None:
        print('Date now: ' + str(self.analisys_metadata["date_now"]))
        for cert_sn in cred_data:
            cred = self.cred_data[cert_sn]['cred']
            if cred.cert_status == Cred.ST_OK:
                if show_all:
                    print("Certificate: " + cert_sn + " Ok")
            elif cred.cert_status == Cred.ST_EXPIRED:
                print("Certificate: " + cert_sn + " !EXPIRED! on " + str(cred.cert_expiry))
                print("Please check: \n" + "\n".join(self.__get_owners_info(self.cred_data[cert_sn]['owners'])) + "\n")
            elif cred.cert_status != Cred.ST_NO_CHECK:
                print("Certificate: " + cert_sn + " Can not retrieve expiration date!")
                print("Please check: \n" + "\n".join(self.__get_owners_info(self.cred_data[cert_sn]['owners'])) + "\n")

            if cred.pk_status == Cred.ST_OK:
                if show_all:
                    print("Private key: " + cred.container + " Ok")
            elif cred.pk_status == Cred.ST_DAMAGED:
                print("Container " + cred.container + " damaged!")
                print("Please check: \n" + "\n".join(self.__get_owners_info(self.cred_data[cert_sn]['owners'])) + "\n")
            elif cred.pk_status == Cred.ST_EXPIRED:
                print("Private key: " + cred.container + " !EXPIRED! on " + str(cred.pk_expiry))
                print("Please check: \n" + "\n".join(self.__get_owners_info(self.cred_data[cert_sn]['owners'])) + "\n")
            elif cred.pk_status != Cred.ST_NO_CHECK:
                print("Private key: " + (cred.container if cred.container else '<unknown>') + " Can not retrieve expiration date!")
                print("Please check: \n" + "\n".join(self.__get_owners_info(self.cred_data[cert_sn]['owners'])) + "\n")

        if self.analisys_metadata["result"] == 0:
            print('No expired certificates or private keys found.')

    def dump_as_json(self, show_all: bool = False) -> None:
        filtered_data = {}
        if show_all:
            filtered_data = self.cred_data
        else:
            for cert_sn in self.cred_data:
                cred = self.cred_data[cert_sn]['cred']
                if cred.cert_status not in [Cred.ST_OK, Cred.ST_NO_CHECK] or cred.pk_status not in [Cred.ST_OK, Cred.ST_NO_CHECK]:
                    filtered_data[cert_sn] = cred_data[cert_sn]

        result = {
            "data": filtered_data,
            "metadata": self.analisys_metadata
        }
        print(json.dumps(result, indent=2, sort_keys=True, default=datetime_converter))

    def __get_owners_info(self, owners: tp.Dict) -> tp.List:
        res = []
        for owner in owners:
            res.append(owner['type'] + " " + owner['owner_desc'])
        return res

    def _fill_cert_info(self) -> None:
        try:
            ownersList = [Constants.PKI_OWNER, Constants.PKI_SUPERUSER]
            storesList = []
            currentStores = certool.CertoolInteract.storeListStores(Constants.PKI_OWNER).get('StoragesList', [])
            for storeName in Constants.STORES_TO_CHECK:
                if not any(storeName.lower() == store.get('Name', '').lower() for store in currentStores):
                    print(f'Warning: Storage {storeName} does not exist')
                else:
                    storesList.append(storeName)

            for storeName in storesList:
                for owner in ownersList:
                    certList = certool.CertoolInteract.certListCerts(owner, storeName).get('CertificatesList')
                    for cert in certList:
                        cert_sn = cert['Serial']
                        if cert_sn not in self.cred_data:
                            # print(f'Warning: Extra unknown cert {cert_sn} in store {storeName} for user {owner}')
                            pass
                        else:
                            data = self.cred_data[cert_sn]
                            c_data = data['cred']
                            if c_data.container is None or c_data.container == '':
                                c_data.container = cert['Container']
                            c_data.cert_expiry = datetime.strptime(cert["CertValidTo"], '%d/%m/%Y %H:%M:%S %Z')
                            data['cred'] = c_data
                            self.cred_data[cert_sn] = data

        except Exception as e:
            print('\tError: ' + str(e))
            raise

    def _fill_PK_info(self) -> None:
        for cert_sn in cred_data:
            data = self.cred_data[cert_sn]
            c_data = data['cred']
            if c_data.container is None or c_data.pk_status == Cred.ST_NO_CHECK:
                continue

            c_data.pk_expiry = None
            damaged = False
            try:
                c_data.pk_expiry, damaged = self.__get_pk_expiry(c_data)
            except Exception as e:
                print('Error while retrieving PK expiration:', e, file=sys.stderr)
                pass

            if damaged:
                c_data.pk_status = Cred.ST_DAMAGED

            data['cred'] = c_data
            self.cred_data[cert_sn] = data

    def __get_pk_expiry(self, cred: Cred) -> tp.Tuple[tp.Optional[datetime], bool]:

        cmd_info = [
            'sudo', '-u', f'{cred.owner_user}',
            f'{Constants.CSPTEST_PATH}',
            '-keyset', '-info', '-silent', '-container',
            f'{cred.container}',
            '-provtype', f'{cred.prov_type if cred.prov_type else 80}',
            '-provider', f'{cred.prov_name if cred.prov_name else ""}'
        ]
        cmd_check = [
            'sudo', '-u', f'{cred.owner_user}',
            f'{Constants.CSPTEST_PATH}',
            '-keyset', '-check', '-silent', '-container',
            f'{cred.container}',
            '-provtype', f'{cred.prov_type if cred.prov_type else 80}',
            '-provider', f'{cred.prov_name if cred.prov_name else ""}'
        ]

        info_output, ret_code = self.__run(cmd_info)
        if ret_code != 0:
            return None, False
        # Look for strings like '  PrivKey: Not specified - 26.07.2021 11:56:51 (UTC)'
        pk_validity_line = None
        pk_validity_date = None
        cont_damaged = False
        # If time validity is not specified - assume it is valid
        pk_time_valid = True

        lines = info_output.splitlines()
        for line in lines:
            if line.startswith('  PrivKey:'):
                pk_validity_line = line
                break

        if pk_validity_line is not None:
            match = re.search(r'\d{2}.\d{2}.\d{4} \d{2}:\d{2}:\d{2}', pk_validity_line)
            if match is not None:
                pk_validity = match.group() + ' UTC'
                pk_validity_date = datetime.strptime(pk_validity, '%d.%m.%Y %H:%M:%S %Z')
                if pk_validity_date <= datetime.now():
                    pk_time_valid = False

        if pk_time_valid:
            info_output, ret_code = self.__run(cmd_check)
            if ret_code == Constants.CONT_DAMAGED_ERROR_CODE:
                cont_damaged = True

        return pk_validity_date, cont_damaged

    def __run(self, args: tp.List[str], env: tp.Any = None) -> tp.Tuple[str, int]:
        try:
            p = subprocess.Popen(args=args, close_fds=True, env=env,
                                 stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            proc_out, proc_err = p.communicate()
            ret_code = p.wait()

            proc_data = ''
            if proc_out:
                proc_data += proc_out.decode('utf-8')
            if proc_err:
                proc_data += proc_err.decode('utf-8')

            return proc_data, ret_code
        except subprocess.CalledProcessError as e:
            raise RuntimeError("Failed to call external program (" + str(e.returncode) + "). cmd:" + str(e.cmd)
                               + " out:" + str(e.output))
        except OSError as e:
            raise RuntimeError(str(e) + ': ' + str(e.errno))


def add_months(sourcedate: datetime, months: int) -> datetime:
    month = sourcedate.month - 1 + months
    year = sourcedate.year + month // 12
    month = month % 12 + 1
    day = min(sourcedate.day, calendar.monthrange(year, month)[1])
    return datetime(year, month, day)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument("-n", "--next", action="store_true", default=False,
                        help="Validate NEXT configuration instead of CURRENT.")
    parser.add_argument("-a", "--all", action="store_true", default=False,
                        help="Show all results, not only expired.")
    parser.add_argument("-f", "--future", nargs='?', const=1, type=int,
                        help="Set check date number of month to the future. Default - one month.")
    parser.add_argument("-c", "--no-config", action="store_true", default=False,
                        help="Suppress information about configuration keys.")
    parser.add_argument("-s", "--service", action="store_true", default=False,
                        help="Show information about service keys as well.")
    parser.add_argument("-i", "--infra", action="store_true", default=False,
                        help="Show information about cluster infrastructure keys as well.")
    parser.add_argument("-j", "--json", action="store_true", default=False,
                        help="Show results as JSON.")
    parser.add_argument("-z", "--zero-exit", action="store_true", default=False,
                        help="Always exit with zero return code.")

    args = parser.parse_args(sys.argv[1:])

    ret_code = Constants.RESULT_UNDETERMINED

    try:
        if os.getuid() != 0:
            print('Sorry, root privileges required.')
            sys.exit(Constants.RESULT_PROCESS_ERROR)

        config_file = Constants.CONFIG_CURRENT_CNF_FNAME
        if args.next:
            config_file = Constants.CONFIG_NEXT_CNF_FNAME

        config_path = config_file

        if not os.path.exists(config_file) and not args.no_config and not args.json:
            print('Warning: No configuration file! Configuration keys expiration cannot be checked.')

        collector = CredCollector(not args.no_config, config_file)
        cred_data = collector.collect_data(not args.no_config, args.service, args.infra)
        validator = CredValidator()
        validator.fill_cred_info(cred_data)

        date = datetime.now()
        if args.future:
            date = add_months(date, args.future)

        ret_code = validator.prepare_results(date)

        if args.json:
            validator.dump_as_json(args.all)
        else:
            if not args.no_config:
                print('Validating credentials, referenced in ' + config_file)
            validator.present_results(args.all)

    except Exception as e:
        print('Error: ' + str(e))
        ret_code = Constants.RESULT_UNDETERMINED

    if args.zero_exit:
        ret_code = Constants.RESULT_OK

    sys.exit(ret_code)
