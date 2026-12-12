local strict = require('strict')
strict.on()

local fiber       = require('fiber')

local log         = require('log')
local clock       = require('clock')
local msgpack     = require('msgpack')

local constant    = require('ng-constant')
local ip_pool     = require('ng-ip-pool')
local hostparse   = require('ng-hostparse')

local log_string  = require('ng-log-string')

local math        = require('math')

local ngate       = require('ngate')

local vars = {}


local function process_sessions_ip_ws_aborting(sess)
    if sess == nil then
        return
    end
    log.info(log_string.prefix{tuple=sess} .. 'Checking sess ip-ws aborting for' .. log_string.suffix(sess[constant.SESS_ID]))
    if sess[constant.SESS_ACTIVE_NODE] ~= vars.config.selfCodename then
        return
    end
    log.info(log_string.prefix{tuple=sess} .. 'Inserting sess to ip-ws abort' .. log_string.suffix(sess[constant.SESS_ID]))
    box.space[constant.KILLED_SESS_SPACE_NAME]:insert{ sess[constant.SESS_ID] }
end


local function conflict_resolution(old, new)
    local priority_old = -1
    if old ~= nil then
        priority_old = old[constant.SESS_STATE] - old[constant.SESS_STATE] % constant.SESS_STATE_GROUP_SIZE
    end
    local priority_new = -1
    if new ~= nil then
        local valid, err = ngate.check_session(new)
        if not valid then
            -- Invalid session should not be stored
            log.info(log_string.prefix{tuple=new} .. 'Session is not valid (' .. err .. ')' .. log_string.suffix(new[constant.SESS_ID]))
            return old
        end
        priority_new = new[constant.SESS_STATE] - new[constant.SESS_STATE] % constant.SESS_STATE_GROUP_SIZE
    end
    if priority_new == -1 then
        -- Any full abort allowed to prevent invalid sessions accumulation
        if priority_old ~= constant.SESS_ABORTED_STATE then
            log.error(log_string.prefix{tuple=old} .. 'Session was not at aborted state. Unexpected session erasing' .. log_string.suffix(old[constant.SESS_ID]))
        end
        if priority_old < constant.SESS_IP_RELEASE_STATE then
            process_sessions_ip_ws_aborting(old)
        end
        return new
    end
    if priority_old > priority_new then
        if new ~= nil then
            log.info(log_string.prefix{tuple=new} .. 'Session is lower priority: ' .. priority_new .. ' less than ' .. priority_old .. log_string.suffix(new[constant.SESS_ID]))
        else
            log.info(log_string.prefix{tuple=old} .. 'Session is lower priority: ' .. priority_new .. ' less than ' .. priority_old .. log_string.suffix(old[constant.SESS_ID]))
        end
        return old
    end
    if priority_new >= constant.SESS_IP_RELEASE_STATE and priority_old < constant.SESS_IP_RELEASE_STATE then
        -- Session is killing
        process_sessions_ip_ws_aborting(new)
    end
    return new
end


local function create_killed_sessions_space()
    log.info('Creating killed sessions space...')

    local sp = box.schema.create_space(constant.KILLED_SESS_SPACE_NAME, {field_count = 1, is_local = true})
    log.info('Space ' .. constant.KILLED_SESS_SPACE_NAME .. ' created. ID=' .. sp.id)
    local idx = sp:create_index('primary', {type = 'TREE', unique = true,  parts = {constant.SESS_ID, 'string'}})

    log.info('Index primary created. ID=' .. idx.id)
end


local function get_killed_sessions(limit)
    local ids = {}
    local i = 1
    for _, tuple in box.space[constant.KILLED_SESS_SPACE_NAME]:pairs() do
        ids[i] = tuple[1]
        if i == limit then
            break
        end
        i = i + 1
    end
    return ids
end


local function remove_killed_sessions(ids)
    for _, id in pairs(ids) do
        box.space[constant.KILLED_SESS_SPACE_NAME]:delete(id)
    end
end


