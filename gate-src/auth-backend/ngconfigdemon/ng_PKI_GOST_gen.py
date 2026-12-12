import typing as tp

from certool_interact import CertoolInteract, CertoolException

from ngate_common import ng_log, Constants, TrustedHTTPSType, HTTPPortal, PortalBase, ResourceBase, \
    StreamPortal, IPSecCommunity, IPSecCommunityAuthType, CertConfigManager
from ngconfigdemon import ng_generator


class PKI_GOST_Generator(ng_generator.ng_generator):
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)
        self.ipsecCommunities = {}  # type: tp.Dict[str, IPSecCommunity]

    def genPKI_GOST(self, cnfID: int) -> None:
        ng_log.logInfo(Constants.PKI_OWNER, 'Importing ROOT CA certificates for sites and resources', '...')
        self.importRootCerts(cnfID)

        ng_log.logInfo(Constants.PKI_OWNER, 'Importing Intermediate CA certificates for sites and resources ', '...')
        self.importIntermCerts(cnfID)

        ng_log.logInfo(Constants.PKI_OWNER, 'Generating sites trusted ROOT stores', '...')
        self.genSitesTrustedRootStores(cnfID)

        ng_log.logInfo(Constants.PKI_OWNER, 'Generating resources trusted ROOT stores', '...')
        self.genResourcesSitesRootStores(cnfID)

        ng_log.logInfo(Constants.PKI_STRONGSWAN, 'Generating communities trusted ROOT stores', '...')
        self.genIPSecCommunitiesRootStores(cnfID)


    def validatePKI_GOST(self, cnfID: int) -> None:
        ng_log.logInfo(Constants.PKI_OWNER, 'Validating sites credentials', '...')
        self.validateSitesCred(cnfID)
        ng_log.logInfo(Constants.PKI_OWNER, 'Validating resources credentials', '...')
        self.validateResourcesCred(cnfID)


    def cleanupPKI_GOST(self, cnfID: int) -> None:
        ng_log.logInfo(Constants.PKI_OWNER, 'Deleting unused certificate storages', '...')
        self.delUnusedStorages(cnfID)
        ng_log.logInfo(Constants.PKI_OWNER, 'Deleting unused certificates', '...')
        self.delUnusedSystemCerts()
        ## @todo Delete unused MY certificates and containers


    def validateSitesCred(self, cnfID: int) -> None:
        for site in self.cnfMgr.serverCnf.sites:
            for servCred in site.ServerCredentials:
                if not self.isCSPKey(servCred):
                    continue

                ng_log.logInfo(Constants.PKI_OWNER, 'Validating credentials for portal ' + self.getSiteDesc(site), '...')
                self.validateServerCred(cnfID, servCred, site)


    def validateResourcesCred(self, cnfID: int) -> None:
        for site in self.cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal) and not site.Resources:
                siteInfo = self.getSiteDesc(site)
                ng_log.logWarning(Constants.PKI_OWNER, 'No enabled resources defined for portal ' + siteInfo, 'Continue...')
                continue

            if isinstance(site, HTTPPortal):
                resources = site.remoteResources
            elif isinstance(site, StreamPortal):
                if not site.upstream:
                    raise RuntimeError('Empty upstream at portal ' + site.name)
                resources = [site.upstream]
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            for res in resources:
                if res.useHTTPS != TrustedHTTPSType.GOST_CERT:
                    continue
                if res.Credentials is None:
                    raise ValueError("Client credentials not assigned for HTTPS resource (GOST TLS + Certificate) with client authentication for resource "
                                     + self.getResourceDesc(site, res))

                if not self.isCSPKey(res.Credentials):
                    raise ValueError('Found non-GOST client credentials for GOST Trusted SSL for resource '
                                     + self.getResourceDesc(site, res))

                ng_log.logInfo(Constants.PKI_OWNER, 'Validating credentials for resource '
                               + self.getResourceDesc(site, res), '...')

                self.validateClientCred(cnfID, res.Credentials, site, res)


    def importIntermCerts(self, cnfID: int) -> None:
        msg = 'Importing intermediate GOST certificates for configuration ' + str(cnfID)
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, '...')
        storeName = Constants.PKI_INTERMEDIATE_CA_STORAGE
        # Import portal Intermediate CA
        for site in self.cnfMgr.serverCnf.sites:
            for servCred in site.ServerCredentials:
                if not self.isCSPKey(servCred):
                    continue
                self.import2StoreAsRootCertList(storeName, site.siteIntermediateCA)

            if isinstance(site, HTTPPortal):
                resources = site.remoteResources
            elif isinstance(site, StreamPortal):
                if not site.upstream:
                    raise RuntimeError('Empty upstream at portal ' + site.name)
                resources = [site.upstream]
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            if not resources:
                siteInfo = self.getSiteDesc(site)
                ng_log.logWarning(Constants.PKI_OWNER, 'No enabled resources defined for portal ' + siteInfo,
                                  'Continue...')
                continue
            # Import resource Intermediate CA
            for res in resources:
                if TrustedHTTPSType.GOST_CERT == res.useHTTPS:
                    if (res.resIntermediateCA is not None) and (res.resIntermediateCA != []):
                        self.import2StoreAsRootCertList(storeName, res.resIntermediateCA)

        for communityID, community in self.cnfMgr.serverCnf.cluster.ipsecCommunities.items():
            if community.authType == IPSecCommunityAuthType.Certificate:
                self.import2StoreAsRootCertList(storeName, community.intermediateCA)

        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Done', 'Success')


    def importRootCerts(self, cnfID: int) -> None:
        msg = 'Importing root GOST certificates for configuration ' + str(cnfID)
        ng_log.logInfo(Constants.PKI_SUPERUSER, msg, '...')
        # Import site Credentials CA
        storeName = Constants.PKI_ROOT_STORAGE
        for site in self.cnfMgr.serverCnf.sites:
            for servCred in site.ServerCredentials:
                if not self.isCSPKey(servCred):
                    continue

                if site.siteCredentialsCA == []:
                    msg = "No Credentials CA defined for portal " + self.getSiteDesc(site)
                    ng_log.logErr(Constants.PKI_SUPERUSER, msg, '...')
                    raise ValueError(msg)

                for siteCA in site.siteCredentialsCA:
                    self.import2StoreAsRoot(storeName, siteCA)

            if isinstance(site, HTTPPortal):
                resources = site.remoteResources
            elif isinstance(site, StreamPortal):
                if not site.upstream:
                    raise RuntimeError('Empty upstream at portal ' + site.name)
                resources = [site.upstream]
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            # Import resource Credentials CA
            if not resources:
                siteInfo = self.getSiteDesc(site)
                ng_log.logWarning(Constants.PKI_OWNER, 'No enabled resources for portal ' + siteInfo, 'Continue...')
                continue
            for res in resources:
                if TrustedHTTPSType.GOST_CERT == res.useHTTPS:
                    if res.resCredentialsCA is None:
                        raise ValueError("No Credentials CA defined for GOST TLS resource " + self.getResourceDesc(site, res))
                    # Import resource Credentials CA into ROOT storage
                    self.import2StoreAsRoot(storeName, res.resCredentialsCA)

        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Done', 'Success')


    def genSitesTrustedRootStores(self, cnfID: int) -> None:
        msg = 'Importing trusted root GOST TLS certificates for configuration ' + str(cnfID)
        ng_log.logInfo(Constants.PKI_OWNER, msg, '...')

        for site in self.cnfMgr.serverCnf.sites:
            if site.useTLS():
                if site.ServerCredentials == []:
                    msg = "No Server Credentials defined for the portal " + self.getSiteDesc(site)
                    ng_log.logErr(Constants.PKI_SUPERUSER, msg, '...')
                    raise ValueError(msg)

                else:
                    for servCred in site.ServerCredentials:
                        if site.useCertAuth() and self.isCSPKey(servCred):
                            if site.siteTrustedCA == []:
                                msg = "No Trusted CA defined for certificate authentication in portal " + self.getSiteDesc(site)
                                ng_log.logErr(Constants.PKI_SUPERUSER, msg, '...')
                                raise ValueError(msg)

                        storeName = self.getSiteStoreName(cnfID, site)
                        # Importing TrustedCA cert for site into storage 'ng_site_trusted_ROOT_xxxx_sitename_siteport'
                        self.import2StoreCertList(storeName, site.siteTrustedCA)
                        # Importing TrustedCA cert for site into ROOT storage
                        self.import2StoreAsRootCertList(Constants.PKI_ROOT_STORAGE, site.siteTrustedCA)

        ng_log.logInfo(Constants.PKI_OWNER, 'Done', 'Success')


    def genResourcesSitesRootStores(self, cnfID: int) -> None:
        msg = 'Importing resources root GOST certificates for configuration ' + str(cnfID)
        ng_log.logInfo(Constants.PKI_OWNER, msg, '...')

        for site in self.cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal):
                resources = site.remoteResources
            elif isinstance(site, StreamPortal):
                if not site.upstream:
                    raise RuntimeError('Empty upstream at portal ' + site.name)
                resources = [site.upstream]
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            if not resources:
                siteInfo = self.getSiteDesc(site)
                ng_log.logWarning(Constants.PKI_OWNER, 'No enabled resources defined for portal ' + siteInfo, 'Continue...')
                continue
            for res in resources:
                if TrustedHTTPSType.GOST == res.useHTTPS or TrustedHTTPSType.GOST_CERT == res.useHTTPS:
                    if (res.resTrustedCA is None) or (res.resTrustedCA == []):
                        raise ValueError("No Trusted CA defined for trusted GOST TLS resource " + self.getResourceDesc(site, res))
                    storeName = self.getResStoreName(cnfID, site, res)
                    # Import TrustedCA cert for resource into storage 'ng_res_trusted_ROOT_xxxx_sitename_siteport_resname
                    self.import2StoreCertList(storeName, res.resTrustedCA)
                    # Import TrustedCA cert for resource into ROOT storage
                    self.import2StoreAsRootCertList(Constants.PKI_ROOT_STORAGE, res.resTrustedCA)

        ng_log.logInfo(Constants.PKI_OWNER, 'Done', 'Success')


    def genIPSecCommunitiesRootStores(self, cnfID: int) -> None:
        msg = 'Importing trusted root GOST IPsec certificates for configuration ' + str(cnfID)
        ng_log.logInfo(Constants.PKI_STRONGSWAN, msg, '...')

        for communityID, community in self.cnfMgr.serverCnf.cluster.ipsecCommunities.items():
            if community.authType != IPSecCommunityAuthType.Certificate:
                ng_log.logDebug(Constants.PKI_STRONGSWAN, 'Skipping community', str(community.id))
                continue
            storeName = self.getCommunityStoreName(cnfID, community)
            ng_log.logDebug(Constants.PKI_STRONGSWAN, 'Importing trusted certificates to store', storeName)
            # Importing TrustedCA cert for community into storage 'ng_ipsec_trusted_ROOT_xxxx_communityID'
            self.import2StoreAsRootCertList(storeName, community.trustedCA)
            # Importing TrustedCA cert for community into ROOT storage
            self.import2StoreAsRootCertList(Constants.PKI_ROOT_STORAGE, community.trustedCA)

        ng_log.logInfo(Constants.PKI_STRONGSWAN, 'Done', 'Success')


    def delUnusedSystemCerts(self) -> None:
        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Deleting unused ROOT CA certificates', '...')
        self.delUnusedRootCerts()
        ng_log.logInfo(Constants.PKI_SUPERUSER, 'Deleting unused Intermediate CA certificates', '...')
        self.delUnusedIntermCerts()


    def delUnusedRootCerts(self) -> None:
        usedCertSnList = self.collectUsableRootCerts()
        usedCertSnList.extend(self.collectServiceCerts())
        ng_log.logDebug(Constants.PKI_SUPERUSER, "Used ROOT certs", str(usedCertSnList))
        # Delete as root
        self.delUnusedCertsInStore(Constants.PKI_ROOT_STORAGE, usedCertSnList)

    def delUnusedIntermCerts(self) -> None:
        usedCertSnList = self.collectUsableIntermCerts()
        usedCertSnList.extend(self.collectServiceCerts())
        ng_log.logDebug(Constants.PKI_SUPERUSER, "Used CA certs", str(usedCertSnList))
        # Delete as root
        self.delUnusedCertsInStore(Constants.PKI_INTERMEDIATE_CA_STORAGE, usedCertSnList)

    def delUnusedCertsInStore(self, store: str, usedCerts: tp.List[str]) -> None:
        exitstingCertSnList = self.collectCertsInStore(store)

        for exCert in exitstingCertSnList:
            if exCert not in usedCerts:
                msg = "Deleting certificate '" + exCert + "' from store " + store + "..."
                ng_log.logInfo(Constants.PKI_OWNER, msg, '...')
                try:
                    CertoolInteract.certDeleteCert(Constants.PKI_OWNER, store, exCert)
                except CertoolException as e:
                    msg = "Failed to delete certificate '" + exCert + "'"
                    ng_log.logErr(Constants.PKI_OWNER, msg, str(e))
            else:
                msg = "Skip deletion of certificate '" + exCert + "'..."
                ng_log.logDebug(Constants.PKI_OWNER, msg, '...')

    def collectServiceCerts(self) -> tp.List[str]:
        cfg = CertConfigManager.get_config()
        res = [
            cfg.mcRootCertSN or '',
            cfg.mcServerCertSN or '',
            cfg.mcServiceCertSN or '',
            cfg.AdminCertSN or '',
            cfg.NodeMgmCertSN or '',
            cfg.APICertSN or '',
            cfg.hsmRootCertSN or '',
        ]
        res.extend(cfg.mcIntermCertList)
        return res

    def collectCertsInStore(self, storeName: str) -> tp.List[str]:
        resultList = []
        try:
            certsList = CertoolInteract.certListCerts(Constants.PKI_OWNER, storeName)
            certsList = certsList["CertificatesList"]
        except CertoolException as e:
            msg = "Can't collect certificates in store '" + storeName + "': " + str(e)
            ng_log.logErr(Constants.PKI_OWNER, msg, '...')
            certsList = None

        if certsList is not None:
            for cert in certsList:
                resultList.append(cert["Serial"])

        return resultList

    def collectUsableRootCerts(self) -> tp.List[str]:
        resultList = []  # type: tp.List[str]
        for site in self.cnfMgr.serverCnf.sites:
            # Site certificates (Server Credentials) is a list
            for servCred in site.ServerCredentials:
                if not self.isCSPKey(servCred):
                    continue
                # Site Credentials CA is a list
                for siteCA in site.siteCredentialsCA:
                    resultList.append(siteCA["serial"])
            # siteTrustedCA is a list, it might be as empty as not
            # List is not None always returns True because if List has been initialized it could't be None
            for ca in site.siteTrustedCA:
                resultList.append(ca["serial"])

            if isinstance(site, HTTPPortal):
                resources = site.remoteResources
            elif isinstance(site, StreamPortal):
                if not site.upstream:
                    raise RuntimeError('Empty upstream at portal ' + site.name)
                resources = [site.upstream]
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            for res in resources:
                if TrustedHTTPSType.GOST_CERT == res.useHTTPS:
                    if res.resCredentialsCA is None:
                        raise ValueError("No Credentials CA defined for trusted GOST TLS resource " + self.getResourceDesc(site, res))
                    resultList.append(res.resCredentialsCA["serial"])

                if TrustedHTTPSType.GOST == res.useHTTPS or TrustedHTTPSType.GOST_CERT == res.useHTTPS:
                    if (res.resTrustedCA is None) or (res.resTrustedCA == []):
                        raise ValueError("No Trusted CA defined for trusted GOST TLS resource " + self.getResourceDesc(site, res))

                    for ca in res.resTrustedCA:
                        resultList.append(ca["serial"])

        for communityID, community in self.cnfMgr.serverCnf.cluster.ipsecCommunities.items():
            if community.authType == IPSecCommunityAuthType.Certificate:
                resultList.extend(certificate['serial'] for certificate in community.trustedCA)

        return resultList

    def collectUsableIntermCerts(self) -> tp.List[str]:
        resultList = []
        for site in self.cnfMgr.serverCnf.sites:
            for servCred in site.ServerCredentials:
                if not self.isCSPKey(servCred):
                    continue

                for ca in site.siteIntermediateCA:
                    resultList.append(ca["serial"])

            if isinstance(site, HTTPPortal):
                resources = site.remoteResources
            elif isinstance(site, StreamPortal):
                if not site.upstream:
                    raise RuntimeError('Empty upstream at portal ' + site.name)
                resources = [site.upstream]
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            if resources:
                for res in resources:
                    if TrustedHTTPSType.GOST == res.useHTTPS or TrustedHTTPSType.GOST_CERT == res.useHTTPS:
                        if res.resIntermediateCA:
                            for ca in res.resIntermediateCA:
                                resultList.append(ca["serial"])

        for communityID, community in self.cnfMgr.serverCnf.cluster.ipsecCommunities.items():
            if community.authType == IPSecCommunityAuthType.Certificate:
                resultList.extend(certificate['serial'] for certificate in community.intermediateCA)

        return resultList

    def delUnusedStorages(self, cnfID: int) -> None:
        usedStores = self.collectUsableStores(cnfID)
        ng_log.logDebug(Constants.PKI_OWNER, 'Used stores:', str(usedStores))
        usedStores = [x.lower() for x in usedStores]

        existingStores = self.collectExistingStores()
        ng_log.logDebug(Constants.PKI_OWNER, 'Existing stores:', str(existingStores))
        existingStores = [x.lower() for x in existingStores]

        for store in existingStores:
            if store.lower() not in usedStores:
                ng_log.logInfo(Constants.PKI_OWNER, f'Deleting store "{store}"', '...')
                CertoolInteract.storeDeleteStore(Constants.PKI_OWNER, store)
            else:
                ng_log.logDebug(Constants.PKI_OWNER, f'Skipping store "{store}"', '...')

        existingStores = self.collectExistingStores(Constants.PKI_STRONGSWAN, 'ng_ipsec_trusted_ROOT')
        ng_log.logDebug(Constants.PKI_STRONGSWAN, 'Existing IPsec stores:', str(existingStores))
        existingStores = [x.lower() for x in existingStores]

        for store in existingStores:
            if store.lower() not in usedStores:
                ng_log.logInfo(Constants.PKI_STRONGSWAN, f'Deleting store "{store}"', '...')
                CertoolInteract.storeDeleteStore(Constants.PKI_STRONGSWAN, store)
            else:
                ng_log.logDebug(Constants.PKI_STRONGSWAN, f'Skipping store "{store}"', '...')

    def collectUsableStores(self, cnfID: int) -> tp.List[str]:
        usedStores = self.collectUsableCnfStores(cnfID)
        usedStores.extend(self.collectUsableSystemStores())
        usedStores.extend(self.collectUsableServiceStores())
        return usedStores


    def collectUsableCnfStores(self, cnfID: int) -> tp.List[str]:
        usedStores = []
        for site in self.cnfMgr.serverCnf.sites:
            if any(self.isCSPKey(servCred) for servCred in site.ServerCredentials):
                usedStores.append(self.getSiteStoreName(cnfID, site))

            if isinstance(site, HTTPPortal):
                resources = site.remoteResources
            elif isinstance(site, StreamPortal):
                if not site.upstream:
                    raise RuntimeError('Empty upstream at portal ' + site.name)
                resources = [site.upstream]
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            for res in resources:
                if TrustedHTTPSType.GOST == res.useHTTPS or TrustedHTTPSType.GOST_CERT == res.useHTTPS:
                    usedStores.append(self.getResStoreName(cnfID, site, res))

        for communityID, community in self.cnfMgr.serverCnf.cluster.ipsecCommunities.items():
            if community.authType == IPSecCommunityAuthType.Certificate:
                usedStores.append(self.getCommunityStoreName(cnfID, community))

        return usedStores

    def collectExistingStores(self, user: str = Constants.PKI_OWNER, prefix: tp.Optional[str] = None) -> tp.List[str]:
        stores = CertoolInteract.storeListStores(user)
        stores = stores['StoragesList'] or []
        stores = [store['Name'] for store in stores]
        if prefix:
            prefix = prefix.lower()
            stores = list(filter(lambda x: x.lower().startswith(prefix), stores))

        return stores

    def collectUsableSystemStores(self) -> tp.List[str]:
        return [Constants.PKI_ROOT_STORAGE, Constants.PKI_INTERMEDIATE_CA_STORAGE,
                Constants.PKI_OWNCERTS_STORAGE, 'request', 'cache', 'cryptoprotrustedstore']

    def collectUsableServiceStores(self) -> tp.List[str]:
        return ['MC_CA_ROOT']

    # GOST Site Credentials CA (can be only one)
    # GOST Resource Credentials CA (can be only one)
    def import2Store(self, storeName: str, CA_st: tp.Dict[str, str]) -> None:
        ng_log.logDebug(Constants.PKI_OWNER,
                        "Importing to store " + storeName + " certificate '" + CA_st["name"] + "'", '...')
        self.importCertBase64(storeName, CA_st["certificateText"])
        if CA_st.get('CRL'):
            ng_log.logDebug(Constants.PKI_OWNER, 'Importing CRL for certificate ' + CA_st['name'] +
                            " into 'Cache' store", '...')
            self.importCrlBase64(CA_st['CRL'])


    # GOST Site Intermediate CA, Trusted CA (can be many)
    def import2StoreCertList(self, storeName: str, CA_st: tp.Iterable[tp.Any]) -> None:
        certIt = iter(CA_st)
        for cert in certIt:
            ng_log.logDebug(Constants.PKI_OWNER,
                            "Importing to store " + storeName + " certificate '" + cert["name"] + "'", '...')
            self.importCertBase64(storeName, cert["certificateText"])

    # GOST Site Credentials CA (can be many)
    # GOST Resource Credentials CA (can be many)
    def import2StoreAsRoot(self, storeName: str, CA_st: tp.Dict[str, str]) -> None:
        ng_log.logDebug(Constants.PKI_SUPERUSER,
                        "Importing to store " + storeName + " certificate '" + CA_st["name"] + "'", '...')
        self.importCertBase64AsRoot(storeName, CA_st["certificateText"])
        if CA_st.get('CRL'):
            ng_log.logDebug(Constants.PKI_SUPERUSER, 'Importing CRL for certificate ' + CA_st['name'] +
                            " into 'Cache' store", '...')
            self.importCrlBase64AsRoot(CA_st['CRL'])

    # Site Intermediate CA, Trusted CA (can be many)
    # Resource Intermediate CA, Trusted CA (can be many)
    def import2StoreAsRootCertList(self, storeName: str, CA_st: tp.Iterable[tp.Any]) -> None:
        certIt = iter(CA_st)
        for cert in certIt:
            ng_log.logDebug(Constants.PKI_SUPERUSER,
                            "Importing to store " + storeName + " certificate '" + cert["name"] + "'", '...')
            self.importCertBase64AsRoot(storeName, cert["certificateText"])
            if cert.get('CRL'):
                ng_log.logDebug(Constants.PKI_SUPERUSER, 'Importing CRL for certificate ' + cert['name'] +
                                " into 'Cache' store", '...')
                self.importCrlBase64AsRoot(cert['CRL'])


    def importCertBase64(self, storeName: str, certBase64: str) -> None:
        CertoolInteract.certImportCertBase64(Constants.PKI_OWNER, storeName, certBase64)

    def importCertBase64AsRoot(self, storeName: str, certBase64: str):
        CertoolInteract.certImportCertBase64(Constants.PKI_SUPERUSER, storeName, certBase64)

    def importCrlBase64(self, crlBase64: str):
        # certificate revocation lists should be imported into
        # CA storage (that is actually used for intermediate certificates)
        # because our CSP wills so
        CertoolInteract.crlImportCrlBase64(Constants.PKI_OWNER, Constants.PKI_CRL_STORAGE, crlBase64)

    def importCrlBase64AsRoot(self, crlBase64: str):
        # certificate revocation lists should be imported into
        # CA storage (that is actually used for intermediate certificates)
        # because our CSP wills so
        CertoolInteract.crlImportCrlBase64(Constants.PKI_SUPERUSER, Constants.PKI_CRL_STORAGE, crlBase64)

    def validateServerCred(self, cnfID: int, cred: tp.Dict[str, str], site: PortalBase):
        if site.useCertAuth():
            self.validateCred(cred['serial'], Constants.PKI_OWNCERTS_STORAGE, self.getSiteStoreName(cnfID, site))
        else:
            self.validateCred(cred['serial'], Constants.PKI_OWNCERTS_STORAGE, Constants.PKI_ROOT_STORAGE)

    def validateClientCred(self, cnfID: int, cred: tp.Dict[str, str], site: PortalBase, res: ResourceBase):
        self.validateCred(cred['serial'], Constants.PKI_OWNCERTS_STORAGE, self.getResStoreName(cnfID, site, res))

    def validateCred(self, certSN: str, certStore: str, certTrustedStore: str):
        CertoolInteract.credCheck(Constants.PKI_OWNER, certStore, certSN, certTrustedStore)


if __name__ == "__main__":
    ng_log.initConfigDLog("ng-PKI_GOST_gen", ng_log.LogLevel.LOG_DEBUG)
    lala = PKI_GOST_Generator(Constants.CONFIG_NEXT_CNF_FNAME)
    lala.genPKI_GOST(114)

    lala.validatePKI_GOST(114)
    lala.cleanupPKI_GOST(114)
