import json
import typing as tp

from certool_interact import CertoolInteract
from .constants import Constants
from .ng_log import logErr, logCrit, logInfo


class IPSecCommunityAuthType:
    AllowedValues = PSK, AutoPSK, Certificate = range(3)

    NAMES = [
        'psk',
        'psk',
        'pubkey'
    ]


class IPSecIdentifierType:
    AllowedValues = IPv4Address, FQDN, Email = range(3)
    NAMES = [
        '',
        'fqdn:',
        'rfc822:',
    ]


class IPSecHashAlgorithm:
    streebog = 0

    NAMES = [
        'prfstreebog'
    ]


class IPSecDHGroupTransform:
    AllowedValues = No, GOSTA, GOSTC = range(3)

    NAMES = [
        'no',
        'gost3410_2012_256',
        'gost3410_2012_512'
    ]


class IPSecKeyEncryptionAlgorithm:
    AllowedValues = magma, kuznyechik = range(2)

    NAMES = [
        'magma',
        'kuznyechik'
    ]


class IPSecTSProtocol:
    AllowedValues = TCP, UDP, Any = range(3)

    NAMES = [
        'tcp',
        'udp',
        ''
    ]


class OnOffForce:
    AllowedValues = On, Off, Force = range(3)
    NAMES = [
        'on',
        'off',
        'force'
    ]


class YesNoForceAccept:
    AllowedValues = Yes, No, Force, Accept = range(4)
    NAMES = [
        'yes',
        'no',
        'force',
        'accept'
    ]


class resourceType:
    UNDEFINED = -1
    AllowedValues = Web, StaticTunnel, DynamicTunnel, Redirect, gRPC, Stream = range(6)

    browser_resources = [Web, Redirect]
    tunnel_resources = [StaticTunnel, DynamicTunnel]
    remote_resources = [Web, gRPC, Stream]


class balancingMethods:
    AllowedValues = RoundRobin, Hash, IPHash, LeastConn, Random = range(5)

    weight_allowed = [RoundRobin, IPHash, LeastConn]
    backup_allowed = [RoundRobin, LeastConn]


class protocolType:
    AllowedWebValues = http, https = ["http", "https"]
    AllowedGRPCValues = grpc, grpcs = ["grpc", "grpcs"]


class siteType:
    AllowedValues = HTTP, STREAM = range(2)


# copied from ng-admin models.py
class authType:
    NONE_TLS_OFFLOAD = 0
    CERT_TLS_OFFLOAD = 1
    USER_LDAP = 2
    CERT_OOU = 3
    CERT_LDAP = 4
    CERT_UPN = 5
    CERT_AND_LDAP = 6
    PLAINTEXT = 7

    NAMES = [
        'None (TLS Offload)',
        'Certificate (TLS Offload)',
        'Username/password (LDAP)',
        'Certificate (O/OU)',
        'Certificate (in LDAP)',
        'Certificate (UPN in LDAP)',
        'Certificate (O/OU) + username/password (LDAP)',
        'Plaintext'
    ]


class ClientType:
    AllowedValues = Web, Client, Unknown = range(3)


class ACL_type:
    AllowedValues = LDAPGroup, CertFields = range(2)


class CombinedType:
    AllowedValuese = OR, AND = range(2)


class ProxyProtocol:
    AllowedValues = HTTP_1_0, HTTP_1_1 = range(2)


class AccessLogFormatCompression:
    AllowedValues = Disabled, Uncompressed, Compressed = range(3)


class VPNBalancingType:
    UNDEFINED = -1
    AllowedValues = NOT_USED, PROXY_ARP, ROUTING_OSPF = range(3)


class TrustedHTTPSType:
    AllowedValues = NO, ORDINARY, GOST, ORDINARY_CERT, GOST_CERT = range(5)


class AllowedTLSVersions:
    AllowedValues = TLS_1_0, TLS_1_1, TLS_1_2 = range(3)


class SessionStorageSize:
    # In Mb
    # Max size can be more than ng-admin selected value, but not more than MAX_SIZE
    MIN_SIZE = 256
    MAX_SIZE = 16384


class NetIfaceType:
    AllowedValues = HW, VLAN, BOND = range(3)


class NetIfaceAddrType:
    AllowedValues = OFF, STATIC, DHCP, BOND_SLAVE, MANUAL, IPSEC = range(-1, 5)


class SyslogServerProtocol:
    AllowedValues = UDP, TCP = range(2)


class ClientMaxBodyFileSize:
    MIN_SIZE = 1
    MAX_SIZE = 10240


class LDAPType:
    AllowedValues = MICROSOFT_AD, DIRECTORY_SERVER_389, OPEN_LDAP, APACHE_DIRECTORY_SERVER = range(1, 5)


class UserPasswordChangeStatus:
    AllowedValues = PROHIBITED, ALLOWED, SUGGESTED, REQUIRED = range(0, 4)

    to_string = {
        PROHIBITED: "prohibited",
        ALLOWED: "allowed",
        SUGGESTED: "suggested",
        REQUIRED: "required"
    }


class ServerConfig:
    def __init__(self):
        # Cluster JOSN structure
        self.cluster_st = None
        # Parsed cluster info
        self.cluster = Cluster()
        #  Site(s) JSON structure
        self.site_st = None
        # Parsed sites - array of Sites objects
        self.sites = []  # type: tp.List[PortalBase]
        self.WorkerProcesses = None
        self.accessLogFormat = None
        self.enableDebugLog = None
        self.LUADisableCashe = None
        self.backendAddr = None
        self.backendPort = None
        self.directoryServiceProcessingThreads = None
        self.backendLogMaxLevel = None
        self.vpnProcessingThreads = None
        self.vpnTunnelThreads = None
        self.ldapServers = []  # type: tp.List[LDAPServer]
        self.cookieSeed = None
        self.cookiePubKey = None
        self.sessionSeed = None
        self.sessionPubKey = None
        self.sessionParkTimeMinutes = None
        self.sessionAbortTimeMinutes = None
        self.sessionAbsoluteTimeout = None
        self.sessionExtraAuthTimeMinutes = None
        self.sessionConnectionTimeMinutes = None
        self.sessionStorageSize = None
        self.forwardSyslogLogs = None
        self.DNSServer = None
        self.DNSSearchDomain = None
        self.NTPServers = None
        self.SyslogServer = None
        self.enableSocketSharding = None
        self.useSyslogForTarantool = None
        self.logNonblock = None
        self.radiusServers = []  # type: tp.List[RadiusServer]
        self.replicationSyncLag = 40
        self.secure_headers_pass = None
        self.secure_headers_enabled = None
        self.secure_encryption_enabled = None
        self.login_portal_tnt_index_enabled = None
        self.CDPs = []  # type: tp.List[str]
        self.CDPCheckPeriod = 0
        self.templateRoot = None


class Cluster:
    def __init__(self) -> None:
        self.tnt_addr = None
        self.tnt_port = None
        self.healthcheck_address = None
        self.tnt_replicator_passwd = None
        self.otherNodes = None
        self.externalIP = None
        self.selfNodeID = None
        self.selfCodename = None
        self.selfNodeUniqueID = None
        # Nodes JSON structure
        self.nodes_st = None
        # Parsed nodes info
        self.nodes = []  # type: tp.List[Node]
        # VPN Settings
        self.vpn_balancing = VPNBalancing()
        # Health check refresh time
        self.health_check_ref_time = None

        self.allowIPsec = None

        # IPsec
        self.ipsecOptions = []  # type: tp.List[IPSecConnection]
        self.ipsecCommunities = {}  # type: tp.Dict[str, IPSecCommunity]
        self.dpdkCores = None
        self.dpdkEnergySaving = False  # type: bool
        self.dpdkSchedulerCores = None


class IPSecGateway:
    def __init__(self):
        self.identifierTypePrefix = None
        self.identifier = None
        self.address = None
        self.certificate = None
        self.psk = None  # type: tp.Optional[CertoolInteract.PSK]

    def __eq__(self, other):
        if isinstance(other, IPSecGateway):
            return (self.identifier == other.identifier) and (
                        self.identifierTypePrefix == other.identifierTypePrefix) and (self.address == other.address)
        else:
            raise NotImplementedError


class IPSecCipherSuite:
    def __init__(self):
        self.keyEncryptionAlgorithm = None
        self.dhGroupTransform = None
        self.dhGroupTransform_str = None
        self.hashAlgorithm = None
        self.rekeyTimeIKEMinutes = None
        self.reauthTimeMinutes = None

        self.espEncryptionAlgorithm = None
        self.pfsTransform = None
        self.pfsTransform_str = None
        self.rekeyTimeESPSeconds = None
        self.rekeyGigabytes = None
        self.rekeyMegaPackets = None
        self.rekeyFailedPackets = None
        self.replayWindow = None