local function create_sessions_space(login_index_enabled)
    log.info('Creating users...')
    box.schema.user.create('rep', {password = vars.config.tnt_replicator_passwd})
    box.schema.user.grant('rep', 'replication') -- grant replication role
    box.schema.user.grant('guest','read,write,execute','universe')
    log.info('Users created.')

    local sp = box.schema.create_space(constant.SESS_SPACE_NAME, {field_count = constant.SESS_FIELDS_NUM})
    log.info('Space ' .. constant.SESS_SPACE_NAME .. ' created. ID=' .. sp.id)
    local idx = sp:create_index('primary', {type = 'HASH', unique = true,  parts = {constant.SESS_ID, 'string'}})

    log.info('Index primary created. ID=' .. idx.id)

    idx = sp:create_index('state_expiry_time', {id = constant.IDX_STATE_EXPIRY_TIME,
                                         type = 'TREE',
                                         unique = false,
                                         parts = {constant.SESS_STATE_EXPIRY_TIME, 'unsigned'}})

    log.info('Index state_expiry_time created. ID=' .. idx.id)

    idx = sp:create_index('cert_serial', {id = constant.IDX_CERT_SERIAL,
                                         type = 'TREE',
                                         unique = false,
                                         parts = {constant.SESS_CERT_SERIAL, 'string'}})

    log.info('Index cert_serial created. ID=' .. idx.id)

    if login_index_enabled then
        idx = sp:create_index('login_host', {id = constant.IDX_LOGIN_PORTAL,
                                            type = 'TREE',
                                            unique = false,
                                            parts = { {constant.SESS_LOGIN_NAME, 'string'}, {constant.SESS_HOST, 'string'} }})

        log.info('Index login_host created. ID=' .. idx.id)
    end
end


local function erase_session(tuple, reason)
    log.info(log_string.prefix{tuple=tuple} .. reason .. log_string.suffix(tuple[constant.SESS_ID]))
    box.space[constant.SESS_SPACE_NAME]:delete{tuple[constant.SESS_ID]}
end


local function update_session(tuple, upd)
    local new_sess = tuple:update(upd)
    local new_sess_hmac, err = ngate.calc_session_HMAC(new_sess)
    if err ~= nil then
        return nil, err
    end
    table.insert(upd, {'=', constant.SESS_HMAC, new_sess_hmac})
    local updated_sess = box.space[constant.SESS_SPACE_NAME]:update(tuple[constant.SESS_ID], upd)
    if updated_sess == nil or updated_sess[constant.SESS_HMAC] ~= new_sess_hmac then
        log.error(log_string.prefix{tuple=tuple} .. 'Can not update session' .. log_string.suffix(tuple[constant.SESS_ID]))
        return nil, "Can not update session"
    end
    return updated_sess, nil
end


local function disable_session_to_release_ip(tuple)
    log.info(log_string.prefix{tuple=tuple} .. 'Disabling session to release ip' .. log_string.suffix(tuple[constant.SESS_ID]))
    local sess, err = update_session(tuple, {
                            {'=', constant.SESS_STATE, constant.SESS_IP_RELEASE_STATE},
                            {'=', constant.SESS_STATE_EXPIRY_TIME, 0}
                        })
    return sess, err
end


local function abort_session(tuple, reason)
    log.info(log_string.prefix{tuple=tuple} .. reason .. log_string.suffix(tuple[constant.SESS_ID]))
    local sess, err = update_session(tuple, {
                            {'=', constant.SESS_STATE, constant.SESS_ABORTED_STATE},
                            {'=', constant.SESS_STATE_EXPIRY_TIME,
                                math.floor(clock.time()) + 60 * vars.config.session_aborting_timeout}
                        })
    if err then
        log.error(log_string.prefix{tuple=tuple} .. err .. log_string.suffix(tuple[constant.SESS_ID]))
    end
    return sess, err
end


local function kill_session(tuple, reason, delete_aborted)
    if tuple[constant.SESS_STATE] == constant.SESS_ABORTED_STATE then
        if delete_aborted == true then
            erase_session(tuple, reason)
        else
            log.info(log_string.prefix{tuple=tuple} .. 'Session already aborted' .. log_string.suffix(tuple[constant.SESS_ID]))
        end
        return tuple, nil
    end

    local clientIP = tuple[constant.SESS_CLIENT_IP]
    if tuple[constant.SESS_STATE] == constant.SESS_IP_RELEASE_STATE then
        -- non-our-IP already disabled.
        return tuple, nil
    elseif clientIP == 0 then
        return abort_session(tuple, reason)
    elseif ip_pool.is_IP_ours(clientIP) then
        -- skip ip_release state
        local new_tuple, err = abort_session(tuple, reason)
        if err then
            return nil, err
        end
        if not ip_pool.release_IP(clientIP) then
            return nil, "Can not release IP"
        end
        return new_tuple, nil
    else
        return disable_session_to_release_ip(tuple)
    end
end


local function check_ip_release(tuple)
    if tuple[constant.SESS_STATE] ~= constant.SESS_IP_RELEASE_STATE then
        return
    end

    local clientIP = tuple[constant.SESS_CLIENT_IP]
    if ip_pool.is_IP_ours(clientIP) then
        local _, err = abort_session(tuple, 'IP Released')
        if err then
            log.error(log_string.prefix{tuple=tuple} .. err
                    .. log_string.suffix(tuple[constant.SESS_ID]))
            return
        end
        if not ip_pool.release_IP(clientIP) then
            -- Already logged
            return
        end
    end
end


