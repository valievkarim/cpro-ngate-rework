-- Main startup script for nGate TNT

package.path = '/opt/ngate/ng-tnt-lua/?.lua;' .. package.path

local strict = require('strict')
strict.on()

local os            = require('os')
local math          = require('math')

local log           = require('log')
local fio           = require('fio')

local table_print   = require('table-print')

local constant      = require('ng-constant')
local ng_tnt_config = require('ng-tnt-config')
local ng_session    = require('ng-session')

local ng_log_string = require('ng-log-string')

math.randomseed(os.time())

local cnf = ng_tnt_config.new(constant.TNT_CNF_FNAME, constant.NG_SESSION_KEY_FILE)


if not cnf.valid then
    log.error('Error reading TNT configuration!')
    os.exit()
end

local all_IP_ranges = cnf:get_all_IP_ranges()
local our_IP_ranges = cnf:get_our_IP_ranges()
local listen_addr = cnf:get_listen_addr()
local replicas = cnf:get_replication_source()
local session_storage_size = cnf:get_sess_storage_memtx_mem()

fio.mkdir(constant.TNT_LOG_DIR)
fio.mkdir(constant.TNT_WORK_DIR)

log.info('Starting listening on address: ' .. listen_addr)
local rep_str = table_print.to_string(replicas)
log.info('Replication: ' .. rep_str)

local log_string = nil
if cnf.use_syslog then
    log_string = 'syslog:identity=tarantool,facility=user'
end

box.cfg{

    listen = listen_addr,
    replication = replicas,
    read_only = false,
    log_level = cnf.log_level,
    -- Alloc mem for users sessions storage
    memtx_memory = session_storage_size,
    -- log = constant.TNT_LOG_FILE,
    checkpoint_interval = 3600,
    checkpoint_count = 2,
    -- pid_file = constant.TNT_PID_FILE,
    work_dir = constant.TNT_WORK_DIR,
    wal_dir  = constant.TNT_WORK_DIR,
    memtx_dir = constant.TNT_WORK_DIR,
    vinyl_dir = constant.TNT_WORK_DIR,
    wal_mode = 'write',
    username = constant.TNT_USER,
    background = cnf.background,
    -- disable feedback
    feedback_enabled = false,
    -- setup syslog if needed
    log = log_string,
    log_nonblock = cnf.log_nonblock,

    replication_sync_lag = cnf.replication_sync_lag,
    --  Default =300 seconds.
    replication_sync_timeout = 600

}


log.info('Started listening on address: ' .. listen_addr)

log.info('Replication: ' .. rep_str)

-- local unique_ID = ng_uid.create(listen_addr)
-- log.info('Instance unique ID = ' .. unique_ID)

local res, err = ng_session.init(cnf)
if not res then
    log.error('Error can not init ng_session: ' .. err)
    os.exit(1)
end

log.verbose('All IP ranges: ' .. table_print.to_string(all_IP_ranges))
log.verbose('Our IP ranges: ' .. table_print.to_string(our_IP_ranges))

local ip_pool = require('ng-ip-pool')
ip_pool.create_ip_pools(all_IP_ranges)
ip_pool.create(our_IP_ranges)

local space_id = box.space[constant.SESS_SPACE_NAME].id

local ng_session_expiry = require('ng-session-expiry')
ng_session_expiry.start(space_id, all_IP_ranges, our_IP_ranges, cnf.expiry_rescan_interval, cnf.expiry_sess_per_iteration)




---------------------------------------------
-- Callable stored procedures.
---------------------------------------------

function get_extra_auth_session(host, session_id) -- luacheck: no global
    return ng_session.get_extra_auth_session(host, session_id)
end


function get_active_session(host, session_id) -- luacheck: no global
    return ng_session.get_active_session(host, session_id)
end


function get_active_session_with_expiry_update(host, session_id) -- luacheck: no global
    return ng_session.get_active_session_with_expiry_update(host, session_id)
end


function get_parked_session(host, session_id) -- luacheck: no global
    return ng_session.get_parked_session(host, session_id)
end


function park_session(host, session_id) -- luacheck: no global
    return ng_session.park_session(host, session_id)
end


function abort_session(host, client_algo, session_id) -- luacheck: no global
    return ng_session.abort_session_by_user(host, client_algo, session_id)
end


function refresh_session(host, client_algo, old_session_id, new_session_id) -- luacheck: no global
    return ng_session.refresh_session(host, client_algo, old_session_id, new_session_id)
end


function check_access(host, hashed_session_id, resource_name, remote_addr, client_algo) -- luacheck: no global
    if host == nil or  hashed_session_id == nil or resource_name == nil or client_algo == nil then
        return { false , '', '', ''}
    end

    local check_result = ng_session.check_resource_access(host, hashed_session_id, resource_name, remote_addr, client_algo)
    if check_result[1]  == true then
        log.info(ng_log_string.prefix{tuple=check_result[4], remote_addr=remote_addr} .. 'Access granted. Resource: '
                .. resource_name .. ng_log_string.suffix(check_result[4]))
        return { true, check_result[2], check_result[3], check_result[4][constant.SESS_ENCRYPTED_PASS]}
    else
        log.warn(ng_log_string.prefix{tuple=check_result[4], remote_addr=remote_addr} .. 'Access denied. Resource: '
                .. resource_name .. ng_log_string.suffix(check_result[4]))
        return { false, check_result[2], check_result[3], ''}
    end
end


function create_active_session(...) -- luacheck: no global
    return ng_session.create_active_session(...)
end


function create_extra_auth_session(...) -- luacheck: no global
    return ng_session.create_extra_auth_session(...)
end


function search_sessions(...) -- luacheck: no global
    return ng_session.search_sessions(...)
end


function abort_sessions_by_id(sess_ids) -- luacheck: no global
    return ng_session.abort_sessions_by_id(sess_ids)
end


function abort_sessions_by_cert_serial(serials) -- luacheck: no global
    return ng_session.abort_sessions_by_cert_serial(serials)
end


function abort_sessions_by_user_unique_id(uids) -- luacheck: no global
    return ng_session.abort_sessions_by_user_unique_id(uids)
end


function abort_sessions_by_ip(ips) -- luacheck: no global
    return ng_session.abort_sessions_by_ip(ips)
end


function upgrade_session(...) -- luacheck: no global
    return ng_session.upgrade_session(...)
end


function ng_ip_pools_stat() -- luacheck: no global
    return ip_pool.get_ip_pools_stat(all_IP_ranges)
end


function check_sessions_consistency(cur_time) -- luacheck: no global
    return ng_session_expiry.check_sessions_consistency(space_id, cur_time, cnf.selfNodeID)
end

function get_killed_sessions(limit)
    return ng_session.get_killed_sessions(limit)
end

function remove_killed_sessions(sess_ids)
    return ng_session.remove_killed_sessions(sess_ids)
end