class IPSecPolicy:
    def __init__(self):
        self.leftSide = []  # type: tp.List[tp.Dict]
        self.rightSide = []  # type: tp.List[tp.Dict]
        self.portFrom = None  # type: tp.Optional[int]
        self.portTo = None  # type: tp.Optional[int]
        self.upperSpec = []  # type: tp.List[str]
        self.action = None
        self.id = ''  # type: str


class IPSecCommunity:
    def __init__(self):
        self.gateways = []  # type: tp.List[IPSecGateway]
        self.authType = None  # type: int
        self.authTypeString = None
        self.cipherSuite = None  # type: IPSecCipherSuite
        self.id = None
        self.fragmentation = None
        self.trustedCA = []
        self.intermediateCA = []
        self.useLocalCRLOnly = None
        self.dpdDelay = None
        self.dpdTimeout = None
        self.policies = []  # type: tp.List[IPSecPolicy]

    def gateways_str(self):
        return ', '.join(str(gateway.address) for gateway in self.gateways)


class IPSecConnection:
    def __init__(self):
        self.gatewaySettings = None  # type: IPSecGateway
        self.communities = []  # type: tp.List[IPSecCommunity]


class VPNBalancing:
    def __init__(self) -> None:
        # Fields for ProxyARP and RoutingOSPF
        self.vpnBalancingType = VPNBalancingType.UNDEFINED
        # Fields for RoutingOSPF only
        self.internalIface = None
        self.hostname = None
        self.password = None
        self.router_id = None
        self.net_address = None
        self.net_mask = None
        self.net_area = None
        self.buffer_delay = None


class Node:
    def __init__(self) -> None:
        self.uniqueID = None
        self.nodeID = ''
        self.codename = ''
        self.ip_ranges = []  # type: tp.List[IP_range]


class IP_range:
    def __init__(self) -> None:
        self.ownNodeID = ''
        self.range_ID = ''
        self.range_unique_ID = ''
        self.site = ''
        self.site_port = None
        self.res_name = None
        self.startIP = None
        self.startIPStr = None
        self.endIP = None
        self.endIPStr = None
        self.node_ID = None

    def from_dict(self, ownNodeID: str, IP_range_st: tp.Dict[str, tp.Any]) -> None:
        self.ownNodeID = ownNodeID
        self.range_ID = IP_range_st['range_ID']
        self.range_unique_ID = IP_range_st['range_unique_ID']
        self.site = IP_range_st['site']
        self.site_port = IP_range_st['site_port']
        self.res_name = IP_range_st['res_name']
        self.startIP = IP_range_st['startIP']
        self.startIPStr = IP_range_st['startIPStr']
        self.endIP = IP_range_st['endIP']
        self.endIPStr = IP_range_st['endIPStr']
        self.node_ID = IP_range_st['node_ID']

    def to_dict(self) -> tp.Dict[str, tp.Any]:
        res_obj = {'ownNodeID': self.ownNodeID,
                   'range_ID': self.range_ID,
                   'range_unique_ID': self.range_unique_ID,
                   'site': self.site.lower(),  # Host check is case-insensitive, so... lowercase never fails
                   'site_port': self.site_port,
                   'res_name': self.res_name,
                   'startIP': self.startIP,
                   'startIPStr': self.startIPStr,
                   'endIP': self.endIP,
                   'endIPStr': self.endIPStr,
                   'node_ID': self.node_ID}
        return res_obj


class PortalBase:
    def __init__(self) -> None:
        self.name = ''

        self.siteCredentialsCA = []  # type: tp.List[tp.Dict[str, tp.Any]]
        self.siteIntermediateCA = []  # type: tp.List[tp.Dict[str, tp.Any]]
        self.ServerCredentials = []  # type: tp.List[tp.Dict[str, tp.Any]]
        self.allowedTLSVersions = []  # type: tp.List[str]
        self.siteTrustedCA = []  # type: tp.List[tp.Dict[str, tp.Any]]

        self.serverName = ''
        self.listenPort = -1
        self.listenIfaces = None

        self.usePortalLocalCRLOnly = None

        self.ng_auth_type = None

        self.preferServerCiphers = None
        self.checkCertInCRL = None
        self.clientCertVerifyDepth = None

        self.enablePROXYProtocol = None

    def isTLSOffload(self) -> bool:
        return self.ng_auth_type == Constants.AUTH_TYPES['NONE_TLS_OFFLOAD'] \
               or self.ng_auth_type == Constants.AUTH_TYPES['CERT_TLS_OFFLOAD']

    def useCertAuth(self) -> bool:
        return (self.ng_auth_type in [Constants.AUTH_TYPES['CERT_OOU'],
                                      Constants.AUTH_TYPES['CERT_LDAP'],
                                      Constants.AUTH_TYPES['CERT_UPN'],
                                      Constants.AUTH_TYPES['CERT_TLS_OFFLOAD'],
                                      Constants.AUTH_TYPES['CERT_AND_LDAP']])

    def useTLS(self) -> bool:
        return self.ng_auth_type != authType.PLAINTEXT

    def isStreamPortal(self) -> bool:
        return False

    def isHTTPPortal(self) -> bool:
        return False


class StreamPortal(PortalBase):
    def __init__(self) -> None:
        super(StreamPortal, self).__init__()

        self.upstream = None  # type: tp.Optional[StreamResource]

    def isStreamPortal(self) -> bool:
        return True


class HTTPPortal(PortalBase):
    def __init__(self) -> None:
        super(HTTPPortal, self).__init__()

        self.isSingleWebResource = False
        self.enableLargeBuffers = False
        self.allowUnsafeURLs = False
        self.allowAnonVPN = False
        self.allowAllHTTPMethods = False
        self.disableExtraSecurityHeaders = False

        # Either a list of IPs, or an empty list if all are allowed
        self.redirectHTTP2HTTPS = None
        self.clientMaxBodySize = None

        self.aclsets = []  # type: tp.List[ACLSet]
        self.Resources = []  # type: tp.List[ResourceBase]

        # Dynamic tunnel settings and ACLs
        self.tunnel = None  # type: tp.Optional[DynamicTunnel]

        self.useRadius = False
        self.requestPassword = True
        self.requestOTP = False
        self.requestOTPPIN = False

        self.ldap_server_name = None
        self.radius_server_name = None

        self.useHTTP2 = False

        self.keepaliveRequests = None
        self.clientHeaderTimeout = None
        self.keepaliveTime = None

        self.allowPasswordChange = None
        self.passwordChangeWarningDays = None
        self.passwordChangeRequiredDays = None

        self.sessionsPerUserLimit = None

    @property
    def remoteResources(self) -> tp.List['RemoteResource']:
        return [resource for resource in self.Resources if isinstance(resource, RemoteResource)]

    def isHTTPPortal(self) -> bool:
        return True


class ResourceBase:
    def __init__(self) -> None:
        self.resourceType = resourceType.UNDEFINED
        self.name = ''  # suffix

        # To be filled by SessionMgr.
        self.grant_start_time = -1
        self.grant_end_time = -1

    # Used to serialize Resource to store in Session storage (i.e. Tarantool)
    def to_dict(self) -> tp.Dict[str, tp.Any]:
        result = {
            'type': self.resourceType,
            'name': self.name,
            'grant_start_time': self.grant_start_time,
            'grant_end_time': self.grant_end_time,
        }  # type: tp.Dict[str, tp.Any]
        if isinstance(self, BrowserResource):
            result['hidden'] = self.hidden
            result['icon'] = self.icon
            result['userVisibleName'] = self.userVisibleName
            result['userVisibleDescription'] = self.userVisibleDescription
        if isinstance(self, DynamicTunnel):
            result['tunnel_resource'] = {
                'MTU': self.MTU,
                'GatewayAddress': self.gatewayAddress,
                'Netmask': self.netmask,
                'Interface': self.interface,
                'Subnets': [{'Network': subnet[0], 'Netmask': subnet[1]} for subnet in self.subnets],
                'DNSs': self.DNSs,
                'DomainName': self.domainName,
                'SearchDomains': self.searchDomains,
                'OnTunnelUp': self.OnTunnelUp,
                'RoutingDomain': self.routingDomain,
                'Interfaces': self.ifaces
            }
        if isinstance(self, StaticTunnel):
            result['tunnel_resource'] = {
                'clientLocalPort': self.clientLocalPort
            }
        if isinstance(self, WebResource):
            result['portalLink'] = self.portalLink
        return result