local function count_user_active_sessions(login, host)
    local num = 0
    for _, tuple in box.space[constant.SESS_SPACE_NAME].index[constant.IDX_LOGIN_PORTAL]:pairs({ login, host }, {iterator = box.index.EQ}) do
        if tuple[constant.SESS_STATE] == constant.SESS_ACTIVE_STATE or tuple[constant.SESS_STATE] == constant.SESS_PARKED_STATE then
            num = num + 1
        end
    end
    return num
end


local function lease_ip_for_resource(host, tunnel_name)
    local parsed_host = hostparse.parse(host)
    local site = parsed_host[1]
    local port = parsed_host[2]
    return ip_pool.lease_IP(site, port, tunnel_name)
end


local function create_session(hashed_id, host, resources, start_time, expiry_time, login, user, cert_serial, auth_type,
                              auth_algo, extra_data, encrypted_pass, state, state_expiry_time, tunnel_name)
    if auth_algo ~= constant.SESS_ALGO_GOST and auth_algo ~= constant.SESS_ALGO_OTHER then
        return constant.TNT_INTERNAL_ERR, "Unexpected auth algo (" .. tostring(auth_algo) .. ")", 0
    end

    -- Id sets when unparking (get_active_session_with_expiry_update)
    local active_node_id = ''

    local client_ip = 0
    if tunnel_name ~= nil then
        client_ip = lease_ip_for_resource(host, tunnel_name)
        if client_ip == nil then
            return constant.TNT_RUN_OUT_OF_IP, "No ip for host " .. host .. " and resource " .. tunnel_name, 0
        end
    end

    local sess = box.tuple.new{hashed_id, host, resources, start_time, expiry_time, login, user,
                               client_ip, cert_serial, auth_type, auth_algo, extra_data, encrypted_pass, active_node_id,
                               state, state_expiry_time, ''}
    local new_sess_hmac, err = ngate.calc_session_HMAC(sess)
    if err ~= nil then
        if client_ip ~= 0 then
            if not ip_pool.release_IP(client_ip) then
                log.error(log_string.prefix{tuple=sess} .. 'Can not release IP on creation error' .. log_string.suffix(sess[constant.SESS_ID]))
            end
        end
        return constant.TNT_INTERNAL_ERR, err, 0
    end
    sess = sess:update({
                            {'=', constant.SESS_HMAC, new_sess_hmac},
                        })
    local updated_sess = box.space[constant.SESS_SPACE_NAME]:insert(sess)
    if updated_sess == nil or updated_sess[constant.SESS_HMAC] ~= new_sess_hmac then
        if client_ip ~= 0 then
            if not ip_pool.release_IP(client_ip) then
                log.error(log_string.prefix{tuple=sess} .. 'Can not release IP on creation error' .. log_string.suffix(sess[constant.SESS_ID]))
            end
        end
        log.error(log_string.prefix{tuple=sess} .. 'Can not insert session' .. log_string.suffix(sess[constant.SESS_ID]))
        return constant.TNT_INTERNAL_ERR, "Can not insert session", 0
    end
    return constant.TNT_NO_ERR, nil, client_ip
end


local function create_active_session(hashed_id, host, resources, start_time, expiry_time, login, user, cert_serial,
                                     auth_type, auth_algo, extra_data, encrypted_pass, max_active_sessions,
                                     tunnel_name)
    if not extra_data then
        extra_data = ''
    end
    if max_active_sessions ~= nil and max_active_sessions ~= 0 and count_user_active_sessions(login, host) >= max_active_sessions then
        return constant.TNT_SESSIONS_LIMIT_EXCEEDED_ERR, "Active sessions limit exceeded: " .. tostring(max_active_sessions), 0
    end
    local state_expiry_time = expiry_time
    if tunnel_name ~= nil then
        --- Tunnel session has limited time to connect to ip-ws-proxy
        state_expiry_time = math.floor(clock.time()) + 60 * (vars.config.session_connecting_timeout + constant.NO_REFRESH_THRESHOLD_MIN)
    end
    if state_expiry_time > expiry_time then
        state_expiry_time = expiry_time
    end
    return create_session(hashed_id, host, resources, start_time, expiry_time, login, user, cert_serial, auth_type,
                          auth_algo, extra_data, encrypted_pass, constant.SESS_ACTIVE_STATE, state_expiry_time,
                          tunnel_name)
end


local function create_extra_auth_session(hashed_id, host, resources, start_time, expiry_time, login, user, cert_serial,
                                         auth_type, auth_algo, extra_data, encrypted_pass)
    local state_expiry_time = math.floor(clock.time()) + 60 * vars.config.session_extra_auth_timeout
    return create_session(hashed_id, host, resources, start_time, expiry_time, login, user, cert_serial, auth_type,
                          auth_algo, extra_data, encrypted_pass, constant.SESS_EXTRA_AUTH_STATE, state_expiry_time,
                          nil)
end


