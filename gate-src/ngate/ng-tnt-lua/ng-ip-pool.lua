local strict = require('strict')
strict.on()

local log         = require('log')

local ip          = require('ng-ip')
local ip_queue    = require('ng-ip-queue')


local vars = {}

local function is_IP_ours(clientIP)
    local qn = vars.ip_ranges:get_queue_name(clientIP)
    if qn == nil or qn == '' then
        return false
    end
    return true
end


local function make_queue_desc(site, site_port, res_name)
    return site .. ':' .. site_port .. '/' .. res_name
end


local function get_queue_name(site, port, resource)
    local res = nil
    for _, val in ipairs(vars.ip_ranges.ranges) do
        if val.site == site and val.site_port == port and val.res_name == resource then
            res = val.queue_name
            break
        end
    end

    return res
end


local function create_ip_pool(queue_name, start_ip, end_ip)
    log.info('Creating IP pool ' .. queue_name .. ' ' .. start_ip .. '-' .. end_ip)
    log.info('Creating IP pool ' .. queue_name .. ' '
             .. ip.ip_to_string(start_ip) .. '-' .. ip.ip_to_string(end_ip))

    if start_ip > end_ip then
        log.error('Start IP is after end IP. Nothing to create!')
        return false
    end

    ip_queue.create_ip_queue(queue_name)
    for new_ip = start_ip, end_ip do
        if not ip_queue.put_ip_to_queue(queue_name, new_ip) then
            log.error('Unable to add IP ' .. new_ip .. '(' .. ip.ip_to_string(new_ip) .. ') to pool!')
            return false
        end
    end

    log.info('IP pool ' .. queue_name .. ' ' .. start_ip .. '-' .. end_ip .. ' created.')
    log.info('IP pool ' .. queue_name .. ' '
             .. ip.ip_to_string(start_ip) .. '-' .. ip.ip_to_string(end_ip) .. ' created.')


    return true
end


local function lease_IP_from_queue(queue_name, queue_desc)

    local task = ip_queue.get_ip_from_queue(queue_name)
    if task == nil then
        log.error('IP pool ' .. queue_name .. ' ('.. queue_desc ..') run out of IP addresses!')
        return nil
    end

    local clientIP = task
    log.info('Leasing our IP ' .. clientIP .. ' (' .. ip.ip_to_string(clientIP) .. ') for ' .. queue_desc)

    return clientIP
end


local function release_IP(clientIP)
    if not is_IP_ours(clientIP) then
        log.error('Attempt to release non-our IP ' .. clientIP .. ' (' .. ip.ip_to_string(clientIP) .. ')')
        return false
    end

    log.info('Releasing our IP ' .. clientIP .. ' (' .. ip.ip_to_string(clientIP) .. ')')

    local qn = vars.ip_ranges:get_queue_name(clientIP)

    if not ip_queue.put_ip_to_queue(qn, clientIP) then
        log.error('Unable to release IP ' .. clientIP .. '(' .. ip.ip_to_string(clientIP) .. ') to pool!')
        return false
    end


    return true
end


local function create_IP_ranges()

    for key, val in ipairs(vars.ip_ranges.ranges) do
        local queue_name = val.queue_name
        local queue_desc = make_queue_desc(val.site, val.site_port, val.res_name)

        vars.ip_ranges.ranges[key]['queue_desc'] = queue_desc

        log.info('IP range ' .. queue_name .. ' (' .. queue_desc .. ') created.')
    end
end


local function create_pools()
    for _, val in ipairs(vars.all_ip_ranges.ranges) do
        local res = create_ip_pool(val.queue_name, val.startIP, val.endIP)
        if not res then
            log.error('Failed to create IP pool ' .. val.queue_name .. '(' .. val.queue_desc .. ')')
        end
    end
end


local function create(our_ip_ranges)
    if vars.ip_ranges ~= nil then
        log.error('IP ranges already initialized!')
        return
    end

    vars.ip_ranges = our_ip_ranges

    create_IP_ranges()
end


local function create_ip_pools(all_ip_ranges)
    if vars.all_ip_ranges ~= nil then
        log.error('IP pools already initialized!')
        return
    end

    vars.all_ip_ranges = all_ip_ranges

    box.once('ip_pools', create_pools)
end


local function lease_IP(site, port, resource)
    local qn = get_queue_name(site, port, resource)
    local qd = make_queue_desc(site, port, resource)
    if qn == nil then
        log.error('Unable to find IP pool for ' .. qd)
        return nil
    end

    local clientIP = lease_IP_from_queue(qn, qd)
    return clientIP
end

local function get_ip_pools_stat(all_IP_ranges)
    log.info('Getting IP pools statistics')
    local ranges= {}

    for _, val in pairs(all_IP_ranges.ranges) do
        local name = val.queue_name
        local startIP, endIP, err = ip_queue.get_start_and_end_ip(all_IP_ranges, name)
        if err ~= nil then
            return nil, err
        end

        local queue_size, err = ip_queue.get_queue_size(all_IP_ranges, name)
        if queue_size == nil then
            return queue_size, err
        end

        local free_queue_size, err = ip_queue.get_number_of_free_ip(name)
        if free_queue_size == nil then
            return free_queue_size, err
        end

        local ip_range = {
            site = val.site,
            site_port = val.site_port,
            res_name = val.res_name,
            startIP = startIP,
            endIP = endIP,
            queue_size = queue_size,
            free_queue_size = free_queue_size,
            node_ID = val.node_ID
        }
        table.insert(ranges, ip_range)
    end

    return ranges, nil
end

local exports = {
    create_ip_pools = create_ip_pools,
    create = create,
    lease_IP = lease_IP,
    release_IP = release_IP,
    is_IP_ours = is_IP_ours,
    get_ip_pools_stat = get_ip_pools_stat
}

return exports
