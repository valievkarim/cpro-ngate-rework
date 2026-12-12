import os
import json
import platform

class classproperty(property):
    def __get__(self, cls, owner):
        return classmethod(self.fget).__get__(None, owner)()  # type: ignore


MC_VERSION_FILE   = '/opt/ngate/mcversion.txt'
NODE_VERSION_FILE = '/opt/ngate/nodeversion.txt'

def is_mc() -> bool:
    return os.path.isfile(MC_VERSION_FILE)

def is_node() -> bool:
    return os.path.isfile(NODE_VERSION_FILE)


class Constants:
    ARCH_NAME = "amd64" if platform.machine() == "x86_64" else platform.machine()

    CERTCFG_CONFIG_FILE = '/etc/opt/ngate/ng-certcfg/ng-certcfg.json'

    MANAGEMENT_IFACE_PATH = '/data/config/ng_netcfg/management'

    NG_SUPERADMIN_NGINX_TEMPLATE = 'ng-admin.conf'
    NG_ADMIN_NGINX_TEMPLATE = 'ng-mini-admin.conf'
    NG_SUPERADMIN_NGINX_CONFIG   = '/etc/opt/ngate/nginx/ng-admin.conf'
    NG_ADMIN_NGINX_CONFIG   = '/etc/opt/ngate/nginx/ng-mini-admin.conf'
    NG_ADMIN_SETTINGS_PY    = '/opt/ngate/ng-admin/ng_admin/settings.py'

    TEMPLATES_PATH = '/opt/ngate/templates/'

    NODE_CONFIG_NGINX_TEMPLATE = 'ng-node.conf'
    NODE_CONFIG_NGINX_CONFIG   = '/etc/opt/ngate/nginx/ng-node.conf'

    NODE_CONFIG_NGINX_API_SERVICE_TEMPLATE = 'ng-session-api.conf'
    NODE_CONFIG_NGINX_API_SERVICE_CONFIG   = '/etc/opt/ngate/nginx/ng-session-api.conf'

    MC_VERSION_FILE   = '/opt/ngate/mcversion.txt'
    NODE_VERSION_FILE = '/opt/ngate/nodeversion.txt'
    VERSION_FILE = '/opt/ngate/version.txt'
    TYPE_FILE    = '/opt/ngate/type.txt'

    PKI_OWNER = 'nginx'
    PKI_SUPERUSER = 'root'
    PKI_STRONGSWAN = PKI_SUPERUSER  # на словах ты Лев Толстой, а на деле - гусь простой
    PKI_HSM_OWNER = 'stunnel'

    PKI_OWNCERTS_STORAGE = 'MY'
    PKI_ROOT_STORAGE = 'ROOT'
    PKI_INTERMEDIATE_CA_STORAGE = 'CA'
    PKI_CRL_STORAGE = 'CA'
    PKI_MC_CA_STORAGE = 'MC_CA_ROOT'
    PKI_CACHE_STORAGE = 'Cache'

    PKI_MC_SERVER_STORAGE = 'MY'
    PKI_MC_SERVICE_STORAGE = 'MY'
    PKI_NODE_STORAGE = 'MY'
    PKI_MC_ADMIN_STORAGE = 'MY'
    PKI_API_SERVICE_STORAGE = 'MY'

    PKI_MC_ROOT_CERT_FNAME = '/tmp/mc_root_generated.cer'

    PKI_SERVICE_KEY_CONTAINER_WRAPPER = '\\\\.\\HDIMAGE\\{0}'
    PKI_SERVICE_KEY_FLASH_WRAPPER = 'GENERIC\\\\{0}'
    PKI_SERVICE_KEY_FLASH_COPY_WRAPPER = PKI_SERVICE_KEY_FLASH_WRAPPER + '_copy'

    PKI_MC_CA_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format('mc_ca_root')
    PKI_MC_SERVER_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format('mc_server')
    PKI_MC_SERVICE_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format('mc_service')

    PKI_MC_ADMIN_CONTAINER_NO_PREFIX = 'mc_admin'
    PKI_MC_ADMIN_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_MC_ADMIN_CONTAINER_NO_PREFIX)
    PKI_MC_ADMIN_CONTAINER_FLASH = PKI_SERVICE_KEY_FLASH_WRAPPER.format(PKI_MC_ADMIN_CONTAINER_NO_PREFIX)

    PKI_NODE_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format('node_mgm_srv')

    PKI_MC_COOKIE_CONTAINER_NO_PREFIX = 'mc_cookie'
    PKI_MC_COOKIE_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_MC_COOKIE_CONTAINER_NO_PREFIX)
    PKI_MC_COOKIE_CONTAINER_FLASH = PKI_SERVICE_KEY_FLASH_COPY_WRAPPER.format(PKI_MC_COOKIE_CONTAINER_NO_PREFIX)
    PKI_MC_SESSION_CONTAINER_NO_PREFIX = 'mc_session'
    PKI_MC_SESSION_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_MC_SESSION_CONTAINER_NO_PREFIX)
    PKI_MC_SESSION_CONTAINER_FLASH = PKI_SERVICE_KEY_FLASH_COPY_WRAPPER.format(PKI_MC_SESSION_CONTAINER_NO_PREFIX)

    PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX = 'mc_sync_key'
    PKI_LONG_TIME_SYNC_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX)
    PKI_LONG_TIME_SYNC_CONTAINER_FLASH = PKI_SERVICE_KEY_FLASH_COPY_WRAPPER.format(PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX)

    PKI_MC_BACKUP_CONTAINER_NO_PREFIX = 'mc_backup_contact'
    PKI_MC_BACKUP_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_MC_BACKUP_CONTAINER_NO_PREFIX)

    PKI_API_SERVICE_CONTAINER_NO_PREFIX = 'ng_api_service'
    PKI_API_SERVICE_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_API_SERVICE_CONTAINER_NO_PREFIX)

    PKI_PSK_STORAGE_CONTAINER_NO_PREFIX = 'mc_psk_storage_key'
    PKI_PSK_STORAGE_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_PSK_STORAGE_CONTAINER_NO_PREFIX)
    PKI_PSK_TRANSFER_CONTAINER_NO_PREFIX = 'mc_psk_transfer_key'
    PKI_PSK_TRANSFER_CONTAINER = PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(PKI_PSK_TRANSFER_CONTAINER_NO_PREFIX)

    SERVICE_CONTAINERS = [PKI_MC_CA_CONTAINER,
                          PKI_MC_SERVER_CONTAINER,
                          PKI_MC_SERVICE_CONTAINER,
                          PKI_MC_ADMIN_CONTAINER,
                          PKI_NODE_CONTAINER,
                          PKI_MC_COOKIE_CONTAINER,
                          PKI_MC_SESSION_CONTAINER,
                          PKI_API_SERVICE_CONTAINER,
                          PKI_LONG_TIME_SYNC_CONTAINER,
                          PKI_PSK_TRANSFER_CONTAINER,
                          PKI_PSK_STORAGE_CONTAINER,
                          ]

    PKI_SERVICE_KEYS_USERS = {
        PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX: PKI_OWNER,
        PKI_MC_SESSION_CONTAINER_NO_PREFIX: PKI_SUPERUSER,
        PKI_MC_COOKIE_CONTAINER_NO_PREFIX: PKI_SUPERUSER,
        PKI_MC_BACKUP_CONTAINER_NO_PREFIX: PKI_SUPERUSER,
        PKI_PSK_TRANSFER_CONTAINER_NO_PREFIX: PKI_SUPERUSER,
    }

    if is_mc():
        PKI_SERVICE_KEYS_USERS[PKI_PSK_STORAGE_CONTAINER_NO_PREFIX] = PKI_SUPERUSER

    class CSP_LICENSE_FIELDS:
        LICENSE_SERIAL = 1
        LICENSE_EXPIRATION = 2
        LICENSE_RESTRICTIONS = 4

    class CONTAINER_CHECK_ERROR_CODES:
        UNKNOWN = 3
        DAMAGED_CONTAINER = 9

    LOOPBACK_ADDRESS = '127.0.0.1'

    CONFIG_PREFIX            = '/etc/opt/ngate/ngconfig/'
    CONFIG_NEXT_ID           = CONFIG_PREFIX + 'next_id'
    CONFIG_NEXT_PATH         = CONFIG_PREFIX + 'next'
    CONFIG_CURRENT_PATH      = CONFIG_PREFIX + 'current'
    CONFIG_NEXT_CNF_PATH     = CONFIG_PREFIX + 'next/configuration/'
    CONFIG_NEXT_CNF_FNAME    = CONFIG_PREFIX + 'next/configuration/configuration.json'
    CONFIG_CURRENT_CNF_PATH  = CONFIG_PREFIX + 'current/configuration/'
    CONFIG_CURRENT_CNF_FNAME = CONFIG_PREFIX + 'current/configuration/configuration.json'
    CONFIG_CREATE_MODE       = 0o655

    CONFIG_SSL_PREFIX        = '/etc/opt/ngate/ssl/'
    CONFIG_SSL_SRVCERT_FNAME = '/server_certificate.cer'
    CONFIG_SSL_SRV_PRIVKEY_FNAME = '/server_certificate_key.pem'
    CONFIG_SSL_CRLs_FNAME = '/cred_root_CRLs.crl'
    CONFIG_SSL_TRUSTED_CAs_FNAME = '/trusted_root_CAs.cer'
    CONFIG_SSL_RES_FNAME_PREFIX = '/res_'
    CONFIG_SSL_RES_KEY_FNAME  = '_key.pem'
    CONFIG_SSL_RES_CERT_FNAME = '_cert.cer'
    CONFIG_SSL_RES_TRUSTED_CAs_FNAME  = '_trusted_root_CAs.cer'
    CONFIG_SSL_RES_CRLs_FNAME = '_cred_CRLs.crl'

    CONFIG_IPSEC_TEMPLATES_PATH = '/opt/ngate/templates/'
    CONFIG_IPSEC_SWANCTL_TEMPLATE_NAME = 'swanctl.conf'
    CONFIG_IPSEC_PSK_TEMPLATE_NAME = 'psk.txt'
    CONFIG_IPSEC_CNF_PATH_NEXT = CONFIG_NEXT_PATH + '/ipsec/'
    CONFIG_IPSEC_CNF_PATH_CURRENT = CONFIG_CURRENT_PATH + '/ipsec/'
    CONFIG_IPSEC_SWANCTL_CNF_NAME_NEXT = CONFIG_IPSEC_CNF_PATH_NEXT + 'swanctl.conf'
    CONFIG_IPSEC_SWANCTL_CNF_NAME_CURRENT = CONFIG_IPSEC_CNF_PATH_CURRENT + 'swanctl.conf'
    CONFIG_IPSEC_PSK_FILE_PATH_CURRENT = CONFIG_IPSEC_CNF_PATH_CURRENT + 'psk.txt'
    CONFIG_IPSEC_PSK_FILE_PATH_NEXT = CONFIG_IPSEC_CNF_PATH_NEXT + 'psk.txt'
    CONFIG_IPSEC_FSTACK_FILE_PATH_CURRENT = CONFIG_IPSEC_CNF_PATH_CURRENT + 'fstack_config.conf'
    CONFIG_IPSEC_FSTACK_FILE_PATH_NEXT = CONFIG_IPSEC_CNF_PATH_NEXT + 'fstack_config.conf'

    CONFIG_NGINX_TEMPLATES_PATH = '/opt/nginx/templates/'
    CONFIG_NGINX_NODE_TEMPLATE_NAME = 'nginx.conf'

    CONFIG_NGINX_CNF_PATH    = CONFIG_NEXT_PATH + '/nginx/'
    CONFIG_NGINX_CNF_FNAME   = CONFIG_NGINX_CNF_PATH + 'nginx.conf'

    CONFIG_TNT_CNF_PATH    = CONFIG_NEXT_PATH + '/tnt/'
    CONFIG_TNT_CNF_FNAME   = CONFIG_TNT_CNF_PATH + 'tnt_conf.json'

    CONFIG_IPWSSRV_CNF_PATH  = CONFIG_NEXT_PATH + '/'
    CONFIG_IPWSSRV_CNF_FNAME = CONFIG_IPWSSRV_CNF_PATH + 'ng-ip-ws-proxy.conf'

    NGINX_EXEC_FNAME = '/opt/nginx/sbin/nginx'
    NGINX_PID_FNAME  = '/var/run/nginx.pid'

    SESS_KILL_EXEC_FNAME = '/opt/auth-backend/ng-session-killer.py'
    SESS_KILL_PID_FNAME  = '/var/run/ng-session-killer.pid'

    DIRECTORY_SERVICE_NAME = 'ng-directory-service'
    DIRECTORY_SERVICE_PATH = '/opt/ngate/sbin/{}'.format(DIRECTORY_SERVICE_NAME)
    DIRECTORY_SERVICE_PID_FNAME = '/var/run/{}.pid'.format(DIRECTORY_SERVICE_NAME)

    IP_WS_PID_FNAME = "/var/run/ng-ip-ws-proxy.pid"

    TNT_PID_FNAME = "/var/run/tarantool/ng_tnt.pid"
    TNT_WORK_DIR  = "/var/spool/tnt"

    NG_RESOLV_CONF_FNAME = '/etc/resolv.conf'

    NTP_CNF_FNAME = '/etc/systemd/timesyncd.conf'

    NG_ROUTES_CONF_FNAME = '/etc/opt/ngate/network/routes'
    NG_IPSEC_ROUTES_CONF_FNAME = '/etc/opt/ngate/network/ipsec_routes'
    NG_IPSEC_INTERFACES_FNAME = '/etc/opt/ngate/network/ipsec_ifaces.json'
    NG_ROUTING_DEFAULT_ACTION_FNAME = '/etc/opt/ngate/network/defactions'

    PROXY_ARP_FNAME = '/etc/sysctl.d/99-proxyarp.conf'

    OSPF_FRR_TEMPLATE_DIR = '/opt/ngate/templates/'
    OSPF_FRR_DAEMONS_TEMPLATE = 'daemons'
    OSPF_FRR_DAEMONS_FNAME = '/etc/frr/daemons'
    OSPF_FRR_OSPFD_FNAME = '/etc/frr/frr.conf'

    CSP_LICENSE_LEN = 29
    CPCONFIG_EXECUTABLE = f'/opt/cprocsp/sbin/{ARCH_NAME}/cpconfig'
    CSP_LICENSE_LINE = 1

    ROUTING_DOMAIN_PREFIX = 'NGRT_'

    ROUTING_DEFAULT_ACTION_TYPES = {
        0: 'continue',
        1: 'unreachable',
        2: 'prohibit',
        3: 'blackhole',
        None: None
    }

    AUTH_TYPES = {
        'NONE_TLS_OFFLOAD' : 0,
        'CERT_TLS_OFFLOAD' : 1,
        'USER_LDAP'        : 2,
        'CERT_OOU'         : 3,
        'CERT_LDAP'        : 4,
        'CERT_UPN'         : 5,
        'CERT_AND_LDAP'    : 6,
        'PLAINTEXT'        : 7
    }

    INTERFACES_PATH = '/etc/network/interfaces'

    BACKUP_PATH = '/data/config/ng_netcfg/interfaces.back'

    SSHD_CONFIG_PATH = '/etc/ssh/sshd_config'
    SSHD_LISTEN_PREFIX = 'ListenAddress'
    SSHD_RESTART_ARGS = ['systemctl', 'restart', 'sshd']
    SSHD_PERMITROOTLOGIN = 'PermitRootLogin'

    NG_STATUS_EXEC_FNAME = '/opt/ngate/sbin/ng-status'

    NG_INFO_EXEC_FNAME = '/opt/ngate/sbin/ng-info'

    NG_AUTH_ERR_CODE_HEADER_NAME = 'X-NG-Auth-Error-Code'
    NG_AUTH_ERR_MSG_HEADER_NAME  = 'X-NG-Auth-Error-Msg'
    NG_EXTRA_AUTH_MSG_HEADER_NAME = 'X-NG-Extra-Auth-Message'
    NG_EXTRA_AUTH_TYPE_HEADER_NAME = 'X-NG-Extra-Auth-Type'
    NG_PASSWORD_CHANGE_STATUS = 'X-NG-Password-Change'  # nosec # noqa

    NG_HEALTH_CHECK_CONF_DIR = '/data/config/ng_healthcheck/'
    NG_HEALTH_CHECK_CONF_FILE = '/data/config/ng_healthcheck/ng-health-check.conf'

    NG_CERT_EXPIRATION_DATA_DIR = '/data/config/ngate/'
    NG_CERT_EXPIRATION_DATA_FILE = 'ng-cert-expiration.json'

    NG_KEYS_PATH = '/etc/opt/ngate/ng-config-data/'
    NG_COOKIE_KEY_FILE = NG_KEYS_PATH + 'cookie.json'
    NG_SESSION_KEY_FILE = NG_KEYS_PATH + 'session.json'
    NG_SECURE_HEADERS_KEY_FILE = NG_KEYS_PATH + "header.json"
    API_TOKENS_PATH = NG_KEYS_PATH + "api_tokens.json"

    NG_COOKIE_KEY_DISABLED_FILE = NG_COOKIE_KEY_FILE + '.disable'
    NG_SESSION_KEY_DISABLED_FILE = NG_SESSION_KEY_FILE + '.disable'
    NG_SECURE_HEADERS_KEY_DISABLED_FILE = NG_SECURE_HEADERS_KEY_FILE + '.disable'

    NG_BACKUP = '/opt/ngate/sbin/ng-backup'
    NG_BACKUP_PATH = '/etc/opt/ngate/ng-backups/'
    NG_BACKUP_FILE_MASK = 'ng-backup-'

    PSK_FILE_DIRECTORY = '/etc/opt/ngate/psk/'
    PSK_EXCHANGE_DIRECTORY = PSK_FILE_DIRECTORY + 'exchange/'

    RAW_PSK_SIZE = 32
    HEX_PSK_SIZE = 64
    MASKED_PSK_MULTIPLIER = 3

    JUMBO_FRAMES_CUTOFF_MTU = 1500
    DEFAULT_MTU = 1500

    CHARON_CONTROL_SOCKET_PATH = '/var/run/charon.vici'

    INTERNAL_CA_MODE = 0
    EXTERNAL_CA_MODE = 1

    SECRET_REMOVAL_TAG = 'REDACTED'

    TNT_SECRETS = [
        'tnt_replicator_passwd',
        'session_secret_string',  # Unused at feature-tnt-hmac. Need to be removed
        'cookie_seed',
        'cookie_password',
        'session_seed',
        'session_password',
    ]

    NG_CONF_SECRETS = [
        'bindPassword',
        'tnt_replicator_password',
        'sessionSecretString',  # Unused at feature-tnt-hmac. Need to be removed
        'cookieSeed',
        'cookiePassword',
        'sessionSeed',
        'sessionPassword',
        'secure_headers_pass',
        'Secret',
        'password',
    ]

    # list of keys to remove from configuration
    NG_ALL_SECRETS = TNT_SECRETS
    NG_ALL_SECRETS.extend(NG_CONF_SECRETS)

    @classproperty
    def IPSEC_KERNEL_DRIVER_TO_DPDK_DRIVER(cls):
        res = {
            'vmxnet3': ['uio_pci_generic'],
            'i40e': ['vfio-pci'],
            'igb': ['vfio-pci', 'uio_pci_generic'],
            'ixgbe': ['vfio-pci', 'uio_pci_generic'],
        }
        try:
            with open('/etc/opt/ngate/dpdk_drivers_mapping.json', 'r') as f:
                res.update(json.load(f))
        except:
            pass
        return res
