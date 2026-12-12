class MGMBaseConstants:
    NTP_CNF_FNAME = '/etc/systemd/timesyncd.conf'

    NG_RESOLV_CONF_FNAME = '/etc/resolv.conf'

    NG_RSYSLOG_FWD_FNAME = '/etc/rsyslog.d/03-ngate-syslog-fwd.conf'
    NG_RSYSLOG_FACILITIES = 'local2.*;local3.*;local4.*;local5.*;local6.*;local7.*;user.*'

    NG_LICENSE_CHECKER_PATH = '/opt/ngate/sbin/ng_license_parse'

    NG_CERT_EXPIRATION_DATA_DIR = '/data/config/ngate/'
    NG_CERT_EXPIRATION_DATA_FILE = 'ng-cert-expiration.json'