local function get_session(host, hashed_id)
    local tuple = box.space[constant.SESS_SPACE_NAME].index[0]:get({hashed_id})

    if tuple == nil then
        log.warn(log_string.prefix{tuple=tuple} .. 'Session not found.'
                .. log_string.suffix(hashed_id))
        return nil
    end

    if tuple[constant.SESS_STATE] == constant.SESS_ABORTED_STATE then
        log.warn(log_string.prefix{tuple=tuple} .. 'Session aborted!'
                .. log_string.suffix(hashed_id))
        return nil
    end

    if tuple[constant.SESS_STATE] == constant.SESS_IP_RELEASE_STATE then
        log.warn(log_string.prefix{tuple=tuple} .. 'Session aborted (ip release waiting)!'
                .. log_string.suffix(hashed_id))
        return nil
    end

    if tuple[constant.SESS_HOST] == host or (tuple[constant.SESS_HOST] .. ':443') == host then
        return tuple
    end

    log.error(log_string.prefix{tuple=tuple} .. 'Session host mismatch: '
            .. tuple[constant.SESS_HOST] .. ' expected ' .. host .. ' found.' .. log_string.suffix(hashed_id))
    return nil
end


local function get_extra_auth_session(host, hashed_id)
    local sess = get_session(host, hashed_id)

    if sess == nil then
        return nil
    end

    if sess[constant.SESS_STATE] ~= constant.SESS_EXTRA_AUTH_STATE then
        log.warn(log_string.prefix{tuple=sess} .. 'Session found, but state is not extra_auth!'
                .. log_string.suffix(sess))
        return nil
    end

    return sess
end


local function get_active_session(host, hashed_id)
    local sess = get_session(host, hashed_id)

    if sess == nil then
        return nil
    end

    if sess[constant.SESS_STATE] ~= constant.SESS_ACTIVE_STATE then
        log.warn(log_string.prefix{tuple=sess} .. 'Session found, but state is not active!'
                .. log_string.suffix(sess))
        return nil
    end

    return sess
end


local function get_active_session_with_expiry_update(host, hashed_id)
    local sess = get_active_session(host, hashed_id)

    if sess == nil then
        return nil
    end

    local cur_time = math.floor(clock.time())

    if sess[constant.SESS_STATE_EXPIRY_TIME] - cur_time <= constant.NO_REFRESH_THRESHOLD_MIN * 60 then
        log.info(log_string.prefix{tuple=sess} .. 'Session state about to expire, deny expiry_update.' .. log_string.suffix(sess))
        return nil
    end

    if sess[constant.SESS_ACTIVE_NODE] == vars.config.selfCodename then
        -- Already updated
        return sess
    elseif sess[constant.SESS_ACTIVE_NODE] ~= '' then
--     	-- Seems session update before refresh. BAN IT
        log.error(log_string.prefix{tuple=sess} .. 'Session expiry updating with id related to another node prohibited ' .. sess[constant.SESS_ACTIVE_NODE] .. log_string.suffix(sess))
        return nil
    end

    log.info(log_string.prefix{tuple=sess} .. 'Updating active session state expiration...' .. log_string.suffix(sess))

    local tuple, err = update_session(sess, {
                               {'=', constant.SESS_ACTIVE_NODE, vars.config.selfCodename},
                               {'=', constant.SESS_STATE_EXPIRY_TIME, sess[constant.SESS_EXPIRY_TIME]}
                            } )
    if err ~= nil then
        -- Already logged
        return nil
    end
    return tuple
end


local function get_parked_session(host, hashed_id)
    local sess = get_session(host, hashed_id)

    if sess == nil then
        return nil
    end

    if sess[constant.SESS_STATE] ~= constant.SESS_PARKED_STATE then
        log.warn(log_string.prefix{tuple=sess} .. 'Session found, but it has not parked state.' .. log_string.suffix(sess))
        return nil
    end

    return sess
end


local function check_algo(client_algo, sess)
    if client_algo == "GOST" then
        return sess[constant.SESS_AUTH_ALGO] == constant.SESS_ALGO_GOST
    elseif client_algo == "Other" then
        return sess[constant.SESS_AUTH_ALGO] == constant.SESS_ALGO_OTHER
    else
        return false
    end
end


