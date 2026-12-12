import base64
import os
import typing as tp

from ngate_common import ng_log, Constants, PortalBase, StreamPortal, HTTPPortal
from ngconfigdemon import ng_generator


class PKI_FilesGenerator(ng_generator.ng_generator):
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)

    def gen_PKI_Files(self, sslDir: str) -> bool:
        for site in self.cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal):
                siteSSLDir = sslDir + '/' + self.getSafeString(site.serverName) + '_' + str(site.listenPort)
            elif isinstance(site, StreamPortal):
                siteSSLDir = sslDir + '/' + str(site.listenPort)
            else:
                raise RuntimeError('Unknown portal type: ' + str(type(site)))

            if not os.path.exists(siteSSLDir):
                os.mkdir(siteSSLDir, Constants.CONFIG_CREATE_MODE)

            self.genResourceFiles(site, siteSSLDir)

            if site.useTLS():
                if not site.ServerCredentials:
                    msg = "No Server Credentials are defined for the site " + self.getSiteDesc(site)
                    ng_log.logErr(Constants.PKI_SUPERUSER, msg, '...')
                    raise ValueError(msg)

                servCred = site.ServerCredentials[0]

                if self.isCSPKey(servCred):
                    continue

                if len(site.ServerCredentials) != 1:
                    msg = "There can be only one ordinary Server Credentials for the site " + self.getSiteDesc(site)
                    ng_log.logErr(Constants.PKI_SUPERUSER, msg, '...')
                    raise ValueError(msg)

                if not site.siteCredentialsCA:
                    msg = "No Credentials CA Certificates are defined for the site " + self.getSiteDesc(site)
                    ng_log.logWarning(Constants.PKI_SUPERUSER, msg, '...')
                    # not a error, intentionally.

                if len(site.siteCredentialsCA) > 1:
                    msg = "There can be only one ordinary Credentials CA Certificates for the site " + self.getSiteDesc(site)
                    ng_log.logErr(Constants.PKI_SUPERUSER, msg, '...')
                    raise ValueError(msg)

                intCAstr = ''
                intCRLstr = ''

                credCRLstr = ''

                trustCAstr = ''
                trustCRLstr = ''

                privKeyText = self.genServerCertPrivKey(servCred) + '\n'
                self.writeFile(siteSSLDir + Constants.CONFIG_SSL_SRV_PRIVKEY_FNAME, privKeyText)

                # Server Credentials Certificate (can't be be many), stores with Credentials CA, Intermediate CA
                certText = self.genServerCertText(servCred) + '\n'

                # Credentials CA (can't be many), stores with Server Cred Cert, Intermediate CA
                if site.siteCredentialsCA:
                    siteCA = site.siteCredentialsCA[0]
                    credCRLstr = self.genCRLStr(siteCA) + '\n'

                # Intermediate CA (might be many), stores with Server Cred Cert, Credentials CA
                for intCA in site.siteIntermediateCA:
                    intCAstr = intCAstr + self.genCAStr(intCA) + '\n'
                    intCRLstr = intCRLstr + self.genCRLStr(intCA) + '\n'

                # Trusted CA (might be many), stores separately
                for trustCA in site.siteTrustedCA:
                    trustCAstr = trustCAstr + self.genCAStr(trustCA) + '\n'
                    trustCRLstr = trustCRLstr + self.genCRLStr(trustCA) + '\n'
                self.writeFile(siteSSLDir + Constants.CONFIG_SSL_TRUSTED_CAs_FNAME, trustCAstr)

                # ServerCred Certificate, Intermediate CA, Credentials CA
                servCertIntCAcredCA = certText + '\n' + intCAstr
                self.writeFile(siteSSLDir + Constants.CONFIG_SSL_SRVCERT_FNAME, servCertIntCAcredCA)
                # Intermediate CA CRL, Credentials CA CRL
                intCRLcredCRLtrustCRL = intCRLstr + credCRLstr + trustCRLstr
                self.writeFile(siteSSLDir + Constants.CONFIG_SSL_CRLs_FNAME, intCRLcredCRLtrustCRL)

        return True

    # Server Credentials (can be many)
    def genServerCertText(self, servCred_obj: tp.Dict[str, str]) -> str:
        if servCred_obj is None:
            return ''
        certText = base64.b64decode(servCred_obj['certificateText'])
        return certText.decode('utf-8')

    def genServerCertPrivKey(self, servCred_obj: tp.Dict[str, str]) -> str:
        if servCred_obj is None:
            return ''
        privKeyText = base64.b64decode(servCred_obj['privateKey'])
        return privKeyText.decode('utf-8')

    # Credentials CA (one or more), Intermediate CA (one and more)
    def genCAStr(self, CA_CRL_obj: tp.Dict[str, str]) -> str:
        if CA_CRL_obj is None:
            return ''
        cert = base64.b64decode(CA_CRL_obj["certificateText"])
        return cert.decode('utf-8')

    # Credentials CA (only one), Intermediate CA (one and more)
    def genCRLStr(self, CA_CRL_obj: tp.Dict[str, str]) -> str:
        if CA_CRL_obj is None:
            return ''
        CRL = base64.b64decode(CA_CRL_obj["CRL"])
        if CRL is not None and CRL != '':
            return CRL.decode('utf-8')
        return ''

    def genResourceFiles(self, site_obj: PortalBase, sslDir: str):
        resources = []  # type: ignore
        # @TODO: tp.List[ResourceBase]

        if isinstance(site_obj, HTTPPortal):
            resources = site_obj.remoteResources  # type: ignore
        elif isinstance(site_obj, StreamPortal):
            resources = [site_obj.upstream]  # type: ignore
        else:
            raise RuntimeError('Unknown portal type: ' + str(type(site_obj)))

        if not resources:
            return
        for res in resources:
            certText = ''
            privKeyText = ''
            intCAstr = ''
            intCRLstr = ''
            credCRLstr = ''
            # Credentials CA certificate text and CRL doesn't include in resulting CA CRL files
            trustCAstr = ''
            trustCRLstr = ''
            if res.Credentials:
                if not self.isCSPKey(res.Credentials):
                    # Client Credentials cert text (only one cert), stores with  IntermediateCA
                    certText = base64.b64decode(res.Credentials["certificateText"]).decode('utf-8')
                    privKeyText = base64.b64decode(res.Credentials["privateKey"]).decode('utf-8')
                    self.writeFile(sslDir + Constants.CONFIG_SSL_RES_FNAME_PREFIX + self.getSafeString(
                        res.name) + Constants.CONFIG_SSL_RES_KEY_FNAME, privKeyText)

            # Generate IntermediateCA part (might be a few certs), store Client Cred and Credentials CA
            if res.resIntermediateCA and (1 == res.useHTTPS or 3 == res.useHTTPS):
                for newIntermediateCA in res.resIntermediateCA:
                    intCAstr = intCAstr + self.genCAStr(newIntermediateCA) + '\n'
                    intCRLstr = intCRLstr + self.genCRLStr(newIntermediateCA) + '\n'
            # Credentials CA (only one), stores with Server Cred Cert, Intermediate CA
            if res.resCredentialsCA:
                credCRLstr = self.genCRLStr(res.resCredentialsCA) + '\n'

            # Generate TrustedCA part (might be a few certs), stores separately
            if res.resTrustedCA and (1 == res.useHTTPS or 3 == res.useHTTPS):
                for newTrustedCA in res.resTrustedCA:
                    trustCAstr = trustCAstr + self.genCAStr(newTrustedCA) + '\n'
                    trustCRLstr = trustCRLstr + self.genCRLStr(newTrustedCA) + '\n'
                self.writeFile(sslDir + Constants.CONFIG_SSL_RES_FNAME_PREFIX + self.getSafeString(
                    res.name) + Constants.CONFIG_SSL_RES_TRUSTED_CAs_FNAME, trustCAstr)

            if (1 == res.useHTTPS) or (3 == res.useHTTPS):
                clientCertIntCA = certText + '\n' + intCAstr  # ClientCredentials Certificate, Intermediate Certificate
                # ClientCredentials Certificate, Intermediate Certificate
                self.writeFile(sslDir + Constants.CONFIG_SSL_RES_FNAME_PREFIX + self.getSafeString(
                    res.name) + Constants.CONFIG_SSL_RES_CERT_FNAME, clientCertIntCA)
                # Intermediate CRL
                intCRLcredCRLtrustCRL = intCRLstr + credCRLstr + trustCRLstr
                self.writeFile(sslDir + Constants.CONFIG_SSL_RES_FNAME_PREFIX + self.getSafeString(
                    res.name) + Constants.CONFIG_SSL_RES_CRLs_FNAME, intCRLcredCRLtrustCRL)

    def writeFile(self, fName: str, fText: str) -> None:
        with open(fName, 'w') as f:
            f.write(fText)


if __name__ == "__main__":
    lala = PKI_FilesGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
    lala.gen_PKI_Files('/tmp/ssl')
