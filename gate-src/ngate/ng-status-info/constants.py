import typing as tp
from ngate_common import Constants


class StatusInfoConstants(Constants):
    RESULT_OK = 0
    RESULT_KEY_EXPIRED = 1
    RESULT_EXPIRATION_UNKNOWN = 3
    RESULT_UNDETERMINED = 5
    RESULT_PROCESS_ERROR = 7
    RESULT_CONT_DAMAGED = 9

    # ng-status constants
    NTP_SYNC = 'System clock synchronized'

    POST_UPDATE_VER_DIR = '/data/config/post-update/'
    POST_UPDATE_LOG_DIR = '/var/log/ngate/post-update/'

    NGCONFIG_DIR = '/etc/opt/ngate/ngconfig/'
    NGINX_CONF_SRC = 'nginx/nginx.conf'
    IP_WS_PROXY_CONF_SRC = 'ng-ip-ws-proxy.conf'
    TNT_CONF_SRC = 'tnt/tnt_conf.json'
    NG_CONF_SRC = 'configuration/configuration.json'
    SWANCTL_CONF_SRC = 'ipsec/swanctl.conf'
    FSTACK_CONF_SRC = 'ipsec/fstack_config.conf'

    SSL_CONFIG_DIR = '/etc/opt/ngate/ssl/'
    SSL_CONF_TYPES = ['*.cer', '*.crl']

    RES_CONFIGS_DIR = '_ngconfig/'

    # ng-info constants
    NG_INFO_DIR_PATH = '/data/ng-info-output/'
    NG_INFO_ARCHNAME = 'ng-info-output'
    NG_INFO_ARCH_PREFIX = '/root/'

    IP_WS_IFACE_PATH = '/etc/opt/ngate/ng-ip-ws-proxy.static.conf'

    BINDINGS_CNF_DIR = '/etc/opt/ngate/nginx/'
    BINDINGS_ADMIN = 'ng-admin.conf'
    BINDINGS_NODE = 'ng-node.conf'

    REPORT_FUTURE_MONTHS = 1
    REPORT_DATA_DIR = '/data/config/ngate/'
    REPORT_CRED_EXPIRY_SERVICE_NOW = REPORT_DATA_DIR + 'ng-cert-expiry-serivce-now.txt'
    REPORT_CRED_EXPIRY_SERVICE_FUTURE = REPORT_DATA_DIR + 'ng-cert-expiry-serivce-in-1-month.txt'
    REPORT_CRED_EXPIRY_INFRA_NOW = REPORT_DATA_DIR + 'ng-cert-expiry-infra-now.txt'
    REPORT_CRED_EXPIRY_INFRA_FUTURE = REPORT_DATA_DIR + 'ng-cert-expiry-infra-in-1-month.txt'
    REPORT_CRED_EXPIRY_CONFIG_NOW = REPORT_DATA_DIR + 'ng-cert-expiry-config-now.txt'
    REPORT_CRED_EXPIRY_CONFIG_FUTURE = REPORT_DATA_DIR + 'ng-cert-expiry-config-in-1-month.txt'

    HEALTH_CHECK_IFACE_SETTINGS = '/data/config/ng_healthcheck/ng-health-check.conf'
    EXTENDED_HEALTH_CHECK_FILE = '/data/config/ng_healthcheck/extended_healthcheck'
    HEALTH_CHECK_FILE = '/data/config/ng_healthcheck/healthcheck'
    NG_DIRECTORY_SERVICE_STAT = 'stat__directory_service.txt'

    MIGRATIONS_DIRECTORY_PATH = '/opt/ngate/ng-admin/serverconfig/migrations/'

    CERTMGR_PATH = f'/opt/cprocsp/bin/{Constants.ARCH_NAME}/certmgr'
    CSPTEST_PATH = f'/opt/cprocsp/bin/{Constants.ARCH_NAME}/csptest'

    HARDWARE_PATH = '/sys/devices/virtual/dmi/id/'
    HARDWARE_PREFIXES = [
        'product',
        'chassis',
        'board',
        'bios'
    ]
    HARDWARE_SUFFIXES = [
        'vendor',
        'name',
        'version'
    ]
    HARDWARE_OUTPUT_FNAME = 'sys__hardware'

    certSN = {
        'ROOT MC': ['mcRootCertSN', Constants.PKI_MC_CA_STORAGE],
        'MC Server': ['mcServerCertSN', Constants.PKI_MC_SERVER_STORAGE],
        'MC Service': ['mcServiceCertSN', Constants.PKI_MC_SERVICE_STORAGE],
        'Node server': ['NodeMgmCertSN', Constants.PKI_NODE_STORAGE],
        'API Service': ['APICertSN', Constants.PKI_API_SERVICE_STORAGE],
    }  # type: tp.Dict

    commonServices = {
        'ng-nginx': 'ng-nginx',
        'ng-route': 'ng-route',
        'timesyncd': 'systemd-timesyncd',
    }
    MCServices = {
        'uWSGI': 'uwsgi',
        'Management Demon': 'ng-managementdemon',
    }
    nodeServices = {
        'IPsec': 'ng-charon-fstack',
        'IPsec route': 'ng-route-ipsec',
        'Tarantool': 'tarantool',
        'ng-tnt': 'tarantool@ng_tnt',
        'Config demon': 'ng-configdemon',
        'IP WS Proxy': 'ng-ip-ws-proxy',
        'Directory service': 'ng-directory-service',
    }

    CMDS_AND_OUTPUT_DESTINATIONS = [
        [['uname', '-a'], 'sys_uname'],
        [['/opt/ngate/sbin/ng-status'], 'services__ng_status'],
        [['tarantool', '--version'], 'tnt__version'],
        [['df', '-h'], 'sys__fs_stats'],
        [['ps', '-auxwf'], 'sys__ps_output'],
        [['top', '-bcn1', '-w512'], 'sys__top_output'],
        [['sysctl', '-a'], 'sys__sysctl'],
        [['ls', '-l', '/etc/opt/ngate/ngconfig/'], 'services__ngconfig_dirs'],
        [['ip', 'nei'], 'network__ip_nei'],
        [['ip', 'nei', 'list'], 'network__ip_nei_list'],
        [['ip', 'nei', 'list', 'proxy'], 'network__ip_nei_list_proxy'],
        [['ip', 'addr'], 'network__ip_addr'],
        [['ip', 'route'], 'network__ip_route'],
        [['sysctl', '-a'], 'network__forwarding', lambda x: ('\n'.join(v for v in x.decode().splitlines() if 'forw' in v)).encode('utf8')],  # instead of using grep
        [['ip', 'rule'], 'network__ip_rule'],
        [['ip', 'route', 'list', 'table', 'all'], 'network__ip_route_list_tbl_all'],
        [['ip', '-s', 'link'], 'network__ip_link'],
        [['tarantoolctl', 'eval', 'ng_tnt', '/opt/ngate/ng-status-info/tnt_stats.lua'], 'tnt__internals'],
        [['ls', '-lS', MIGRATIONS_DIRECTORY_PATH], '41_migration_files'],
        [['/opt/nginx/sbin/nginx', '-T'], 'ng_config__nginx_config'],
        [['/opt/ngate/sbin/ng-history'], 'sys__bash_ng-history'],
        [[f'/opt/cprocsp/sbin/{Constants.ARCH_NAME}/cpconfig', '--license', '--view'], 'services__cprocsp_license'],
        [['sudo', '-u', 'nginx', CERTMGR_PATH, '-list', '-store', 'uROOT'], 'certificates__store_uROOT'],
        [['sudo', '-u', 'nginx', CERTMGR_PATH, '-list', '-store', 'mROOT'], 'certificates__cert_store_mROOT'],
        [['sudo', '-u', 'nginx', CERTMGR_PATH, '-list', '-store', 'uCA'], 'certificates__cert_store_uCA'],
        [['sudo', '-u', 'nginx', CERTMGR_PATH, '-list', '-store', 'mCA'], 'certificates__cert_store_mCA'],
        [['sudo', '-u', 'nginx', CERTMGR_PATH, '-list', '-crl', '-store', 'uCache'], 'certificates__crl_cache_uCache'],
        [['sudo', '-u', 'nginx', CERTMGR_PATH, '-list', '-crl', '-store', 'mCache'], 'certificates__crl_cache_mCache'],
        [['ff_ifconfig'], 'ipsec__ff_ifconfig'],
        [['ff_netstat', '-i'], 'ipsec__ff_netstat_i'],
        [['ff_netstat', '-na'], 'ipsec__ff_netstat_na'],
        [['ff_netstat', '-g'], 'ipsec__ff_netstat_g'],
        [['ff_route', 'show', '0/0'], 'ipsec__ff_route'],
        [['dpdk-devbind', '--status'], 'ipsec__dpdk-devbind_status'],
        [['dpdk-devbind', '--status-dev', 'net'], 'ipsec__dpdk-devbind_status-dev_net'],
        [['journalctl', '-u', 'ngate-startuper', '--no-pager'], 'ipsec__ngate-startuper'],
        [['swanctl', '--list-sas', '--pretty'], 'ipsec__swanctl_sas'],
        [['swanctl', '--list-conns', '--pretty'], 'ipsec__swanctl_conns'],
        [['swanctl', '-L'], 'ipsec__loaded_SAs'],
        [['swanctl', '-l', '--raw'], 'ipsec__established_SAs'],
        [['ff_netstat', '-rn'], 'ipsec__routing'],
        [['ff_arp', '-a'], 'ipsec__arp_table'],
        [['ff_traffic', '-s'], 'ipsec__ff_traffic_s'],
        [['ls', '-l', '/etc/opt/ngate/psk/'], 'ipsec__psk_files'],
    ]

    CMDS_WITH_WILDCARDS = [
        [['ls', '-lS'], '/var/log/*.log', 'log_data__var_log'],
        [['ls', '-lS'], '/var/log/ngate/*/*.log', 'log_data__var_log_dirs'],
        [['du', '-hs'], '/var/log/*', 'log_data__du']
    ]

    CMDS_EXPIRATION_CHECK = [
        [['/opt/ngate/sbin/ng-cred-expiry'], 'certificates__nginx_expired_now.txt'],
        [['/opt/ngate/sbin/ng-cred-expiry', '--future'], 'certificates__nginx_expiring_in_1_month.txt'],
        [['/opt/ngate/sbin/ng-cred-expiry', '--infra', '--service', '--all', '--future'],
         'certificates__expiration.txt'],
        [['/opt/ngate/sbin/ng-cred-expiry', '--infra', '--service', '--all', '--future', '--json'],
         'certificates__expiration.json']
    ]
    COPIED_FILES = [
        ['/etc/opt/ngate/ngconfig/next_id', 'services__next_id'],
        ['/data/config/ng_netcfg/management', 'network__management_iface'],
        ['/etc/hosts', 'network__hosts'],
        ['/etc/hostname', 'network__hostname'],
        ['/etc/resolv.conf', 'network__resolv.conf'],
        ['/etc/timezone', 'sys__timezone'],
        ['/etc/systemd/timesyncd.conf', 'sys__timesyncd.conf'],
        ['/etc/network/interfaces', 'network__interfaces'],
        ['/etc/opt/ngate/network/routes', 'network__routes'],
        ['/etc/opt/ngate/network/defactions', 'network__routes_defactions'],
        ['/etc/opt/ngate/network/ipsec_routes', 'ipsec__routes_ipsec'],
        ['/etc/opt/ngate/ng-ip-ws-proxy.static.conf', 'ng_config__ip_ws_proxy_static_config'],
        ['/etc/opt/ngate/ng-directory-service.static.conf', 'ng_config__ng_directory_service_static_config'],
        ['/etc/opt/ngate/ng-certcfg/ng-certcfg.json', 'ng_config__ng_certcfg_config'],
        [HEALTH_CHECK_IFACE_SETTINGS, 'ng_config__ng-health-check.conf'],
        [EXTENDED_HEALTH_CHECK_FILE, 'services__healthcheck_extended'],
        [HEALTH_CHECK_FILE, 'services__healthcheck_basic'],
        ['/etc/opt/ngate/configd/node.json', 'ng_config__node'],
        ['/etc/opt/ngate/nginx/ng-admin.conf', 'ng_config__ng_admin_conf'],
        ['/etc/opt/ngate/nginx/ng-mini-admin.conf', 'ng_config__ng_admin_mini_conf'],
        ['/etc/opt/ngate/nginx/ng-bindings.conf', 'ng_config__ng_bindings_conf'],
        ['/var/log/auth.log', 'sys__auth_log'],
        ['/var/log/syslog', 'sys__syslog'],
        ['/var/log/messages', 'sys__messages'],
        ['/root/.bash_history', 'sys__bash_history_file'],
        ['/var/log/frr/frr.log', 'network__frr.log'],
        ['/etc/frr/frr.conf', 'network__frr.conf'],
        ['/etc/opt/ngate/network/ipsec_ifaces.json', 'ipsec__interfaces.json']
    ]

    LOG_COPIES = [
        '/var/log/ngate',
        '/var/log/uwsgi',
        '/var/log/tarantool',
    ]

    STORES_FNAME = '_stores_'
    CERTS_FNAME = '_certs_'
    CONTAINERS_FNAME = '_containers_'

    HUMAN_READABLE_CERTIFICATES_PREFIX = 'human_readable_certificates/'
    HUMAN_READABLE_CERTIFICATES_DIR = NG_INFO_DIR_PATH + HUMAN_READABLE_CERTIFICATES_PREFIX

    HUMAN_READABLE_ROOT_STORES = [
        'mROOT',
        'mCA',
        'mCache'
    ]

    HUMAN_READABLE_USER_STORES = [
        'uROOT',
        'uCA',
        'uMy',
        'uMC_CA_ROOT'
    ]

    PKI_USERS = [
        'root',
        'nginx',
        'stunnel'
    ]

    CONT_DAMAGED_ERROR_CODE = 10

    STORES_TO_CHECK = ['My', 'ROOT']
