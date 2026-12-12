import typing as tp

import netifaces  # type: ignore
from jinja2 import Environment, FileSystemLoader, select_autoescape

from ngate_common import ng_log, Constants, AccessLogFormatCompression, ClientMaxBodyFileSize, ProxyProtocol, \
    resourceType, HTTPPortal, StreamPortal, AllowedTLSVersions, TrustedHTTPSType, authType, PortalBase, \
    WebResource, RemoteResource
from ngconfigdemon import ng_generator


class NGNIXConfigGenerator(ng_generator.ng_generator):
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)

    def genNGNIXConfig(self, sslDir: str, cnfID: int, configPath: str = Constants.CONFIG_NGINX_TEMPLATES_PATH) -> str:
        env = Environment(loader=FileSystemLoader(configPath),
                          autoescape=select_autoescape(),
                          extensions=[
                              'jinja2.ext.loopcontrols',  # add 'continue' tag
                          ],
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                         )
        template = env.get_template(Constants.CONFIG_NGINX_NODE_TEMPLATE_NAME)

        # checks here

        '''
        the checks can be rewritten to be slightly more efficient and less redundant, but unless it's really crucial,
        readability seems more important
        '''

        # check that access log format has a valid value
        if self.cnfMgr.serverCnf.accessLogFormat not in AccessLogFormatCompression.AllowedValues:
            raise ValueError('Unknown value for Access Log Format type: ' + str(self.cnfMgr.serverCnf.accessLogFormat))

        iface_name_to_address = {}  # type: tp.Dict[str, str]
        portal_listen_address_port_to_proxy_protocol = {}  # type: tp.Dict[str, bool]
        portal_port_to_proxy_protocol = {}  # type: tp.Dict[str, bool]

        for site in self.cnfMgr.serverCnf.sites:

            # check that network interfaces received from management do actually exist
            if site.listenIfaces:
                for iface in site.listenIfaces:
                    if iface in iface_name_to_address:
                        continue  # Already checked
                    iface_dict = netifaces.ifaddresses(iface)
                    if netifaces.AF_INET not in iface_dict or not iface_dict[netifaces.AF_INET] or \
                            'addr' not in iface_dict[netifaces.AF_INET][0]:
                        raise ValueError('Network interface %s does not have an IP address' % iface)
                    iface_name_to_address[iface] = iface_dict[netifaces.AF_INET][0]['addr']

            # check that the site has credentials
            if not site.ServerCredentials and site.useTLS():
                raise ValueError("No Server Credentials are defined for Site {0}".format(self.cnfMgr.getSiteFullHost(site)))

            # check that either all the credentials are CSP-supported, or none
            # also check that if there's multiple credentials, all are CSP-supported
            if not self.credentialsAreConsistent(site.ServerCredentials):
                raise ValueError(
                    "All Server Credentials for portal %s should be either CSP-supported keys or SSL" % self.cnfMgr.getSiteFullHost(site))

            if site.listenIfaces:
                for iface in site.listenIfaces:
                    key = f'{iface}:{site.listenPort}'
                    if key in portal_listen_address_port_to_proxy_protocol:
                        if portal_listen_address_port_to_proxy_protocol[key] != site.enablePROXYProtocol:
                            raise ValueError(
                                'Inconsistent PROXY protocol settings on address:port {0}:{1} on portal {2}'.format(iface_name_to_address[iface], site.listenPort, site.name))
                    else:
                        portal_listen_address_port_to_proxy_protocol[key] = site.enablePROXYProtocol
            else:
                key = f':{site.listenPort}'
                if key in portal_port_to_proxy_protocol:
                    if portal_port_to_proxy_protocol[key] != site.enablePROXYProtocol:
                        raise ValueError(
                            'Inconsistent PROXY protocol settings on port {0} on portal {1}'.format(site.listenPort,
                                                                                                    site.name))
                else:
                    portal_port_to_proxy_protocol[key] = site.enablePROXYProtocol  # type: ignore

            if isinstance(site, HTTPPortal):
                # check that the site has some resources - tunnel or otherwise
                if not site.tunnel and not site.Resources:
                    raise ValueError('No resources for portal')

                # check that if singleWebResource is on, there is, in fact, a single web resource, nothing else
                if site.isSingleWebResource and (len(site.Resources) != 1 or site.tunnel):
                    raise ValueError('If portal has SingleWebResource option on, it should have exactly one resource attached')

                # check that if site is set up as TLS offload, it does not have singleWebResource on
                if site.isSingleWebResource and site.isTLSOffload():
                    raise ValueError('SingleWebResource and TLS Offload are mutually exclusive')

                for resource in site.remoteResources:
                    # if there is a resource named '/', it can be either the single web resource, or one of multiple resources, but with TLS offload
                    if resource.name == '/':
                        if not site.isTLSOffload() and not site.isSingleWebResource:
                            raise ValueError("Special resource with name '/' allowed only in TLS-offload " \
                                             "and in Single Web Resource mode " \
                                             "for site " + self.getSiteDesc(site))
                    # otherwise, check that singleWebResource is on
                    elif site.isSingleWebResource:
                        raise ValueError("Only special resource with name '/' allowed in Single Web Resource mode " \
                                         "for site " + self.getSiteDesc(site))

                    # check that proxyProtocol has a valid value
                    if isinstance(resource, WebResource) and resource.proxyProtocol != ProxyProtocol.HTTP_1_0 \
                            and resource.proxyProtocol != ProxyProtocol.HTTP_1_1:
                        raise ValueError('Unknown Proxy Protocol value: ' + str(resource.proxyProtocol))

                    # check that resource type is also valid
                    if resource.resourceType not in resourceType.AllowedValues:
                        raise ValueError('Unknown resource type: ' + str(resource.resourceType))

                    # if trusted HTTPS is required, make sure there is a trusted CA certificate assigned
                    if resource.useHTTPS != TrustedHTTPSType.NO and not resource.resTrustedCA:
                        raise ValueError('No trusted CA assigned to the resource')

                    # if presenting a certificate is required, ensure there is one
                    if (resource.useHTTPS == TrustedHTTPSType.GOST_CERT or resource.useHTTPS == TrustedHTTPSType.ORDINARY_CERT) and not resource.Credentials:
                        raise ValueError('No credentials assigned to the resource')

                    # check if resource credentials are same type as required by trusted HTTPS settings
                    if resource.useHTTPS == TrustedHTTPSType.ORDINARY_CERT and self.isCSPKey(resource.Credentials):
                        raise ValueError('Non-CSP credentials expected')

                    # check if resource credentials are same type as required by trusted HTTPS settings
                    if resource.useHTTPS == TrustedHTTPSType.GOST_CERT and not self.isCSPKey(resource.Credentials):
                        raise ValueError('CSP credentials expected')
            elif isinstance(site, StreamPortal) and site.upstream:
                if site.upstream.useHTTPS != TrustedHTTPSType.NO and not site.upstream.resTrustedCA:
                    raise ValueError('No trusted CA assigned to the resource')

                # if presenting a certificate is required, ensure there is one
                if (site.upstream.useHTTPS == TrustedHTTPSType.GOST_CERT or site.upstream.useHTTPS == TrustedHTTPSType.ORDINARY_CERT) and not site.upstream.Credentials:
                    raise ValueError('No credentials assigned to the resource')

                # check if resource credentials are same type as required by trusted HTTPS settings
                if site.upstream.useHTTPS == TrustedHTTPSType.ORDINARY_CERT and self.isCSPKey(site.upstream.Credentials):
                    raise ValueError('Non-CSP credentials expected')

                # check if resource credentials are same type as required by trusted HTTPS settings
                if site.upstream.useHTTPS == TrustedHTTPSType.GOST_CERT and not self.isCSPKey(site.upstream.Credentials):
                    raise ValueError('CSP credentials expected')

        for iface_port, proxy_protocol_value in portal_listen_address_port_to_proxy_protocol.items():
            iface, port = iface_port.split(':')

            if portal_port_to_proxy_protocol.get(':' + port, proxy_protocol_value) != proxy_protocol_value:
                raise ValueError('Inconsistent PROXY protocol settings on address:port {0}:{1}'.format(iface_name_to_address[iface], port))

        # then render & return

        try:
            return template.render(generator=self,
                                   config=self.cnfMgr.serverCnf,
                                   sslDir=sslDir,
                                   cnfID=cnfID,
                                   #  in the next lines, classes can be instanced purely for debug reasons,
                                   #  since otherwise jinja's debug shits itself
                                   #  if you see classes instanced here in an actual commit, it means
                                   #  someone's fucked up
                                   AccessLogFormatCompression=AccessLogFormatCompression(),
                                   resourceType=resourceType(),
                                   ProxyProtocol=ProxyProtocol(),
                                   TrustedHTTPSType=TrustedHTTPSType(),
                                   Constants=Constants(),
                                   authType=authType(),
                                   ifaces=iface_name_to_address
                                   )
        except Exception as e:
            ng_log.logInfo(Constants.PKI_OWNER, 'Generating nginx config', type(e).__name__ + ': ' + repr(e))
            raise e

    def genResourceHostname(self, resource: RemoteResource) -> str:
        if not resource.hostname:
            raise ValueError('Empty resource hostname')
        return (resource.hostname.split(':', 1))[0]


    def getNGINXClientBodyBufferSizeSection(self, site_obj: HTTPPortal) -> tp.Tuple[bool, int]:
        # client_body_buffer_size directive.
        # Return size of the buffer in kilobytes.
        if site_obj.clientMaxBodySize is not None:
            if site_obj.clientMaxBodySize >= 1024:
                return True, 16384
            elif site_obj.clientMaxBodySize >= 20:
                return True, 2048
            elif site_obj.clientMaxBodySize >= 10:
                return True, 1024
            return False, 0
        # default 8K on x86-64
        return False, 0


    def getNGINXmaxBodySizeSection(self, site_obj: HTTPPortal) -> tp.Tuple[bool, int]:

        if site_obj.clientMaxBodySize is not None:
            if (site_obj.clientMaxBodySize >= ClientMaxBodyFileSize.MIN_SIZE) and (site_obj.clientMaxBodySize <= ClientMaxBodyFileSize.MAX_SIZE):
                return True, site_obj.clientMaxBodySize
            elif site_obj.clientMaxBodySize > ClientMaxBodyFileSize.MAX_SIZE:
                return True, ClientMaxBodyFileSize.MAX_SIZE

            return False, ClientMaxBodyFileSize.MIN_SIZE

        return False, ClientMaxBodyFileSize.MIN_SIZE


    def genSecureHeadersVars(self, site: PortalBase, dynamicHeaders: tp.Optional[tp.Iterable[tp.Dict[str, str]]]) -> str:
        if not dynamicHeaders:
            dynamicHeaders = ()

        result = ""
        if any(self.isCSPKey(servCred) for servCred in site.ServerCredentials):
            directive = 'sspi_'
        else:
            directive = 'ssl_'

        header_dict = {
            'XClientProtocol': (directive + 'protocol', 'X-Client-Protocol', True),
            'XClientCipher': (directive + 'cipher', 'X-Client-Cipher', True),
            'XClientIPaddress': ('proxy_protocol_addr' if site.enablePROXYProtocol else 'remote_addr', 'X-Client-IP-address', True),
            'XClientLogin': ('ng_login', 'X-Client-Login', True),
            'XClientUsername': ('ng_username', 'X-Client-Username', True),
            'XClientPassword': ('ng_password', 'X-Client-Password', True),
            'XClientCertSubjectDN': (directive + 'client_s_dn', 'X-ClientCert-SubjectDN', True),
            'XClientCertSubjectDNBase64': (directive + 'client_s_dn_base64', 'X-ClientCert-SubjectDN-Base64', True),
            'XClientCertIssuerDN': (directive + 'client_i_dn', 'X-ClientCert-IssuerDN', True),
            'XClientCertIssuerDNBase64': (directive + 'client_i_dn_base64', 'X-ClientCert-IssuerDN-Base64', True),
            'XClientCertNotBefore': (directive + 'client_v_start', 'X-ClientCert-NotBefore', True),
            'XClientCertNotAfter': (directive + 'client_v_end', 'X-ClientCert-NotAfter', True),
            'XClientCertEKU': (directive + 'client_EKU', 'X-ClientCert-EKU', True),
            'XClientCertSubjectSerial': (directive + 'client_serial', 'X-ClientCert-SubjectSerial', True),
            'XClientCertEscapedCert': (directive + 'client_escaped_cert', 'X-ClientCert-EscapedCert', True),
            'XClientCertFingerprint': (directive + 'client_fingerprint', 'X-ClientCert-Fingerprint', True),
            'XClientCertUPN': (directive + 'client_ms_upn', 'X-ClientCert-UPN', True),
            'XRealIP': ('proxy_protocol_addr' if site.enablePROXYProtocol else 'remote_addr', 'X-Real-IP', True),
            'XForwardedFor': ('proxy_add_x_forwarded_for', 'X-Forwarded-For', False),
            'XForwardedHost': ('host', 'X-Forwarded-Host', True),
            'XForwardedPort': ('server_port', 'X-Forwarded-Port', True),
            'XForwardedProto': ('scheme', 'X-Forwarded-Proto', True),
            'XClientALPNProtocol': (directive + 'alpn_protocol', 'X-Client-ALPN-Protocol', True),
        }
        any_hash = False

        # To prevent vars duplication when different headers use same var
        hashed_vars_set = set()

        for header in iter(dynamicHeaders):
            if header['Name'] in header_dict:
                var_name, header_name, _ = header_dict[header['Name']]
                result = result + "            proxy_set_header " + header_name + " $" + var_name + ";\n"
            elif header['Name'].endswith('Hash') and header['Name'][:-len('Hash')] in header_dict:
                var_name, header_name, is_hashing_allowed = header_dict[header['Name'][:-len('Hash')]]
                if is_hashing_allowed:
                    if (var_name + "_hash") not in hashed_vars_set:
                        hashed_vars_set.add(var_name + "_hash")
                        result = result + "            set $" + var_name + "_hash_enabled 1;\n"
                        result = result + "            set $" + var_name + "_hash '';\n"
                    result += "            proxy_set_header " + header_name + "-Hash $" + var_name + "_hash;\n"
                    any_hash = True
                else:
                    raise ValueError("Unrecognized value for dynamic header name (%s). Hashing is prohibited." % (header['Name']))
            else:
                raise ValueError("Unrecognized value for dynamic header name (%s)." % (header['Name']))

        for header in iter(dynamicHeaders):
            if header['Name'].endswith('Hash') and header['Name'][:-len('Hash')] in header_dict:
                header_dict.pop(header['Name'][:-len('Hash')])

        if any_hash:
            result = result + "            set $ng_secure_headers_enabled 1;\n"
            # Set all headers_hashes that disabled as disabled
            for header_to_disable in header_dict:
                var_name, header_name, is_hashing_allowed = header_dict[header_to_disable]
                if var_name + "_hash" in hashed_vars_set:
                    continue
                if is_hashing_allowed:
                    result = result + "            set $" + var_name + "_hash_enabled 0;\n"
        else:
            # Do not need to write all headers_hashes as disabled
            result = result + "            set $ng_secure_headers_enabled 0;\n"

        return result

    def setSecureHeaders(self, dynamicHeaders: tp.Optional[tp.Iterable[tp.Dict[str, str]]]) -> str:
        if not dynamicHeaders:
            dynamicHeaders = ()
        result = ""
        if any(header['Name'].endswith('Hash') for header in iter(dynamicHeaders)):
            result += "rewrite_by_lua_file /opt/ngate/ng-lua/sec_headers.lua;\n"

        return result

    def checkTrustedCAforOrdSiteRes(self, curr_obj: tp.Any, trustedCAs: tp.List[tp.Any], isRes: bool) -> bool:
        trustCAwithCRL = 0
        trustCAwithoutCRL = 0
        for trustCA in trustedCAs:
            if (trustCA["CRL"] is None) or (trustCA["CRL"] == ""):
                trustCAwithoutCRL = trustCAwithoutCRL + 1
            else:
                trustCAwithCRL = trustCAwithCRL + 1
        # Do not generate proxy_ssl_crl directive, no CRLs presented
        if trustCAwithoutCRL == len(trustedCAs):
            return False
        # Generate proxy_ssl_crl directive, all CRLs presented
        elif trustCAwithCRL == len(trustedCAs):
            return True
        # Do not generate proxy_ssl_crl directive, number of CRL < number of Trusted CA
        else:
            if isRes:
                raise ValueError("Some Trusted CA have no CRL for Trusted Ordinary HTTPS resource '" + curr_obj.name + "'")

            raise ValueError("Some Trusted CA have no CRL for Ordinary certificate authentication site '" + curr_obj.name + "'")


    def genAllowedTLSVersions(self, allowedTLSList: tp.Optional[tp.List[tp.Any]], isGost: bool, isSite: bool) -> str:
        # TLSv1 TLSv1.1 TLSv1.2;
        res = ""
        if (allowedTLSList is None) or (allowedTLSList == []):
            raise ValueError("There are no allowed TLS versions for portal")
        else:
            allowed_tls_versions = ""
            for tlsVer in allowedTLSList:
                if tlsVer == AllowedTLSVersions.TLS_1_0:
                    allowed_tls_versions += ' TLSv1'
                elif tlsVer == AllowedTLSVersions.TLS_1_1:
                    allowed_tls_versions += ' TLSv1.1'
                elif tlsVer == AllowedTLSVersions.TLS_1_2:
                    allowed_tls_versions += ' TLSv1.2'
                else:
                    raise ValueError("Unknown TLS protocol version: " + str(tlsVer))

            if isSite and isGost:
                res = res + """
        sspi_protocols       """ + allowed_tls_versions + """;
"""
            elif isSite and not isGost:
                res = res + """
        ssl_protocols       """ + allowed_tls_versions + """;
"""
            elif (not isSite and isGost) or (not isSite and not isGost):
                res = res + """
            proxy_ssl_protocols       """ + allowed_tls_versions + """;
"""
            else:
                raise ValueError("Unexpected type of Site or Resource, usage of TLS is uncertain")

        return res


if __name__ == '__main__':
    confGen = NGNIXConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
    config = confGen.genNGNIXConfig('/etc/opt/ngate/ssl', 114)
    print(config)
