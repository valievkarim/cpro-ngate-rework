class Constants:

    TXT_BACKGROUND_TITLE = 'nGate Timezone utility is used to set timezone for current Node.'
    TXT_MAIN_MENU_TITLE = 'Select timezone region'
    TXT_CITY_MENU_TITLE = 'Select timezone city'

    TXT_ERR_ROOT_REQUIRED = 'root privileges required'

    # commands
    GET_NODE_TIMEZONES = ['timedatectl', 'list-timezones']

    # files and paths
    TIMEZONE_FILE = '/etc/timezone'
    NGATE_TYPE_FILE = '/opt/ngate/type.txt'
    LOCALTIME_LINK = '/data/config/base/localtime'
    USER_ZONEINFO_PATH = '/usr/share/zoneinfo/'


