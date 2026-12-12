class Constants:
    HEALTH_CHECK_IFACE_SETTINGS = '/data/config/ng_healthcheck/ng-health-check.conf'  # type: str
    HEALTH_CHECK_PORT = 7020  # type: int
    PKI_SUPERUSER = 'root'  # type: str

    HEALTH_CHECK_HTTP_PID_FNAME = '/var/run/ng-healthcheckd.pid'  # type: str

    RunningServicesNames = {
        '/var/run/nginx.pid': 'nginx',
        '/var/run/tarantool/ng_tnt.pid': 'tarantool',
        '/var/run/ng-ip-ws-proxy.pid': 'ip-ws-proxy',
        '/var/run/sshd.pid': "ssh",
        '/var/run/ng-directory-service.pid': 'directory-service',
        '/var/run/ng-configd.pid': 'config-demon'
    }  # type: dict

    HEALTH_CHECK_DEFAULT_INTERVAL = 60  # type: int
    STATUS_FILE = '/data/config/ng_healthcheck/healthcheck'  # type: str
    EXTENDED_STATUS_FILE = '/data/config/ng_healthcheck/extended_healthcheck'  # type: str
