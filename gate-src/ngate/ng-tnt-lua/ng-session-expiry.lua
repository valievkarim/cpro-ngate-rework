local strict = require('strict')
strict.on()

local log         = require('log')
local fiber       = require('fiber')
local clock       = require('clock')
local math        = require('math')
local ip_pool     = require('ng-ip-pool')
local ip_queue     = require('ng-ip-queue')

local constant    = require('ng-constant')

local ng_session = require('ng-session')

local vars = {}


local function proceed_expired_session(tuple)
    if tuple[constant.SESS_STATE_EXPIRY_TIME] ~= 0 then
        if tuple[constant.SESS_STATE] == constant.SESS_PARKED_STATE then
            ng_session.kill_session(tuple, 'Deleting expired parked session', true)
        elseif tuple[constant.SESS_STATE] == constant.SESS_ABORTED_STATE then
            ng_session.kill_session(tuple, 'Deleting expired aborted session', true)
        else
            ng_session.kill_session(tuple, 'Deleting expired session on state ' .. tuple[constant.SESS_STATE], true)
        end
    else
        ng_session.check_ip_release(tuple)
    end
end


local function scan_for_state_timeout_sessions(space_id, cur_time)
    local checked_tuples_count = 0

    log.verbose('PK Cur time:' .. cur_time)
    -- we have to check all expired (expiry_time < cur_time) sessions and sessions with zero time
    for _, tuple in box.space[space_id].index[constant.IDX_STATE_EXPIRY_TIME]:pairs(cur_time, { iterator = box.index.LT }) do
        checked_tuples_count = checked_tuples_count + 1
        proceed_expired_session(tuple, cur_time)
        -- find out if the worker can go to sleep
        if checked_tuples_count >= vars.sess_per_iteration then
            checked_tuples_count = 0
            fiber.yield()
            cur_time = math.floor(clock.time())
        end
    end
end


local function check_sessions_consistency(space_id, cur_time, selfNodeID)
    local checked_count = 0
    local expired_count = 0
    local active_count = 0
    local own_ip_active_count = 0
    local own_ip_wait_count = 0
    local own_ip_free_count = 0
    local own_ip_all_count = 0
    local all_ip_active_count = 0
    local all_ip_wait_count = 0
    local all_ip_free_count = 0
    local all_ip_all_count = 0

    if cur_time == nil then
        cur_time = math.floor(clock.time())
    end

    for _, session in box.space[space_id]:pairs() do
        checked_count = checked_count + 1
        if session[constant.SESS_STATE_EXPIRY_TIME] < cur_time then
            expired_count = expired_count + 1
        end
        if session[constant.SESS_STATE] == constant.SESS_ACTIVE_STATE then
            active_count = active_count + 1
        end
        local clientIP = session[constant.SESS_CLIENT_IP]
        if clientIP ~= 0 then
            if session[constant.SESS_STATE] == constant.SESS_ACTIVE_STATE or session[constant.SESS_STATE] == constant.SESS_PARKED_STATE then
                all_ip_active_count = all_ip_active_count + 1
                if ip_pool.is_IP_ours(clientIP) then
                    own_ip_active_count = own_ip_active_count + 1
                end
            elseif session[constant.SESS_STATE] ~= constant.SESS_ABORTED_STATE then
                all_ip_wait_count = all_ip_wait_count + 1
                if ip_pool.is_IP_ours(clientIP) then
                    own_ip_wait_count = own_ip_wait_count + 1
                end
            end
        end
    end
    for _, val in pairs(vars.all_ip_ranges.ranges) do
        local name = val.queue_name
        local queue_size, _ = ip_queue.get_queue_size(vars.all_ip_ranges, name)
        if queue_size ~= nil then
            all_ip_all_count = all_ip_all_count + queue_size
            if val.ownNodeID == selfNodeID then
                own_ip_all_count = own_ip_all_count + queue_size
            end
        end
        local free_queue_size, _ = ip_queue.get_number_of_free_ip(name)
        if free_queue_size ~= nil then
            all_ip_free_count = all_ip_free_count + free_queue_size
            if val.ownNodeID == selfNodeID then
                own_ip_free_count = own_ip_free_count + free_queue_size
            end
        end
    end
    if own_ip_all_count ~= own_ip_free_count + own_ip_wait_count + own_ip_active_count then
        log.error("Seems to miss some own node IPs!")
    end
    if all_ip_all_count ~= all_ip_free_count + all_ip_wait_count + all_ip_active_count then
        log.error("Seems to miss some IPs!")
    end
    local result = {
            checked_count = checked_count,
            expired_count = expired_count,
            active_count = active_count,
            own_ip_active_count = own_ip_active_count,
            own_ip_wait_count = own_ip_wait_count,
            own_ip_free_count = own_ip_free_count,
            own_ip_all_count = own_ip_all_count,
            all_ip_active_count = all_ip_active_count,
            all_ip_wait_count = all_ip_wait_count,
            all_ip_free_count = all_ip_free_count,
            all_ip_all_count = all_ip_all_count
    }
    return result
end


local worker_fiber = nil

-- get fiber id function
local function get_fiber_id(fib)
    local fid = 0
    if fib ~= nil and fib:status() ~= "dead" then
        fid = fib:id()
    end
    return fid
end


local function worker_loop()
    -- detach worker from the guardian and attach it to sched fiber
    fiber.self():name('Check for sessions expiration')
    log.info('Check for sessions expiration in space ID: ' .. vars.space_id)
    while true do
        local start_time = math.floor(clock.time())

        scan_for_state_timeout_sessions(vars.space_id, start_time)

        local end_time = math.floor(clock.time())

        if end_time > start_time + vars.rescan_interval then
            log.verbose('Session expiration interval is small: ' .. end_time - start_time)
        else
            -- iteration is complete, yield
            fiber.sleep(vars.rescan_interval + start_time - end_time)
        end
    end
end

local function guardian_loop()
    -- detach the guardian from the creator and attach it to sched
    -- Another name was too long(
    fiber.name("Guardian of sess exp fiber")
    log.info('Checking sessions expiration fiber.')

    while true do
        if get_fiber_id(worker_fiber) == 0 then
            -- create worker fiber
            worker_fiber = fiber.create(worker_loop)

            log.error("Session expiration fiber restarted.")
        end
        fiber.sleep(constant.EXPIRY_GUARD_FIBER_INTERVAL)
    end
end


local function start(space_id, all_IP_ranges, our_IP_ranges, rescan_interval, sess_per_iteration)
    vars.space_id = space_id
    vars.ip_ranges = our_IP_ranges
    vars.all_ip_ranges = all_IP_ranges
    vars.rescan_interval = rescan_interval
    vars.sess_per_iteration = sess_per_iteration
    if vars.rescan_interval == 0 then
        log.info('Session expiration check disabled.')
        return nil
    end
    return fiber.create(guardian_loop)
end


local exports = {
    start = start,
    check_sessions_consistency = check_sessions_consistency
    -- ,
    -- Don't know how to implement easily
    -- stop  = stop
}

return exports
