from ngate_common import Constants
from enum import IntEnum


class CertCfgConstants(Constants):
    TXT_BACKGROUND_TITLE = 'nGate service keys, requests and certificates management utility'
    TXT_ERR_ROOT_REQUIRED = 'root privileges required'

    TXT_MAIN_MENU_TITLE = 'Select type of used configuration'
    TXT_EXT_CA_MENU_TITLE = 'Select action to interact with external CA'
    TXT_INT_MC_MENU_TITLE = 'Select action to interact with internal MC'
    # Long time sync key
    TXT_SYNC_KEY_MENU_TITLE = 'Create, export and import synchronization keys'
    # Session protection keys
    TXT_SESSION_PROTECTION_KEYS_MENU_TITLE = 'Create, export and import session protection keys'

    TXT_SERVICE_KEYS_MENU_TITLE = 'Manage Service Keys'

    TXT_CA_CERT_MENU_TITLE = 'Select action'

    TXT_HOST_CERT_REQUEST_FORM_TITLE = 'Host certificate request'
    TXT_CLIENT_CERT_REQUEST_FORM_TITLE = 'Client certificate request'
    TXT_CA_CERT_REQUEST_FORM_TITLE = 'Self-signed certificate'

    CSP_LICENSE_COMMAND = [f'/opt/cprocsp/sbin/{Constants.ARCH_NAME}/cpconfig', '--license', '--view']

    EKU_SERVER_AUTH_OID = '1.3.6.1.5.5.7.3.1'
    EKU_CLIENT_AUTH_OID = '1.3.6.1.5.5.7.3.2'

    USB_DEVICE_MARKED_FIELDS = ["fstype", "size"]

    USB_DEVICE_FS_TYPE = "vfat"

    USB_DEVICE_MOUNT_PATH = '/mnt/'

    USB_MOUNTED_TRIGGER = "mounted"

    USB_DEVICES_LIST = 'USB devices list'

    CA_TYPE_WARNING = 'WARNING: A different CA type has been chosen before. If you want to change CA type now, ' \
                      'it would be wise to start the whole process over.'

    AVAILABLE_SPACE_HEADER_STRING = 'Available'
    MINIMUM_AVAILABLE_SPACE = 64  # 64 KB is enough for everyone!

    CSP_TEMP_FILES_DIR = '/var/opt/cprocsp/tmp/'

    KEYS_PKI_OWNER_PATH = '/var/opt/cprocsp/keys/nginx/'
    KEYS_SUPERUSER_PATH = '/var/opt/cprocsp/keys/root/'

    EXP_DATE_FORMAT = '%d/%m/%Y %H:%M:%S %Z'
    CONTAINERS_NAME = {
        Constants.PKI_LONG_TIME_SYNC_CONTAINER_NO_PREFIX: "Sync Key",
        Constants.PKI_MC_SESSION_CONTAINER_NO_PREFIX:     "Session Key",
        Constants.PKI_MC_COOKIE_CONTAINER_NO_PREFIX:      "Cookie Key",
        Constants.PKI_MC_BACKUP_CONTAINER_NO_PREFIX:      "Backup Key",
        Constants.PKI_PSK_TRANSFER_CONTAINER_NO_PREFIX:   "PSK Transfer Key",
        Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX:    "PSK Storage Key",

    }
    class PK_STATE(IntEnum):
        OK = 0
        EXPIRED = 1
        NOT_PRESENTED = 2
        INVALID = 3
        UNKNOWN = 4
        EXPIRING_IN_ONE_MONTH = 5

    STATE_TO_STR = {
        PK_STATE.OK: "OK",
        PK_STATE.EXPIRED: "Expired",
        PK_STATE.NOT_PRESENTED: "Not presented",
        PK_STATE.EXPIRING_IN_ONE_MONTH: "Expiring soon",
        PK_STATE.INVALID: "Invalid",
    }
    
