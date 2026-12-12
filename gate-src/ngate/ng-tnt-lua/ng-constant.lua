local TNT_CNF_PREFIX  = '/etc/opt/ngate/ngconfig/'

local exports = {
    -- Config file name
    TNT_CNF_FNAME = TNT_CNF_PREFIX .. 'current/tnt/tnt_conf.json',

    KILLED_SESS_SPACE_NAME = 'ng_killed_session',

    SESS_SPACE_NAME = 'ng_session',
    -- Session touple indexes
    SESS_ID = 1,
    SESS_HOST = 2,
    SESS_RESOURCES = 3,
    SESS_START_TIME = 4,
    SESS_EXPIRY_TIME = 5,
    SESS_LOGIN_NAME = 6,
    SESS_USER_NAME = 7,
    SESS_CLIENT_IP = 8,
    SESS_CERT_SERIAL = 9,
    SESS_AUTH_TYPE = 10,
    SESS_AUTH_ALGO = 11,
    SESS_EXTRA_DATA = 12,
    SESS_ENCRYPTED_PASS = 13,
    -- can be changed only by tnt
    SESS_ACTIVE_NODE = 14,
    SESS_STATE = 15,
    SESS_STATE_EXPIRY_TIME = 16,
    --
    SESS_HMAC = 17,
    SESS_FIELDS_NUM= 17,
    SESS_ID_LEN = 255,


    -- Constants set priority of state
    -- Is used for conflicts resolution
    -- Session group level cannot be decreased
    -- Except abort state, which can be replaced by nil
    -- nil is -1 group

    -- 0 group
    SESS_EXTRA_AUTH_STATE = 0,
    -- unused state           = 1,

    -- 1 group
    SESS_PARKED_STATE = 2,
    SESS_ACTIVE_STATE = 3,

    -- 2 group
    SESS_IP_RELEASE_STATE = 4,
    -- unused state       = 5,

    -- 3 group
    SESS_ABORTED_STATE = 6,

    SESS_STATE_GROUP_SIZE = 2,


    SESS_ALGO_UNKNOWN = -1,
    SESS_ALGO_GOST = 0,
    SESS_ALGO_OTHER = 1,


    MAX_SEARCH_RESULTS = 100,


    IDX_STATE_EXPIRY_TIME = 1,
    IDX_CERT_SERIAL = 2,
    -- Enabled only when exists at least one portal with user login num check
    IDX_LOGIN_PORTAL = 3,

    -- Expired sessions rescan interval (in seconds)
    EXPIRY_RESCAN_INTERVAL_DEFAULT = 59,
    EXPIRY_SESS_PER_ITERATION_DEFAULT = 100,

    EXPIRY_GUARD_FIBER_INTERVAL = 120,

    SEARCH_SESS_PER_ITERATION = 100,

    -- This amount of minutes till the end of the session
    -- refresh and unpark will be forbiddent.
    NO_REFRESH_THRESHOLD_MIN = 2,

    TNT_USER = 'tarantool',
    TNT_WORK_DIR = '/var/spool/tnt',
    TNT_LOG_DIR  = '/var/log/ngate/tnt',
    TNT_LOG_FILE = '/var/log/ngate/tnt/tarantool.log',
    TNT_PID_FILE = '/var/run/tarantool/ng_tnt.pid',

    NG_SESSION_KEY_FILE = '/etc/opt/ngate/ng-config-data/session.json',

    TNT_NO_ERR = 0,
    TNT_INTERNAL_ERR = 1,
    TNT_SESSIONS_LIMIT_EXCEEDED_ERR = 2,
    TNT_SESSION_NOT_FOUND_ERR = 3,
    TNT_RUN_OUT_OF_IP = 4,
}

return exports