local function upgrade_session(host, client_algo, hashed_old_id, hashed_new_id, make_active, resources, extra_data,
                               max_active_sessions, tunnel_name)
    local sess = get_session(host, hashed_old_id)

    if sess == nil then
        return constant.TNT_SESSION_NOT_FOUND_ERR, "No session found for upgrade", 0
    end

    if sess[constant.SESS_STATE] ~= constant.SESS_EXTRA_AUTH_STATE then
        log.warn('Request for upgrade non 2 auth state session ' .. hashed_new_id)
        return constant.TNT_SESSION_NOT_FOUND_ERR, "No valid session for upgrade", 0
    end

    if not check_algo(client_algo, sess) then
        log.error(log_string.prefix{tuple=sess} .. 'Invalid client algorithm - ' .. tostring(client_algo)
                .. log_string.suffix(sess))
        return constant.TNT_SESSION_NOT_FOUND_ERR, "Wrong client algo", 0
    end

    log.info(log_string.prefix{tuple=sess} .. 'Upgrade session into ' .. hashed_new_id .. ' ...' .. log_string.suffix(sess))

    if not extra_data then
        extra_data = ''
    end

    if sess[constant.SESS_CLIENT_IP] ~= 0 then
        --- Only possible when ip was leased on create_extra_auth_session, that is not possible, but... Let's check it (:
        log.error(log_string.prefix{tuple=sess} .. 'Client IP already exists ' .. tostring(sess[constant.SESS_CLIENT_IP])
                  .. log_string.suffix(sess))
        return constant.TNT_INTERNAL_ERR, "Client IP already exists", 0
    end

    if not resources then
        resources = sess[constant.SESS_RESOURCES]
    end

    local new_sess
    if make_active then
        local login = sess[constant.SESS_LOGIN_NAME]
        if max_active_sessions ~= nil and max_active_sessions ~= 0 and count_user_active_sessions(login, host) >= max_active_sessions then
            return constant.TNT_SESSIONS_LIMIT_EXCEEDED_ERR, "Active sessions limit exceeded: " .. tostring(max_active_sessions), 0
        end

        local client_ip = 0

        if tunnel_name ~= nil then
            client_ip = lease_ip_for_resource(host, tunnel_name)
            if client_ip == nil then
                return constant.TNT_RUN_OUT_OF_IP, "No ip for host " .. host .. " and resource " .. tunnel_name, 0
            end
        end

        new_sess = sess:update({
            {'=', constant.SESS_ID, hashed_new_id},
            {'=', constant.SESS_STATE, constant.SESS_ACTIVE_STATE},
            {'=', constant.SESS_STATE_EXPIRY_TIME, sess[constant.SESS_EXPIRY_TIME]},
            {'=', constant.SESS_RESOURCES, resources},
            {'=', constant.SESS_EXTRA_DATA, extra_data},
            {'=', constant.SESS_CLIENT_IP, client_ip},
        })
    else
        if tunnel_name ~= nil then
            log.error(log_string.prefix{tuple=sess} .. 'Attempt to lease IP on non active upgrade banned' .. log_string.suffix(sess))
            return constant.TNT_INTERNAL_ERR, "Attempt to lease IP on non active upgrade banned", 0
        end

        local state_expiry_time = math.floor(clock.time()) + 60 * vars.config.session_extra_auth_timeout
        new_sess = sess:update({
            {'=', constant.SESS_ID, hashed_new_id},
            {'=', constant.SESS_STATE_EXPIRY_TIME, state_expiry_time},
            {'=', constant.SESS_RESOURCES, resources},
            {'=', constant.SESS_EXTRA_DATA, extra_data}
        })
    end
    local new_sess_hmac, err = ngate.calc_session_HMAC(new_sess)
    if err ~= nil then
        if sess[constant.SESS_CLIENT_IP] ~= 0 then
            if not ip_pool.release_IP(sess[constant.SESS_CLIENT_IP]) then
                log.error(log_string.prefix{tuple=sess} .. 'Can not release IP on upgrade error' .. log_string.suffix(sess[constant.SESS_ID]))
            end
        end
        return constant.TNT_INTERNAL_ERR, err, 0
    end
    new_sess = new_sess:update({
        {'=', constant.SESS_HMAC, new_sess_hmac},
    })

    -- We don not want to release ip
    local _, err = abort_session(sess, 'Upgrading')
    if err ~= nil then
        log.error(log_string.prefix{tuple=new_sess} .. 'Can not upgrade session: ' .. err .. log_string.suffix(new_sess[constant.SESS_ID]))
        return constant.TNT_INTERNAL_ERR, "Can not abort previous session", 0
    end

    local updated_sess = box.space[constant.SESS_SPACE_NAME]:insert(new_sess)
    if updated_sess == nil or updated_sess[constant.SESS_HMAC] ~= new_sess_hmac then
        if sess[constant.SESS_CLIENT_IP] ~= 0 then
            if not ip_pool.release_IP(sess[constant.SESS_CLIENT_IP]) then
                log.error(log_string.prefix{tuple=sess} .. 'Can not release IP on upgrade error' .. log_string.suffix(sess[constant.SESS_ID]))
            end
        end
        log.error(log_string.prefix{tuple=new_sess} .. 'Can not upgrade session' .. log_string.suffix(new_sess[constant.SESS_ID]))
        return constant.TNT_INTERNAL_ERR, "Can not insert session", 0
    end

    return constant.TNT_NO_ERR, nil, new_sess[constant.SESS_CLIENT_IP]