class RemoteResource(ResourceBase):
    def __init__(self) -> None:
        super().__init__()
        self.hostname = None  # type: tp.Optional[str]
        self.path = ""
        self.useHTTPS = TrustedHTTPSType.NO
        self.useSNI = False
        self.suppressHostHeader = False
        self.useLocalCRLOnly = None
        #  Client credentials JSON structure
        self.Credentials = {}  # type: tp.Dict[str, tp.Any]
        #  Credentials CA JSON structure
        self.resCredentialsCA = None
        # Trusted CA
        self.resTrustedCA = []  # type: tp.List[tp.Dict[str, tp.Any]]
        # Intermediate CA
        self.resIntermediateCA = []  # type: tp.List[tp.Dict[str, tp.Any]]

        self.allowedTLSVersions = []  # type: tp.List[str]

        self.protocol = ''

        # Upstream
        self.upstream = None  # type: tp.Optional[Upstream]

    @property
    def upstreamURI(self) -> str:
        res = ""
        if self.upstream:
            if self.path:
                res = self.protocol + "://" + self.upstream.upstream_name + "/" + self.path
            else:
                res = self.protocol + "://" + self.upstream.upstream_name
                if not isinstance(self, GrpcResource):
                    res += "/"
        return res

    @property
    def remoteURI(self) -> str:
        res = ""
        if self.hostname:
            if self.path:
                res = self.protocol + "://" + self.hostname + "/" + self.path
            else:
                res = self.protocol + "://" + self.hostname
                if not isinstance(self, GrpcResource):
                    res += "/"
        return res


class Tunnel(ResourceBase):
    def __init__(self) -> None:
        super().__init__()
        self.serverLocalPort = None
        self.serverLocalIP = None
        self.OnTunnelUp = None  # 0000126 Provide address of web-page to be opened after tunnel creation.


class BrowserResource:
    def __init__(self) -> None:
        self.hidden = None
        self.userVisibleName = None
        self.userVisibleDescription = None
        self.icon = None


class Upstream:
    def __init__(self) -> None:
        self.balance_method = 0
        self.upstream_name = ''
        self.keepalive = 1000
        self.key = None
        self.consistent = False
        self.backends = []  # type: tp.List[Backend]

    @property
    def balancing_method_to_string(self) -> str:
        res = ""
        if self.balance_method == balancingMethods.Hash:
            res = "hash " + str(self.key)
            if self.consistent:
                res += " consistent;"
            else:
                res += ";"
        elif self.balance_method == balancingMethods.IPHash:
            res = "ip_hash;"
        elif self.balance_method == balancingMethods.LeastConn:
            res = "least_conn;"
        elif self.balance_method == balancingMethods.Random:
            res = "random;"
        return res

    @property
    def backends_num(self):
        return len(self.backends)


class Backend:
    def __init__(self) -> None:
        self.address = None
        self.weight = None
        self.backup = None
        self.down = False
        self.max_conns = 0
        self.max_fails = 1
        self.fail_timeout = 10

    @property
    def parameters_to_string(self) -> str:
        res = ""
        if self.weight and self.weight != 1:
            res += (" weight=" + str(self.weight))
        if self.max_conns != 0:
            res += (" max_conns=" + str(self.max_conns))
        if self.max_fails != 1:
            res += (" max_fails=" + str(self.max_fails))
        if self.fail_timeout != 10:
            res += (" fail_timeout=" + str(self.fail_timeout) + "s")
        if self.backup:
            res += " backup"
        if self.down:
            res += " down"
        return res


class DynamicTunnel(Tunnel):
    def __init__(self) -> None:
        super().__init__()
        self.resourceType = resourceType.DynamicTunnel
        self.MTU = -1
        self.interface = None
        self.domainName = None
        self.netmask = None
        self.gatewayAddress = None
        self.DNSs = None
        self.ClientAddress = {}  # type: tp.Dict[str, tp.Any]
        self.searchDomains = None
        self.subnets = []  # type: tp.List[tp.List[str]]
        self.routingDomain = None
        self.ifaces = None

        self.ACLSets = []  # type: tp.List[DynamicTunnelRulesRD]


class StaticTunnel(Tunnel):
    def __init__(self) -> None:
        super().__init__()
        self.resourceType = resourceType.StaticTunnel
        self.clientLocalPort = None
        self.resourceIP = None
        self.resourcePort = None


class WebResource(RemoteResource, BrowserResource):
    def __init__(self) -> None:
        super().__init__()
        self.resourceType = resourceType.Web
        self.protocol = protocolType.https
        self.proxyProtocol = 0
        self.readTimeout = 60
        self.writeTimeout = 60
        self.sendTimeout = 60
        self.keepaliveTimeout = 75
        self.portalLink = None
        self.URLRewriteTypes = None
        self.tlsCaching = False
        self.StaticHeaders = None
        self.DynamicHeaders = None
        self.URLRewriteRules = None
        self.LocationRewriteRule = None
        self.CookieDomainRewrite = None
        self.allowBuffering = False


class GrpcResource(RemoteResource):
    def __init__(self) -> None:
        super().__init__()
        self.resourceType = resourceType.gRPC
        self.protocol = protocolType.grpcs
        self.connectTimeout = None
        self.bufferSize = None
        self.interceptErrors = None
        self.readTimeout = 60
        self.writeTimeout = 60
        self.sendTimeout = 60
        self.keepaliveTimeout = 75
        self.StaticHeaders = None
        self.DynamicHeaders = None


class RedirectResource(ResourceBase, BrowserResource):
    def __init__(self) -> None:
        ResourceBase.__init__(self)
        BrowserResource.__init__(self)
        self.resourceType = resourceType.Redirect
        self.redirectTo = None


class StreamResource(RemoteResource):
    def __init__(self) -> None:
        super().__init__()
        self.resourceType = resourceType.Stream
        self.timeout = None
        self.bufferSize = None
        self.connectTimeout = None
        self.downloadRate = None
        self.uploadRate = None


class AccessControlOptions:
    class AllowedAlgorithms:
        UNKNOWN = -1
        GOST = 0
        OTHER = 1
        ANY = 2

    def __init__(self) -> None:
        self.dateAny = None
        self.timeAny = None

        self.startDate = None
        self.endDate = None

        self.weekDays = []  # type: tp.List[bool]

        self.startTime = None
        self.endTime = None

        self.algorithms = 0


class ACLSetBase:
    def __init__(self) -> None:
        self.ACLs = []  # type: tp.List[ACL]
        self.Resources = []  # type: tp.List[int]
        self.options = None  # type: tp.Optional[AccessControlOptions]


class DynamicTunnelRulesRD:
    def __init__(self) -> None:
        self.routingDomain = None  # routing domain id or None for default
        self.rules = []  # type: tp.List[DynamicTunnelRule]


class DynamicTunnelRule(ACLSetBase):
    def __init__(self) -> None:
        self.Interfaces = []  # type: tp.List[str]
        super().__init__()


class ACL:
    def __init__(self) -> None:
        self.type = None
        self.name = None
        self.combinedType = None
        self.AccessGroups = None
        self.config_contents = {}  # type: tp.Any


class ACLSet(ACLSetBase):
    pass


class LDAPServer:
    def __init__(self) -> None:
        self.name = None
        self.bind_uri = None
        self.bind_user = None
        self.bind_password = None
        self.group_base_dn = None
        self.user_base_dn = None
        self.server_type = None
        self.filter_groups = None
        self.filter_user_by_username = None
        self.filter_user_by_attribute = None
        self.filter_user_groups = None
        self.filter_password_expiry = None
        self.allow_password_expiration_check = None


class RadiusServer:
    def __init__(self) -> None:
        self.name = None
        self.address = None
        self.port = None
        self.secret = None


def initialize(config_file) -> 'ConfigurationManager':
    return ConfigurationManager(config_file)


# pylint:disable=global-at-module-level
global cnfMgr


