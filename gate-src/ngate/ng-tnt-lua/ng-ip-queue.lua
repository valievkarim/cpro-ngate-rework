local strict = require('strict')
strict.on()

local log = require('log')

local function create_ip_queue(queue_name)
    local space = box.space[queue_name]
    if space ~= nil then
        log.error(("IP queue '%s' already exists"):format(queue_name))
        return nil
    end

    local space_opts         = {}
    local if_not_exists      = false
    space_opts.engine        = 'memtx'
    space_opts.format = {
        {name = 'task_id', type = 'unsigned'},
        {name = 'clientIP', type = 'unsigned'}
    }

    space = box.schema.create_space(queue_name, space_opts)
    space:create_index('task_id', {
        type = 'tree',
        parts = {1, 'unsigned'},
        if_not_exists = if_not_exists
    })
    return space
end

local function put_ip_to_queue(queue_name, clientIP)
    local space = box.space[queue_name]
    if space == nil then
        log.error(("IP queue '%s' doesn't exist"):format(queue_name))
        return nil
    end

    local max = space.index.task_id:max()
    local id = max and max[1] + 1 or 0
    local task = space:insert{id, clientIP}
    return task
end

local function get_ip_from_queue(queue_name)
    local space = box.space[queue_name]
    if space == nil then
        log.error(("IP queue '%s' doesn't exist"):format(queue_name))
        return nil
    end

    local clientIP
    local task = space.index.task_id:min()
--    log.error('get_ip_from_queue ' .. queue_name .. ': ' .. task)
    if task ~= nil and task[2] ~= nil and task[2] ~= 0 then
        clientIP = task[2]
        space:delete(task[1])
    end

    return clientIP
end

local function get_queue_size(ip_ranges, queue_name)
    for _, val in pairs(ip_ranges.ranges) do
        if val.queue_name == queue_name then
            local size =  val.endIP - val.startIP + 1
            return size, nil
        end
    end

    log.error(("IP queue '%s' doesn't exist"):format(queue_name))
    return nil, ("IP queue '%s' doesn't exist"):format(queue_name)
end

local function get_start_and_end_ip(ip_ranges, queue_name)
    for _, val in pairs(ip_ranges.ranges) do
        if val.queue_name == queue_name then
            return val.startIP, val.endIP, nil
        end
    end

    log.error(("IP queue '%s' doesn't exist"):format(queue_name))
    return nil, nil, ("IP queue '%s' doesn't exist"):format(queue_name)
end

local function get_number_of_free_ip(queue_name)
    local queue = box.space[queue_name]
    if queue == nil then
        log.error(("IP queue '%s' doesn't exist"):format(queue_name))
        return nil, ("IP queue '%s' doesn't exist"):format(queue_name)
    end

    local size = queue:count()
    return size, nil
end

local exports = {
    create_ip_queue = create_ip_queue,
    put_ip_to_queue = put_ip_to_queue,
    get_ip_from_queue = get_ip_from_queue,
    get_queue_size = get_queue_size,
    get_start_and_end_ip = get_start_and_end_ip,
    get_number_of_free_ip = get_number_of_free_ip
}

return exports