end


local function park_session(host, hashed_id)
    local sess = get_active_session(host, hashed_id)

    if sess == nil then
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    log.info(log_string.prefix{tuple=sess} .. 'Parking session...' .. log_string.suffix(sess))
    local state_expiry_time = math.floor(clock.time()) + 60 * (vars.config.session_parking_timeout + constant.NO_REFRESH_THRESHOLD_MIN)

    local tuple, err = update_session(sess, {
                               {'=', constant.SESS_ACTIVE_NODE, ''},
                               {'=', constant.SESS_STATE, constant.SESS_PARKED_STATE },
                               {'=', constant.SESS_STATE_EXPIRY_TIME, state_expiry_time }
                            } )
    if err ~= nil then
        return nil, constant.TNT_INTERNAL_ERR
    end
    return tuple, constant.TNT_NO_ERR
end


local function abort_session_by_user(host, client_algo, id)
    local sess = get_session(host, id)

    if sess == nil then
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    if not check_algo(client_algo, sess) then
        log.error(log_string.prefix{tuple=sess} .. 'Invalid client algorithm - ' .. tostring(client_algo)
                .. log_string.suffix(sess))
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    if sess[constant.SESS_STATE] ~= constant.SESS_EXTRA_AUTH_STATE and
       sess[constant.SESS_STATE] ~= constant.SESS_ACTIVE_STATE and
       sess[constant.SESS_STATE] ~= constant.SESS_PARKED_STATE then
        log.error(log_string.prefix{tuple=sess} .. 'Attempt to abort strange state session - ' .. log_string.suffix(sess))
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    local err
    sess, err = kill_session(sess, 'Aborted by user', false)
    if err then
        log.error(log_string.prefix{tuple=sess} .. 'Abort failed - ' .. err .. log_string.suffix(sess))
        return nil, constant.TNT_INTERNAL_ERR
    end
    return sess, constant.TNT_NO_ERR
end


local function refresh_session(host, client_algo, hashed_old_id, hashed_new_id)
    local sess = get_session(host, hashed_old_id)

    if sess == nil then
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    if sess[constant.SESS_STATE] ~= constant.SESS_PARKED_STATE and sess[constant.SESS_STATE] ~= constant.SESS_ACTIVE_STATE then
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    if not check_algo(client_algo, sess) then
        log.error(log_string.prefix{tuple=sess} .. 'Invalid client algorithm - ' .. tostring(client_algo)
                .. log_string.suffix(sess))
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    log.info(log_string.prefix{tuple=sess} .. 'Refreshing session into ' .. hashed_new_id .. ' ...' .. log_string.suffix(sess))

    local cur_time = math.floor(clock.time())

    if sess[constant.SESS_EXPIRY_TIME] - cur_time <= constant.NO_REFRESH_THRESHOLD_MIN * 60 then
        log.info(log_string.prefix{tuple=sess} .. 'Session about to expire, deny refreshing.' .. log_string.suffix(sess))
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    if sess[constant.SESS_STATE_EXPIRY_TIME] - cur_time <= constant.NO_REFRESH_THRESHOLD_MIN * 60 then
        log.info(log_string.prefix{tuple=sess} .. 'Session state about to expire, deny refreshing.' .. log_string.suffix(sess))
        return nil, constant.TNT_SESSION_NOT_FOUND_ERR
    end

    local state_expiry_time = sess[constant.SESS_EXPIRY_TIME]
    if sess[constant.SESS_CLIENT_IP] ~= 0 then
        --- Tunnel session has limited time to connect to ip-ws-proxy
        state_expiry_time = math.floor(clock.time()) + 60 * (vars.config.session_connecting_timeout + constant.NO_REFRESH_THRESHOLD_MIN)
    end
    if state_expiry_time > sess[constant.SESS_EXPIRY_TIME] then
        state_expiry_time = sess[constant.SESS_EXPIRY_TIME]
    end

    local new_sess = sess:update({
                            {'=', constant.SESS_ID, hashed_new_id},
                            {'=', constant.SESS_ACTIVE_NODE, ''},
                            {'=', constant.SESS_STATE, constant.SESS_ACTIVE_STATE},
                            {'=', constant.SESS_STATE_EXPIRY_TIME, state_expiry_time},
                        })
    local new_sess_hmac, err = ngate.calc_session_HMAC(new_sess)
    new_sess = new_sess:update({
                            {'=', constant.SESS_HMAC, new_sess_hmac},
                        })

    -- We don not want to release ip
    local _, err = abort_session(sess, 'Refreshing')
    if err ~= nil then
        log.error(log_string.prefix{tuple=new_sess} .. 'Can not refresh session: ' .. err .. log_string.suffix(new_sess[constant.SESS_ID]))
        return nil, constant.TNT_INTERNAL_ERR
    end

    local updated_sess = box.space[constant.SESS_SPACE_NAME]:insert(new_sess)
    if updated_sess == nil or updated_sess[constant.SESS_HMAC] ~= new_sess_hmac then
        log.error(log_string.prefix{tuple=new_sess} .. 'Can not refresh session' .. log_string.suffix(new_sess[constant.SESS_ID]))
        return nil, constant.TNT_INTERNAL_ERR
    end

    return new_sess, constant.TNT_NO_ERR