class ConfigurationManager:
    serverCnf = None  # type: ServerConfig
    config_file = ''
    json_data = {}  # type: tp.Dict[str, tp.Any]

    def __init__(self, config_file: str = Constants.CONFIG_CURRENT_CNF_FNAME) -> None:
        self.config_file = config_file
        self.serverCnf = ServerConfig()

    def getSiteFullHost(self, site: PortalBase) -> str:
        if isinstance(site, HTTPPortal):
            return site.serverName + ':' + str(site.listenPort)
        if isinstance(site, StreamPortal):
            return ':' + str(site.listenPort)

        raise RuntimeError("Unknown portal type:" + str(type(site)))

    def getSite(self, host: str) -> HTTPPortal:
        # first normalize hostname to one format: 'name:port'
        # only way we can receive hostname without the port attached is if port is 443
        if ':' not in host:
            host = host + ':443'
        for site in self.serverCnf.sites:
            ## @todo Handle case-insensentetive matching.
            if isinstance(site, HTTPPortal):
                site_host = self.getSiteFullHost(site)
                if site_host == host:
                    return site

        raise LookupError('No portal listening at %s.' % (host))

    def getSiteTunnel(self, host: str) -> tp.Optional[DynamicTunnel]:
        return self.getSite(host).tunnel

    def parseConfigFile(self) -> None:
        try:
            with open(self.config_file) as json_file:
                json_str = json_file.read()
            self.json_data = json.loads(json_str)
            self.parseGeneralSettings()
            self.serverCnf.cluster = self.parseCluster()
            self.serverCnf.sites = self.parseSites()
        except KeyError as e:
            msg = "Invalid configuration file: '" + str(e) + "' is absent"
            logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise
        except Exception as e:
            msg = "Unable to parse configuration"
            logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise ValueError(("Unable to parse configuration: %s." % str(e)))

    def parseGeneralSettings(self) -> bool:
        logInfo(Constants.PKI_SUPERUSER, 'Parsing general settings', '...')
        version = self.json_data['Version']
        if '1' != version:
            raise TypeError("Version '1' of config file expected, while '" + version + "' found.")
        srvCnf = self.json_data['ServerConfig']
        try:
            self.serverCnf.cluster_st = srvCnf["Cluster"]
            self.serverCnf.site_st = srvCnf["Site"]
            self.serverCnf.WorkerProcesses = srvCnf["WorkerProcesses"]
            self.serverCnf.accessLogFormat = srvCnf["accessLogFormat"]
            self.serverCnf.enableDebugLog = srvCnf["enableDebugLog"]
            self.serverCnf.LUADisableCashe = srvCnf["LUADisableCashe"]
            self.serverCnf.backendAddr = srvCnf["backendAddr"]
            self.serverCnf.backendPort = srvCnf["backendPort"]
            self.serverCnf.directoryServiceProcessingThreads = srvCnf["directoryServiceProcessingThreads"]
            self.serverCnf.backendLogMaxLevel = srvCnf["BackendLogMaxLevel"]
            self.serverCnf.vpnProcessingThreads = srvCnf["vpnProcessingThreads"]
            self.serverCnf.vpnTunnelThreads = srvCnf["vpnTunnelThreads"]
            self.serverCnf.cookieSeed = srvCnf["cookieSeed"]
            self.serverCnf.cookiePubKey = srvCnf["cookiePubKey"]
            self.serverCnf.sessionSeed = srvCnf["sessionSeed"]
            self.serverCnf.sessionPubKey = srvCnf["sessionPubKey"]
            self.serverCnf.sessionParkTimeMinutes = srvCnf["sessionParkTimeMinutes"]
            self.serverCnf.sessionAbortTimeMinutes = srvCnf["sessionAbortTimeMinutes"]
            self.serverCnf.sessionAbsoluteTimeout = srvCnf["sessionAbsoluteTimeout"]
            self.serverCnf.sessionExtraAuthTimeMinutes = srvCnf["sessionExtraAuthTimeMinutes"]
            self.serverCnf.sessionConnectionTimeMinutes = srvCnf["sessionConnectionTimeMinutes"]
            self.serverCnf.sessionStorageSize = srvCnf["sessionStorageSize"]
            self.serverCnf.templateRoot = srvCnf["templateRoot"]
            self.serverCnf.forwardSyslogLogs = srvCnf["forwardSyslogLogs"]
            if 'LDAPServers' in srvCnf:
                for ldap_dict in srvCnf['LDAPServers']:
                    ldap_server = LDAPServer()
                    ldap_server.name = ldap_dict['name']
                    ldap_server.bind_uri = ldap_dict['bindURI']
                    ldap_server.bind_user = ldap_dict['bindUser']
                    ldap_server.bind_password = ldap_dict['bindPassword']
                    ldap_server.group_base_dn = ldap_dict['baseDN']
                    ldap_server.user_base_dn = ldap_dict['userBaseDN']
                    ldap_server.server_type = ldap_dict['ldapServerType']
                    ldap_server.filter_groups = ldap_dict['groupsSearchFilter']
                    ldap_server.filter_user_by_username = ldap_dict['userByUsernameFilter']
                    ldap_server.filter_user_by_attribute = ldap_dict['userByAttributeFilter']
                    ldap_server.filter_user_groups = ldap_dict['userGroupsFilter']
                    ldap_server.filter_password_expiry = ldap_dict['passwordExpiryFilter']
                    ldap_server.allow_password_expiration_check = ldap_dict['allowPswdExpirationCheck']
                    self.serverCnf.ldapServers.append(ldap_server)

            # DNS Settings
            self.serverCnf.DNSServer = srvCnf.get("DNSServer", None)
            self.serverCnf.DNSSearchDomain = srvCnf.get("DNSSearchDomain", None)
            # NTP servers list
            self.serverCnf.NTPServers = srvCnf.get("NTPServer", None)
            # Syslog servers list
            self.serverCnf.SyslogServer = srvCnf["SyslogServer"]
            # enable socket sharding
            self.serverCnf.enableSocketSharding = srvCnf.get('enableSocketSharding', False)
            # use Syslog for Tarantool
            self.serverCnf.useSyslogForTarantool = srvCnf.get('useSyslogForTarantool', False)
            # limit log file sizes
            self.serverCnf.logNonblock = srvCnf.get('logNonblock', False)
            self.serverCnf.CDPCheckPeriod = srvCnf.get('CdpCheckPeriod')
            self.serverCnf.CDPs = srvCnf.get('CDPs')
            self.serverCnf.radiusServers = self.parseRadius()
            self.serverCnf.replicationSyncLag = srvCnf.get('replicationSyncLag', 40)
            self.serverCnf.secure_headers_pass = srvCnf.get("secure_headers_pass", '')
            self.serverCnf.secure_headers_enabled = srvCnf.get("secure_headers_enabled", False)
            self.serverCnf.secure_encryption_enabled = srvCnf.get("secure_encryption_enabled", False)
            self.serverCnf.login_portal_tnt_index_enabled = srvCnf.get("login_portal_tnt_index_enabled", False)

        except KeyError as e:
            msg = "Invalid configuration file: '" + str(e) + "' is absent"
            logErr(Constants.PKI_SUPERUSER, 'Parsing general settings', 'Failed: ' + str(e))
            raise ValueError(msg)

        logInfo(Constants.PKI_SUPERUSER, 'Parsing general settings', 'OK')

        return True

    def parseRadius(self) -> tp.List[RadiusServer]:
        logInfo(Constants.PKI_SUPERUSER, 'Parsing RADIUS servers', '...')
        servCnfData = self.json_data['ServerConfig']
        if 'RadiusServers' in servCnfData:
            parsed = []
            for rad_info in servCnfData['RadiusServers']:
                rad_server = RadiusServer()
                try:
                    rad_server.name = rad_info['name']
                    rad_server.address = rad_info['Address']
                    rad_server.port = rad_info['Port']
                    rad_server.secret = rad_info['Secret']
                except KeyError as e:
                    msg = 'Invalid configuration file: \'%s\' is missing' % str(e)
                    logErr(Constants.PKI_SUPERUSER, 'Parsing RADIUS server', 'Failed: ' + msg)
                    raise ValueError(msg)
                parsed.append(rad_server)
            logInfo(Constants.PKI_SUPERUSER, 'Parsing RADIUS servers', 'OK')
            return parsed

        logInfo(Constants.PKI_SUPERUSER, 'Parsing RADIUS servers', 'Skipping')
        return []

    def parseAccessControlOptions(self, options_dict):
        options = AccessControlOptions()

        options.dateAny = options_dict['Date']['dateAny']
        options.startDate = options_dict['Date']['startDate']
        options.endDate = options_dict['Date']['endDate']

        options.timeAny = options_dict['Time']['timeAny']
        options.startTime = options_dict['Time']['startTime']
        options.endTime = options_dict['Time']['endTime']

        options.weekDays = [
            options_dict['mon'],
            options_dict['tue'],
            options_dict['wed'],
            options_dict['thu'],
            options_dict['fri'],
            options_dict['sat'],
            options_dict['sun']
        ]

        options.algorithms = options_dict['allowedAlgorithms']

        return options

    def parseDynamicTunnel(self, tunnelDict, ACLSetsDict, isTLSOffload):
        """
        parse dynamic tunnel settings and ACL sets from tunnelDict. if tunnelDict is None, return None
        :param tunnelDict: dynamic tunnel info, dict
        :param ACLSetsDict: dynamic tunnel aclsets, list of dicts
        :return: DynamicTunnel object or None
        """
        logInfo(Constants.PKI_SUPERUSER, 'Parsing dynamic tunnel settings & rules', '...')

        if not tunnelDict:
            logInfo(Constants.PKI_SUPERUSER, 'Parsing dynamic tunnel settings & rules', 'Skipping')
            return None

        tunnel = self.parseResource(tunnelDict)
        for aclset_json in ACLSetsDict:
            aclset = DynamicTunnelRulesRD()
            aclset.routingDomain = aclset_json['RoutingDomain']
            for rule_dict in aclset_json['ACLSets']:
                rule = DynamicTunnelRule()
                for acl_dict in rule_dict['ACLs']:
                    rule.ACLs.append(self.parseACL(acl_dict))
                rule.Resources = [(net['Network'], net['Netmask']) for net in rule_dict['Resources']]
                rule.Interfaces = rule_dict.get('ifaces')
                if not isTLSOffload:
                    rule.options = self.parseAccessControlOptions(rule_dict['options'])
                aclset.rules.append(rule)
            tunnel.ACLSets.append(aclset)
        logInfo(Constants.PKI_SUPERUSER, 'Parsing dynamic tunnel settings & rules', 'OK')
        return tunnel

    def parseACLSets(self, aclsets, isTLSOffload):
        res = []
        for aclset_dict in aclsets:
            aclset = ACLSet()
            for acl_dict in aclset_dict['ACLs']:
                aclset.ACLs.append(self.parseACL(acl_dict))
            if not isTLSOffload:
                aclset.options = self.parseAccessControlOptions(aclset_dict['options'])
            aclset.Resources = aclset_dict['Resources']
            res.append(aclset)

        return res

    # Config for client.
    def dumpClnTunnelResourceHeader(self, host, userTunRes):
        resTunStr = {}
        uri = "wss://" + host + "/" + userTunRes['name'] + "/"
        resTunStr["RemoteURI"] = uri

        # tunnels don't have userVisibleName and Description, so now we pass suffix
        # but actually, these fields are deprecated
        resTunStr["Name"] = userTunRes['name']
        resTunStr["Description"] = userTunRes['name']

        resTunStr["grant_start_time"] = userTunRes['grant_start_time']
        resTunStr["grant_end_time"] = userTunRes['grant_end_time']

        if resourceType.StaticTunnel == userTunRes['type']:
            resTunStr["LocalPort"] = userTunRes['tunnel_resource']['clientLocalPort']

        if userTunRes['tunnel_resource']['OnTunnelUp'] is not None:
            resTunStr["OnTunnelUp"] = userTunRes['tunnel_resource']['OnTunnelUp']

        return resTunStr

    def dumpClnDynTunnelResource(self, userTunRes, headerStr, clientIP, addInternalFields):
        headerStr["MTU"] = userTunRes['tunnel_resource']['MTU']
        headerStr["DNSs"] = userTunRes['tunnel_resource']['DNSs']
        headerStr["DomainName"] = userTunRes['tunnel_resource']['DomainName']
        headerStr["SearchDomains"] = userTunRes['tunnel_resource']['SearchDomains']
        headerStr["Subnets"] = userTunRes['tunnel_resource']['Subnets']
        headerStr["GatewayAddress"] = userTunRes['tunnel_resource']['GatewayAddress']
        headerStr["ClientAddress"] = clientIP
        headerStr["Netmask"] = userTunRes['tunnel_resource']['Netmask']
        if addInternalFields:
            headerStr["RoutingDomain"] = userTunRes['tunnel_resource']['RoutingDomain']
            headerStr['ProxyARPInterfaces'] = userTunRes['tunnel_resource']['Interfaces']
        return headerStr

    # Config for client.
    def dumpClnTunnelConfig(self, host, userTunRes, clientIP, addInternalFields) -> str:
        jsonData = {"Version": "1", "TCPTunnels": [], "IPTunnels": [],
                    "GateAddresses": []}  # type: tp.Dict[str, tp.Any]

        if self.serverCnf.cluster.externalIP:
            jsonData["GateAddresses"] = self.serverCnf.cluster.externalIP
        resTunIt = iter(userTunRes)
        for resTun in resTunIt:
            if resourceType.StaticTunnel == resTun['type']:
                resTunStr = self.dumpClnTunnelResourceHeader(host, resTun)
                jsonData["TCPTunnels"].append(resTunStr)
            elif resourceType.DynamicTunnel == resTun['type']:
                resTunStr = self.dumpClnTunnelResourceHeader(host, resTun)
                resTunStr = self.dumpClnDynTunnelResource(resTun, resTunStr, clientIP, addInternalFields)
                jsonData["IPTunnels"].append(resTunStr)
            else:
                pass

        s = json.dumps(jsonData, indent=2, sort_keys=True)
        return s

    def dumpWebResource(self, res_obj: tp.Any) -> tp.Dict[str, tp.Any]:
        result = {}
        result["Name"] = res_obj['name']
        result["Icon"] = res_obj['icon']
        result["UserVisibleName"] = res_obj['userVisibleName']
        result["UserVisibleDescription"] = res_obj['userVisibleDescription']
        if res_obj["type"] == resourceType.Web:
            result["PortalLink"] = res_obj['portalLink']
        return result

    def dumpUserResources(self, userRes: tp.List[tp.Any]) -> str:
        jsonData = {"Version": "1", "Resources": []}  # type: tp.Dict[str, tp.Any]
        for res in iter(userRes):
            resStr = self.dumpWebResource(res)
            jsonData["Resources"].append(resStr)
        s = json.dumps(jsonData, indent=2, sort_keys=True)
        return s

    def parseCluster(self) -> Cluster:
        logInfo(Constants.PKI_SUPERUSER, 'Parsing cluster', '...')
        cluster_obj = Cluster()
        try:
            cluster_obj.tnt_addr = self.serverCnf.cluster_st['tnt_address']
            cluster_obj.tnt_port = self.serverCnf.cluster_st['tnt_port']
            cluster_obj.healthcheck_address = self.serverCnf.cluster_st.get('healthcheck_address')
            cluster_obj.tnt_replicator_passwd = self.serverCnf.cluster_st['tnt_replicator_password']
            cluster_obj.otherNodes = self.serverCnf.cluster_st['otherNodes']
            cluster_obj.externalIP = self.serverCnf.cluster_st['externalIP']
            cluster_obj.selfNodeID = self.serverCnf.cluster_st['selfNodeID']
            cluster_obj.selfCodename = self.serverCnf.cluster_st['selfCodename']
            cluster_obj.selfNodeUniqueID = self.serverCnf.cluster_st['selfNodeUniqueID']
            cluster_obj.nodes = self.parseClusterNodes(self.serverCnf.cluster_st['Nodes'])
            cluster_obj.health_check_ref_time = self.serverCnf.cluster_st['health_check_ref_time']
            # VPN Settings
            cluster_obj.vpn_balancing = self.parseClusterVPNBalancing(self.serverCnf.cluster_st['VPNBalancing'])

            cluster_obj.allowIPsec = self.serverCnf.cluster_st.get('license', {}).get('allowIPsec', False)

            cluster_obj.ipsecOptions, cluster_obj.ipsecCommunities = self.parseIPSec(
                self.serverCnf.cluster_st['IPSecGateways'])
            cluster_obj.dpdkCores = self.serverCnf.cluster_st.get('dpdkCores', 1)
            cluster_obj.dpdkSchedulerCores = self.serverCnf.cluster_st.get('dpdkSchedulerCores', 1)
            cluster_obj.dpdkEnergySaving = self.serverCnf.cluster_st.get('dpdkEnergySaving', False)
        except KeyError as e:
            msg = "Invalid configuration file: '" + str(e) + "' is absent"
            logInfo(Constants.PKI_SUPERUSER, 'Parsing cluster', msg)
            raise ValueError(msg)

        logInfo(Constants.PKI_SUPERUSER, 'Parsing cluster', 'OK')

        return cluster_obj

    def parseClusterNodes(self, nodes_list_st: tp.Any) -> tp.List[Node]:
        nodes_list = []
        try:
            for node_st in nodes_list_st:
                node = Node()
                node.nodeID = node_st['ID']
                node.uniqueID = node_st['uniqueID']
                node.codename = node_st['codename']
                node.ip_ranges = self.parseIP_ranges(node.nodeID, node_st['ip_range'])
                nodes_list.append(node)

        except ValueError as e:
            msg = "Error parsing Nodes list"
            print(msg + ": " + str(e))
            logCrit(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        except TypeError as e:
            msg = "Error parsing Nodes list"
            print(msg + ": " + str(e))
            logCrit(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        return nodes_list

    def parseClusterVPNBalancing(self, vpn_balancing_st: tp.Any) -> VPNBalancing:
        try:
            vpn_balancing = VPNBalancing()
            # VPN Settings
            vpn_balancing.vpnBalancingType = vpn_balancing_st['vpnBalancingType']
            # VPNBalancingType.RoutingOSFP + 1 because range() func doesn't include the right limit
            if (vpn_balancing.vpnBalancingType < VPNBalancingType.NOT_USED) or (
                    vpn_balancing.vpnBalancingType > VPNBalancingType.ROUTING_OSPF):
                msg = "Unrecognized 'VPN Balancing Type' attribute value"
                logCrit(Constants.PKI_SUPERUSER, msg, str(vpn_balancing.vpnBalancingType))
                raise ValueError(
                    "Unrecognized 'VPN Balancing Type' attribute value: " + str(vpn_balancing.vpnBalancingType))

            if vpn_balancing.vpnBalancingType == VPNBalancingType.ROUTING_OSPF:
                vpn_balancing.internalIface = vpn_balancing_st['internalIface']
                vpn_balancing.hostname = vpn_balancing_st['hostname']
                vpn_balancing.password = vpn_balancing_st['password']
                vpn_balancing.router_id = vpn_balancing_st['router_id']
                vpn_balancing.net_address = vpn_balancing_st['net_address']
                vpn_balancing.net_mask = vpn_balancing_st['net_mask']
                vpn_balancing.net_area = vpn_balancing_st['net_area']
                vpn_balancing.buffer_delay = vpn_balancing_st['buffer_delay']

        except ValueError as e:
            msg = "Error parsing VPN Balancing Settings"
            logCrit(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        except KeyError as e:
            msg = "Error parsing VPN Balancing Settings"
            logCrit(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        return vpn_balancing

    def parseIPSec(self, connectionsList: tp.List) -> tp.Tuple[tp.List[IPSecConnection], tp.Dict[str, IPSecCommunity]]:
        result = []
        ipsecCommunitiesFlatDict = {}

        for unparsedIPSecConnection in connectionsList:
            newConnection = IPSecConnection()
            newConnection.gatewaySettings = self.parseIPSecGateway(unparsedIPSecConnection)
            newConnection.communities = self.parseIPSecCommunities(unparsedIPSecConnection['communities'],
                                                                   newConnection.gatewaySettings)

            for community in newConnection.communities:
                if community.id not in ipsecCommunitiesFlatDict:
                    ipsecCommunitiesFlatDict[community.id] = community

            result.append(newConnection)

        return result, ipsecCommunitiesFlatDict

    def parseIPSecGateway(self, gatewayDict: tp.Dict) -> IPSecGateway:
        gateway = IPSecGateway()

        gateway.address = gatewayDict['address']
        gateway.certificate = gatewayDict.get('certificate')
        pskDict = gatewayDict.get('psk')
        if pskDict:
            gateway.psk = CertoolInteract.PSK.from_dict(pskDict)
        gateway.identifier = gatewayDict['identifier']
        gateway.identifierTypePrefix = IPSecIdentifierType.NAMES[int(gatewayDict['identifierType'])]

        return gateway

    def parseIPSecPolicies(self, this_gateway, unparsedPoliciesList: tp.List, community: IPSecCommunity) -> tp.List[IPSecPolicy]:
        policies = []
        otherGatewaysSet = {gateway.identifier for gateway in community.gateways}

        for unparsedPolicy in unparsedPoliciesList:
            policy = IPSecPolicy()

            policy.id = unparsedPolicy['id']

            leftSideGateways, rightSideGateways = set(unparsedPolicy['leftSideGateways']), set(
                unparsedPolicy['rightSideGateways'])
            if this_gateway.identifier in leftSideGateways or rightSideGateways.intersection(otherGatewaysSet):
                policy.leftSide = unparsedPolicy['leftSide']
                policy.rightSide = unparsedPolicy['rightSide']
            elif this_gateway.identifier in rightSideGateways or leftSideGateways.intersection(otherGatewaysSet):
                policy.leftSide = unparsedPolicy['rightSide']
                policy.rightSide = unparsedPolicy['leftSide']
            else:
                continue

            policy.leftSide = self.parseIPSecTrafficSelector(policy.leftSide)
            policy.rightSide = self.parseIPSecTrafficSelector(policy.rightSide)

            portFrom, portTo = unparsedPolicy.get('portFrom'), unparsedPolicy.get('portTo')
            if portFrom is not None:
                policy.portFrom = int(portFrom)
                if portTo is not None:
                    policy.portTo = int(portTo)

            policy.upperSpec = unparsedPolicy.get('upperSpec', [''])

            policies.append(policy)

        return policies

    def parseIPSecTrafficSelector(self, unparsedTS: tp.List[tp.Dict]) -> tp.List:
        parsedTS = []
        for selectorDict in unparsedTS:
            selector = selectorDict['address'] + '/' + str(selectorDict['prefixLen'])
            parsedTS.append(selector)

        return parsedTS

    def parseID(self, id):
        return 'community_{}'.format(id)

    def parseIPSecCommunities(self, unparsedCommunitiesList: tp.List, this_gateway: IPSecGateway) -> tp.List[
        IPSecCommunity]:
        result = []

        for unparsedCommunity in unparsedCommunitiesList:
            community = IPSecCommunity()
            center_gateway = None
            try:  # nosec - Try, Except, Pass
                center_gateway = self.parseIPSecGateway(unparsedCommunity["center"])
            except KeyError:
                pass
            unfiltered_gateways = [self.parseIPSecGateway(gateway) for gateway in unparsedCommunity['gateways']]
            community.gateways = [gateway for gateway in unfiltered_gateways if
                                  self.gateway_is_relevant(gateway,
                                                           this_gateway,
                                                           center_gateway)]
            community.id = self.parseID(unparsedCommunity['id'])
            community.cipherSuite = self.parseIPSecCipherSuite(unparsedCommunity['cipherSuite'])
            community.fragmentation = YesNoForceAccept.NAMES[unparsedCommunity['fragmentation']]
            community.dpdDelay = unparsedCommunity['dpdDelay']
            community.dpdTimeout = unparsedCommunity['dpdTimeout']
            community.authType = unparsedCommunity['authType']
            community.authTypeString = IPSecCommunityAuthType.NAMES[community.authType]
            community.policies = self.parseIPSecPolicies(this_gateway, unparsedCommunity['policies'], community)
            community.trustedCA = unparsedCommunity.get('trustedCA', [])
            community.intermediateCA = unparsedCommunity.get('intermediateCA', [])
            community.useLocalCRLOnly = unparsedCommunity['useLocalCRLOnly']

            result.append(community)

        return result

    @staticmethod
    def gateway_is_relevant(gateway: IPSecGateway, main_gateway: IPSecGateway,
                            center_gateway: tp.Optional[IPSecGateway]):
        if gateway == main_gateway:
            return False  # we're not estabilishing a connection with ourselves, this is not therapy
        elif not center_gateway:
            return True  # it's a mesh community
        elif center_gateway and center_gateway == main_gateway:
            return True  # the node we're on is the center for this star community
        elif center_gateway and center_gateway == gateway:
            return True  # this gateway is the center for the star community we're a satellite in
        else:
            return False  # this is a non-center star community gateway and same goes for the node we're on

    def parseIPSecCipherSuite(self, unparsedCipherSuite):
        cipherSuite = IPSecCipherSuite()

        cipherSuite.keyEncryptionAlgorithm = IPSecKeyEncryptionAlgorithm.NAMES[
            unparsedCipherSuite['keyEncryptionAlgorithm']]
        cipherSuite.dhGroupTransform = int(unparsedCipherSuite['dhGroupTransform'])
        cipherSuite.dhGroupTransform_str = IPSecDHGroupTransform.NAMES[cipherSuite.dhGroupTransform]
        cipherSuite.hashAlgorithm = IPSecHashAlgorithm.NAMES[unparsedCipherSuite['hashAlgorithm']]
        cipherSuite.rekeyTimeIKEMinutes = int(unparsedCipherSuite['rekeyTimeIKEMinutes'])
        cipherSuite.reauthTimeMinutes = int(unparsedCipherSuite.get('reauthTimeMinutes', 4320))

        cipherSuite.espEncryptionAlgorithm = IPSecKeyEncryptionAlgorithm.NAMES[
            unparsedCipherSuite['espEncryptionAlgorithm']]
        cipherSuite.pfsTransform = int(unparsedCipherSuite['pfsTransform'])
        cipherSuite.pfsTransform_str = IPSecDHGroupTransform.NAMES[cipherSuite.pfsTransform]
        cipherSuite.rekeyTimeESPSeconds = int(unparsedCipherSuite['rekeyTimeESPSeconds'])
        cipherSuite.rekeyGigabytes = int(unparsedCipherSuite['rekeyGigabytes'])
        cipherSuite.rekeyMegaPackets = int(unparsedCipherSuite['rekeyMegaPackets'])
        cipherSuite.rekeyFailedPackets = int(unparsedCipherSuite['rekeyFailedPackets'])
        cipherSuite.replayWindow = int(unparsedCipherSuite['replayWindow'])

        return cipherSuite

    def parseIP_ranges(self, ownNodeID: str, IP_ranges_st: tp.Any) -> tp.List[IP_range]:
        IP_ranges = []
        try:
            for IP_range_el in IP_ranges_st:
                r = IP_range()
                r.from_dict(ownNodeID, IP_range_el)
                IP_ranges.append(r)

        except ValueError as e:
            msg = "Error parsing IP ranges list"
            print(msg + ": " + str(e))
            logCrit(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        except TypeError as e:
            msg = "Error parsing IP ranges list"
            print(msg + ": " + str(e))
            logCrit(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        return IP_ranges

    def parseSites(self) -> tp.List[PortalBase]:
        logInfo(Constants.PKI_SUPERUSER, 'Parsing sites', '...')
        sites = self.serverCnf.site_st

        if len(sites) <= 0:
            logCrit(Constants.PKI_SUPERUSER, 'Parsing sites', 'Failed: no sites')
            return []

        result = []  # type: tp.List[PortalBase]

        try:
            for site in sites:
                site_obj = None  # type: tp.Union[None, HTTPPortal, StreamPortal]
                if site['type'] == siteType.HTTP:
                    site_obj = HTTPPortal()
                elif site['type'] == siteType.STREAM:
                    site_obj = StreamPortal()
                else:
                    raise ValueError('Unknown portal type: ' + str(site['type']))

                site_obj.name = site['name']
                site_obj.listenPort = site['listenPort']
                site_obj.listenIfaces = site.get('listenIfaces')
                site_obj.usePortalLocalCRLOnly = site['usePortalLocalCRLOnly']

                site_obj.ng_auth_type = site['authType']

                # self.isCertListEmpty(site['siteCredentialsCA'], "Credentials CA Certificates")

                if site_obj.useTLS():
                    self.isCertListEmpty(site['ServerCredentials']['Credentials'], "Server Credentials")
                    site_obj.siteCredentialsCA = site.get('siteCredentialsCA', [])
                    site_obj.siteIntermediateCA = site.get('siteIntermediateCA', [])
                    site_obj.siteTrustedCA = site.get('siteTrustedCA', [])
                    site_obj.ServerCredentials = site['ServerCredentials']['Credentials']
                    site_obj.allowedTLSVersions = site['ServerCredentials']['allowedTLSVersions']

                site_obj.preferServerCiphers = site['preferServerCiphers']
                site_obj.checkCertInCRL = site['checkCertInCRL']
                site_obj.clientCertVerifyDepth = site['clientCertVerifyDepth']

                site_obj.enablePROXYProtocol = site.get('enablePROXYProtocol')

                if isinstance(site_obj, HTTPPortal):
                    site_obj.ldap_server_name = site.get('LDAPServerName', None)
                    if site_obj.ldap_server_name is not None and all(site_obj.ldap_server_name != ldap_server.name
                                                                     for ldap_server in self.serverCnf.ldapServers):
                        raise ValueError(f'Unable to use LDAP that does not appear in config '
                                         f'{site_obj.ldap_server_name}')

                    site_obj.isSingleWebResource = site['isSingleWebResource']
                    site_obj.enableLargeBuffers = site.get("enableLargeBuffers", False)
                    site_obj.allowUnsafeURLs = site.get("allowUnsafeURLs", False)
                    site_obj.allowAnonVPN = site.get("allowAnonVPN", False)
                    site_obj.allowAllHTTPMethods = site.get("allowAllHTTPMethods", False)
                    site_obj.disableExtraSecurityHeaders = site.get("disableExtraSecurityHeaders", False)
                    site_obj.serverName = site['serverName'].lower()
                    site_obj.redirectHTTP2HTTPS = site['redirectHTTP2HTTPS']
                    site_obj.clientMaxBodySize = site['clientMaxBodySize']

                    site_obj.Resources = self.parseResources(site['BrowserResources'])  # type: ignore
                    site_obj.aclsets = self.parseACLSets(site['BrowserACLSets'], site_obj.isTLSOffload())

                    site_obj.useRadius = site['useRadius']
                    site_obj.radius_server_name = site.get('RadiusServerName', None)
                    if site_obj.useRadius and site_obj.radius_server_name is None:
                        raise ValueError(f'Unable to use Radius without assigned Radius server {site_obj.name}')
                    if site_obj.useRadius and all(site_obj.radius_server_name != radius_server.name
                                                  for radius_server in self.serverCnf.radiusServers):
                        raise ValueError(f'Unable to use Radius that does not appear in config '
                                         f'{site_obj.radius_server_name}')

                    if site_obj.useRadius:
                        site_obj.requestPassword = site['requestPassword']
                        site_obj.requestOTP = site['requestOTP']
                        site_obj.requestOTPPIN = site['requestOTPPIN']
                    else:
                        site_obj.requestPassword = True
                        site_obj.requestOTP = False
                        site_obj.requestOTPPIN = False

                    site_obj.useHTTP2 = site['useHTTP2']
                    site_obj.keepaliveRequests = site['keepaliveRequests']
                    site_obj.clientHeaderTimeout = site['clientHeaderTimeout']
                    site_obj.keepaliveTime = site['keepaliveTime']

                    site_obj.tunnel = self.parseDynamicTunnel(site.get('DynamicTunnel'),
                                                              site.get('DynamicTunnelACLSets'),
                                                              site_obj.isTLSOffload())

                    site_obj.allowPasswordChange = site['allowPasswordChange']
                    site_obj.passwordChangeWarningDays = site['passwordChangeWarningDays']
                    site_obj.passwordChangeRequiredDays = site['passwordChangeRequiredDays']
                    site_obj.sessionsPerUserLimit = site['sessionsPerUserLimit']
                elif isinstance(site_obj, StreamPortal):
                    site_obj.upstream = self.parseResource(site['Upstream'], (resourceType.Stream,))  # type: ignore

                result.append(site_obj)

        except ValueError as e:
            print("Error parsing sites: " + str(e))
            logCrit(Constants.PKI_SUPERUSER, 'Parsing sites', 'Failed: ' + str(e))
            raise

        except TypeError as e:
            print("Error parsing sites: " + str(e))
            logCrit(Constants.PKI_SUPERUSER, 'Parsing sites', 'Failed: ' + str(e))
            raise

        logInfo(Constants.PKI_SUPERUSER, 'Parsing sites', 'OK')
        return result

    def isCertListEmpty(self, cert_list: tp.List[tp.Any], text: str) -> None:
        if not cert_list:
            msg = text + " list can not be empty"
            logErr(Constants.PKI_SUPERUSER, msg, None)
            raise ValueError(msg)

    def parseResources(self, resources: tp.Any) -> tp.Union[tp.List[ResourceBase], ResourceBase]:
        try:
            if isinstance(resources, list):
                result = []
                for res_dict in resources:
                    result.append(self.parseResource(res_dict))
            else:
                result = self.parseResource(resources)  # type: ignore
            # end for res_desc in res_iter:
        except ValueError as e:
            print("Failed to parse resource: " + str(e))
            logErr(Constants.PKI_SUPERUSER, 'Parsing resources', 'Failed: ' + str(e))
            raise

        except TypeError as e:
            print("Failed to parse resource: " + str(e))
            logErr(Constants.PKI_SUPERUSER, 'Parsing resources', 'Failed: ' + str(e))
            raise

        logInfo(Constants.PKI_SUPERUSER, 'Parsing all resources', 'OK')

        return result

    def parseResource(self, res_dict: tp.Dict[str, tp.Any],
                      expected_types: tp.Any = resourceType.AllowedValues) -> ResourceBase:
        if res_dict.get('resourceType') not in expected_types:
            raise ValueError('Unexpected resource type: ' + str(res_dict.get('resourceType')))
        resource = None  # type: tp.Union[None, WebResource, GrpcResource, RedirectResource, StreamResource, DynamicTunnel, StaticTunnel]
        if res_dict['resourceType'] == resourceType.Web:
            resource = WebResource()
        elif res_dict['resourceType'] == resourceType.gRPC:
            resource = GrpcResource()
        elif res_dict['resourceType'] == resourceType.Redirect:
            resource = RedirectResource()
        elif res_dict['resourceType'] == resourceType.Stream:
            resource = StreamResource()
        elif res_dict['resourceType'] == resourceType.DynamicTunnel:
            resource = DynamicTunnel()
        elif res_dict['resourceType'] == resourceType.StaticTunnel:
            resource = StaticTunnel()
        else:
            raise ValueError('Unknown resource type: ' + str(res_dict['resourceType']))

        resource.name = res_dict['suffix']
        resource.resourceType = res_dict['resourceType']

        # fill common fields for groups of resources
        if isinstance(resource, RemoteResource):
            resource.useHTTPS = res_dict['useHTTPS']
            resource.useLocalCRLOnly = res_dict['useLocalCRLOnly']
            resource.suppressHostHeader = res_dict['suppressHostHeader']
            resource.Credentials = res_dict.get('Credentials', {})
            if resource.Credentials is not None:
                resource.allowedTLSVersions = self.parseResAllowedTLSVersions(resource.Credentials)
            resource.resCredentialsCA = res_dict.get('resCredentialsCA', {})
            resource.resIntermediateCA = res_dict.get('resIntermediateCA', {})
            resource.resTrustedCA = res_dict.get('resTrustedCA', {})
            resource.protocol = res_dict.get('protocol', '')
            if isinstance(resource, WebResource) and resource.protocol not in protocolType.AllowedWebValues:
                raise ValueError("Unknown protocol type: " + str(resource.protocol))
            if isinstance(resource, GrpcResource) and resource.protocol not in protocolType.AllowedGRPCValues:
                raise ValueError("Unknown protocol type: " + str(resource.protocol))
            resource.useSNI = res_dict.get('useSNI', False)
            if resource.useHTTPS != TrustedHTTPSType.NO:
                resource.useSNI = True
            elif resource.useSNI and resource.protocol not in (protocolType.https, protocolType.grpcs):
                resource.useSNI = False
            resource.path = res_dict.get('path', "")
            resource.hostname = res_dict.get('hostname')
            if 'Upstream' in res_dict:  # if balancing backends is necessary
                resource.upstream = self.parseUpstream(res_dict['Upstream'])

        if isinstance(resource, BrowserResource):
            resource.hidden = res_dict['hidden']
            resource.userVisibleName = res_dict['userVisibleName']
            resource.userVisibleDescription = res_dict['userVisibleDescription']
            resource.icon = res_dict['icon']

        if isinstance(resource, Tunnel):
            resource.serverLocalPort = res_dict['serverLocalPort']
            resource.serverLocalIP = res_dict['serverLocalIP']
            resource.OnTunnelUp = res_dict['onTunnelUp']

        # fill fields for separate resource types
        if isinstance(resource, WebResource):
            resource.proxyProtocol = res_dict['proxyProtocol']
            resource.readTimeout = res_dict['readTimeout']
            resource.writeTimeout = res_dict['writeTimeout']
            resource.sendTimeout = res_dict['sendTimeout']
            resource.keepaliveTimeout = res_dict.get('keepaliveTimeout', 75)
            resource.portalLink = res_dict['portalLink']
            resource.URLRewriteTypes = res_dict['URLRewriteTypes']
            resource.tlsCaching = res_dict['tlsCaching']
            resource.URLRewriteRules = res_dict['URLRewriteRules']
            resource.LocationRewriteRule = res_dict['LocationRewriteRule']
            resource.CookieDomainRewrite = res_dict['CookieDomainRewriteRule']
            resource.StaticHeaders = res_dict.get('StaticHeaders')
            resource.DynamicHeaders = res_dict.get('DynamicHeaders')
            resource.allowBuffering = res_dict['allowBuffering']

        elif isinstance(resource, GrpcResource):
            resource.connectTimeout = res_dict['connectTimeout']
            resource.bufferSize = res_dict['bufferSize']
            resource.interceptErrors = res_dict['interceptErrors']
            resource.readTimeout = res_dict['readTimeout']
            resource.writeTimeout = res_dict['writeTimeout']
            resource.sendTimeout = res_dict['sendTimeout']
            resource.keepaliveTimeout = res_dict.get('keepaliveTimeout', 75)
            resource.StaticHeaders = res_dict.get('StaticHeaders')
            resource.DynamicHeaders = res_dict.get('DynamicHeaders')

        elif isinstance(resource, RedirectResource):
            resource.redirectTo = res_dict['redirectTo']

        elif isinstance(resource, StreamResource):
            resource.timeout = res_dict['timeout']
            resource.bufferSize = res_dict['bufferSize']
            resource.connectTimeout = res_dict['connectTimeout']
            resource.downloadRate = res_dict['downloadRate'] * 1024
            resource.uploadRate = res_dict['uploadRate'] * 1024

        elif isinstance(resource, DynamicTunnel):
            resource.MTU = res_dict['MTU']
            resource.interface = res_dict['interface']
            resource.domainName = res_dict['domainName']
            resource.netmask = res_dict['netmask']
            resource.gatewayAddress = res_dict['gatewayAddress']
            resource.searchDomains = res_dict['searchDomains']
            resource.ClientAddress = res_dict['clientAddress']
            resource.DNSs = res_dict['DNSs']

        elif isinstance(resource, StaticTunnel):
            resource.clientLocalPort = res_dict['clientLocalPort']
            resource.resourceIP = res_dict['resourceIP']
            resource.resourcePort = res_dict['resourcePort']

        logInfo(Constants.PKI_SUPERUSER, 'Parsing one resource', 'OK')

        return resource

    def parseUpstream(self, upstr_dict: tp.Dict[str, tp.Any]) -> Upstream:
        upstream = Upstream()
        backend_dicts = upstr_dict['Backends']
        upstream.upstream_name = upstr_dict['upstream_name']
        upstream.keepalive = upstr_dict.get('keepalive', 1000)
        upstream.balance_method = upstr_dict['balance_method']
        upstream.key = upstr_dict['key']
        upstream.consistent = upstr_dict['consistent']
        for backend_dict in backend_dicts:
            upstream.backends.append(self.parseBackend(backend_dict, upstream.balance_method))
        return upstream

    def parseBackend(self, backend_dict: tp.Dict[str, tp.Any], balance_method: int) -> Backend:
        backend = Backend()
        backend.address = backend_dict['address']
        backend.down = backend_dict['down']
        backend.max_conns = backend_dict['max_conns']
        backend.max_fails = backend_dict['max_fails']
        backend.fail_timeout = backend_dict['fail_timeout']
        if balance_method in balancingMethods.weight_allowed:
            backend.weight = backend_dict['weight']
        if balance_method in balancingMethods.backup_allowed:
            backend.backup = backend_dict['backup']
        return backend

    def parseACL(self, acl_st: tp.Any) -> ACL:
        logInfo(Constants.PKI_SUPERUSER, 'Parsing ACL', '...')
        try:
            acl_obj = ACL()

            acl_obj.type = acl_st["type"]
            acl_obj.name = acl_st["name"]

            if ACL_type.LDAPGroup == acl_obj.type:
                acl_obj.combinedType = acl_st["CombinedType"]
                acl_obj.AccessGroups = acl_st["AccessGroups"]
                if acl_obj.combinedType != CombinedType.OR and acl_obj.combinedType != CombinedType.AND:
                    raise ValueError('Unknown value for CombinedType type: ' + str(acl_obj.combinedType))
            elif ACL_type.CertFields == acl_obj.type:
                acl_obj.config_contents = acl_st['OID_pairs']
            else:
                raise ValueError('Unknown value for ACL type: ' + str(acl_obj.type))

            logInfo(Constants.PKI_SUPERUSER, 'Parsing ACL', 'OK')

            return acl_obj

        except ValueError as e:
            print("Failed to parse ACL: " + str(e))
            logErr(Constants.PKI_SUPERUSER, 'Parsing ACL', 'Failed: ' + str(e))
            raise

        except TypeError as e:
            print("Failed to parse ACL: " + str(e))
            logErr(Constants.PKI_SUPERUSER, 'Parsing ACL', 'Failed: ' + str(e))
            raise

    def parseACLSet(self, aclset_st: tp.Any) -> ACLSet:
        logInfo(Constants.PKI_SUPERUSER, 'Parsing ACLSet', '...')
        try:
            aclset_obj = ACLSet()
            acl_iter = iter(aclset_st)
            for acl_st in acl_iter:
                acl = self.parseACL(acl_st)
                aclset_obj.ACLs.append(acl)

            logInfo(Constants.PKI_SUPERUSER, 'Parsing ACLSet', 'OK')

            return aclset_obj

        except ValueError as e:
            print("Failed to parse ACLSet: " + str(e))
            logErr(Constants.PKI_SUPERUSER, 'Parsing ACLSet', 'Failed: ' + str(e))
            raise

        except TypeError as e:
            print("Failed to parse ACLSet: " + str(e))
            logErr(Constants.PKI_SUPERUSER, 'Parsing ACLSet', 'Failed: ' + str(e))
            raise

    def parseACLSetList(self, aclsetList_st: tp.Any) -> tp.List[ACLSet]:
        logInfo(Constants.PKI_SUPERUSER, 'Parsing ACLSet list', '...')
        result = []
        try:
            aclset_iter = iter(aclsetList_st)
            for aclset_st in aclset_iter:
                aclset = self.parseACLSet(aclset_st)
                result.append(aclset)

            return result

        except ValueError as e:
            msg = "Failed to parse ACLSetList"
            print(msg + ": " + str(e))
            logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        except TypeError as e:
            msg = "Failed to parse ACLSetList"
            print(msg + ": " + str(e))
            logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise

    def parseResAllowedTLSVersions(self, credentialsList: tp.Dict[str, tp.Any]) -> tp.List[str]:
        try:
            if credentialsList:
                return credentialsList["allowedTLSVersions"]

            return []

        except KeyError as e:
            msg = "Failed to parse Allowed TLS Versions for Client Credentials"
            logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise

        except TypeError as e:
            msg = "Failed to parse Allowed TLS Versions for Client Credentials"
            logErr(Constants.PKI_SUPERUSER, msg, str(e))
            raise
