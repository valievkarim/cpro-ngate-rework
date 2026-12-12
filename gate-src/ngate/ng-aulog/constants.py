class Constant:
    NG_ADMIN_LOG_FILE = '/var/log/ngate/ng-admin/ng-admin.log'
    NG_AUTH_LOG_FILE = '/var/log/auth.log'
    WEB = 'web'
    SSH = 'ssh'

    NG_NGINX_LOG_ERROR_FILE = '/var/log/ngate/nginx/error.log'
    NG_AUTH_BACKEND_LOG_FILE = '/var/log/ngate/ng-authd/ng-auth-backend.log'
    NG_TARANTOOL_LOG_FILE = '/var/log/tarantool/ng_tnt.log'


class Colours:
    OKBLUE = "\033[0;32m"
    OKGREEN = "\033[0;32m"

    DEBUG = "\033[0;94m"

    WARNING = "\033[0;33m"
    NOTICE = "\033[0;33m"

    ERROR = "\033[0;31m"
    VERBOSE = "\033[0;35m"
    CRITICAL = "\033[0;91m"

    WHITE = "\033[0;37m"

    CYANBOLD = "\033[1;96m"


class LogLevelColour:
    INFO = "INFO"
    SUCCESS = "SUCCESS"
    WARNING = "WARNING"
    ERROR = "ERROR"
    CRITICAL = "CRITICAL"
    VERBOSE = "VERBOSE"
    DEBUG = "DEBUG"
    NOTICE = "NOTICE"


class LogLevelTNT:
    LogLabels = {
        "I": "INFO", "E": "ERROR", "D": "DEBUG",
        "C": "CRITICAL", "V": "VERBOSE", "W": "WARNING", "N": "NOTICE",
    }


class Months:
    MONTHS = [
        ",", 'jan', 'feb', 'mar', 'apr', 'may', 'jun',
        'jul', 'aug', 'sep', 'okt', 'nov', 'dec'
    ]