end


local function check_resource_access(host, hashed_session_id, resource_name, remote_addr, client_algo)
    local login = '<unknown>'
    local username = ''

    local sess = get_active_session(host, hashed_session_id)
    if sess == nil then
        return { false, login, username, nil }
    end

    login = sess[constant.SESS_LOGIN_NAME]
    username = sess[constant.SESS_USER_NAME]

    if not check_algo(client_algo, sess) then
        log.error(log_string.prefix{tuple=sess, remote_addr=remote_addr} .. 'Invalid client algorithm - ' .. tostring(client_algo)
                .. log_string.suffix(sess))
        return { false, login, username, sess }
    end

    local bin_res_list = sess[constant.SESS_RESOURCES]
    local res_list = msgpack.decode(bin_res_list)

    if res_list == nil then
        log.error(log_string.prefix{tuple=sess, remote_addr=remote_addr} .. 'Session resource info damaged!'
                .. log_string.suffix(sess))
        return { false, login, username, sess }
    end

    local cur_time = math.floor(clock.time())
    for _, val in ipairs(res_list) do
        if resource_name == val['name'] or resource_name == '/' .. val['name'] .. '/' then
            if (cur_time + 20) >= val['grant_start_time'] and (cur_time - 20) <= val['grant_end_time'] then
                return { true, login, username, sess }
            else
                log.info (log_string.prefix{tuple=sess, remote_addr=remote_addr} .. 'Res name: ' .. val['name'] ..
                        ' access denied due to time constraints.' .. log_string.suffix(sess))
                log.verbose(log_string.prefix{tuple=sess, remote_addr=remote_addr} .. 'Cur time: ' .. cur_time
                        .. log_string.suffix(sess))
                log.verbose(log_string.prefix{tuple=sess, remote_addr=remote_addr} .. 'Res  gst: '
                        .. val['grant_start_time'] .. log_string.suffix(sess))
                log.verbose(log_string.prefix{tuple=sess, remote_addr=remote_addr} .. 'Res  get: '
                        .. val['grant_end_time'] .. log_string.suffix(sess))
                return { false, login, username, sess }
            end
        end
    end

    return { false, login, username, sess }
end


local function search_sessions(sess_id, auth_type, username, login, host, cert_serial, client_ip, state)
    local total_sessions = box.space[constant.SESS_SPACE_NAME]:count()
    if sess_id ~= nil then
        local tuple = box.space[constant.SESS_SPACE_NAME].index[0]:get({sess_id})
        if tuple == nil then
            return 0, {}, total_sessions
        end
        return 1, {tuple}, total_sessions
    end

    local top_matches = {}
    local matches_num = 0

    local index = 0
    local yeilding = 0
    local iterator = box.index.ALL

    if cert_serial ~= nil then
        index = constant.IDX_CERT_SERIAL
        iterator = box.index.EQ
    end

    for _, tuple in box.space[constant.SESS_SPACE_NAME].index[index]:pairs(cert_serial, {iterator = iterator}) do
        repeat  --elegant way to "continue"
            if yeilding >= constant.SEARCH_SESS_PER_ITERATION then
                fiber.yield()
                yeilding = 0
            end
            yeilding = yeilding + 1
            if state == 'active' then
                if tuple[constant.SESS_STATE] ~= constant.SESS_ACTIVE_STATE and tuple[constant.SESS_STATE] ~= constant.SESS_PARKED_STATE then
                    break
                end
            elseif state == 'auth' then
                if tuple[constant.SESS_STATE] ~= constant.SESS_EXTRA_AUTH_STATE then
                    break
                end
            else
                if tuple[constant.SESS_STATE] >= constant.SESS_IP_RELEASE_STATE then
                    break
                end
            end
            if auth_type ~= nil then
                if tuple[constant.SESS_AUTH_TYPE] ~= auth_type then
                    break
                end
            end
            if username ~= nil then
                if tuple[constant.SESS_USER_NAME] ~= username then
                    break
                end
            end
            if login ~= nil then
                if tuple[constant.SESS_LOGIN_NAME] ~= login then
                    break
                end
            end
            if host ~= nil then
                if tuple[constant.SESS_HOST] ~= host then
                    break
                end
            end
            if client_ip ~= nil then
                if tuple[constant.SESS_CLIENT_IP] ~= client_ip then
                    break
                end
            end
            matches_num = matches_num + 1
            table.insert(top_matches, tuple)
            if matches_num >= constant.MAX_SEARCH_RESULTS then
                return matches_num, top_matches, total_sessions
            end
        until true
    end

    return matches_num, top_matches, total_sessions
end

local function abort_sessions_by_id(sess_ids)
    local deleted = {}
    local num = 1
    for i, sess_id in ipairs(sess_ids) do
        local tuple = box.space[constant.SESS_SPACE_NAME].index[0]:get({sess_id})
        if tuple ~= nil then
            kill_session(tuple, 'Deleting session by id', false)
            deleted[num] = tuple[constant.SESS_ID]
            num = num + 1
        end
        if i % constant.SEARCH_SESS_PER_ITERATION == 0 then
            fiber.yield()
        end
    end
    -- second value is error
    return deleted, nil
end

local function abort_sessions_by_cert_serial(serials)
    local deleted = {}
    local num = 1
    local scnt = 1
    for _, serial in ipairs(serials) do
        for _, tuple in box.space[constant.SESS_SPACE_NAME].index[constant.IDX_CERT_SERIAL]:pairs(serial, {iterator = box.index.EQ}) do
            kill_session(tuple, 'Deleting session by cert serial', false)
            deleted[num] = tuple[constant.SESS_ID]
            num = num + 1
            scnt = scnt + 1
        end
        scnt = scnt + 1
        if scnt % constant.SEARCH_SESS_PER_ITERATION == 0 then
            fiber.yield()
        end
    end
    -- second value is error
    return deleted, nil
end

local function abort_sessions_by_user_unique_id(uids)
    local deleted = {}
    local num = 1
    local scnt = 1
    for _, tuple in box.space[constant.SESS_SPACE_NAME].index[0]:pairs(nil, {iterator = box.index.ALL}) do
        for _, uid in ipairs(uids) do
            if tuple[constant.SESS_LOGIN_NAME] == uid then
                kill_session(tuple, 'Deleting session by login name', false)
                deleted[num] = tuple[constant.SESS_ID]
                num = num + 1
                break
            end
            if scnt % constant.SEARCH_SESS_PER_ITERATION == 0 then
                fiber.yield()
            end
        end
        scnt = scnt + 1
    end
    -- second value is error
    return deleted, nil
end

local function abort_sessions_by_ip(ips)
    local deleted = {}
    local num = 1
    local scnt = 1
    for _, tuple in box.space[constant.SESS_SPACE_NAME].index[0]:pairs(nil, {iterator = box.index.ALL}) do
        for _, ip in ipairs(ips) do
            if tuple[constant.SESS_CLIENT_IP] == ip then
                kill_session(tuple, 'Deleting session by ip', false)
                deleted[num] = tuple[constant.SESS_ID]
                num = num + 1
                break
            end
            if scnt % constant.SEARCH_SESS_PER_ITERATION == 0 then
                fiber.yield()
            end
        end
        scnt = scnt + 1
    end
    -- second value is error
    return deleted, nil
end

local function init(tnt_config)
    vars.config = tnt_config
    local err = ngate.init(vars.config.sessionKey, vars.config.sessionExpKey)
    if err then
        log.error('Can not initialize ngate tnt plugin: ' .. err)
        return false, err
    end
    box.once('create_sessions_space', function() create_sessions_space(vars.config.login_portal_tnt_index_enabled) end)
    box.once('create_killed_sessions_space', create_killed_sessions_space)
    box.space[constant.SESS_SPACE_NAME]:before_replace(conflict_resolution)
    return true, nil
end


local exports = {
    init                                  = init,
    get_extra_auth_session                = get_extra_auth_session,
    get_active_session                    = get_active_session,
    get_active_session_with_expiry_update = get_active_session_with_expiry_update,
    get_parked_session                    = get_parked_session,
    park_session                          = park_session,
    abort_session_by_user                 = abort_session_by_user,
    refresh_session                       = refresh_session,
    check_resource_access                 = check_resource_access,
    create_active_session                 = create_active_session,
    create_extra_auth_session             = create_extra_auth_session,
    upgrade_session                       = upgrade_session,
    search_sessions                       = search_sessions,
    abort_sessions_by_id                  = abort_sessions_by_id,
    abort_sessions_by_cert_serial         = abort_sessions_by_cert_serial,
    abort_sessions_by_user_unique_id      = abort_sessions_by_user_unique_id,
    abort_sessions_by_ip                  = abort_sessions_by_ip,
    kill_session                          = kill_session,
    check_ip_release                      = check_ip_release,
    ngate                                 = ngate,
    get_killed_sessions                   = get_killed_sessions,
    remove_killed_sessions                = remove_killed_sessions,
}

return exports
