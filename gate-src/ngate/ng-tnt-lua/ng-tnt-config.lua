local strict = require('strict')
strict.on()

local log         = require('log')
local json        = require('json')
local fio         = require('fio')
local errno       = require('errno')
local table_print = require('table-print')
local constant    = require('ng-constant')


local function load_cnf_file(fname)
    local fh = fio.open(fname, { 'O_RDONLY' } )
    if fh == nil then
        log.error('Unable to open TNT configuration file \'' .. fname ..
                  '\': ' .. errno() .. " " .. errno.strerror())
        return nil
    end

    local fsize = fh:stat().size
    local res = fh:read(fsize)
    if res == nil then
        log.error('Error reading config file \'' .. fname ..
                  '\': ' .. errno() .. " " .. errno.strerror())
    end

    fh:close()

    return res
end


local function parse_cnf_string(cnf_string)
    if cnf_string == nil then
        return nil
    end

    log.verbose('Read configuration string ' .. cnf_string)

    local status, res = pcall(function () return json.decode(cnf_string)  end)
    if not status then
        log.error('Error parsing json config file: ' .. res)
        return nil
    end

    return res
end


local function load_config(fname)
    local file_content = load_cnf_file(fname)
    if file_content == nil then
        log.error('Error reading config file \'' .. fname .. '\'!')
        return nil
    end

    local config = parse_cnf_string(file_content)
    log.verbose("Parsed conf: " .. table_print.to_string(config))
    return config
end


-- luacheck: globals IP_range_set
IP_range_set = {}
IP_range_set.__index = IP_range_set


function IP_range_set:get_queue_name(curIP)
    if curIP == nil or curIP == 0 then
        return ''
    end

    local res = ''
    for _, v in ipairs(self.ranges) do
        if v.startIP <= curIP and v.endIP >= curIP then
            res = v.queue_name
            break
        end
    end

    return res
end


function IP_range_set:get_ranges()
    return self.ranges
end


-- luacheck: globals TNT_config
TNT_config = {}
TNT_config.__index = TNT_config


function TNT_config:get_listen_addr()
    if not self.valid then
        return nil
    end

    local res = self.tnt_listen_addr .. ':' .. self.tnt_listen_port

    return res
end


function TNT_config:get_replication_source()
    if not self.valid then
        return nil
    end

    if self.tnt_other_nodes == nil or #self.tnt_other_nodes == 0 then
        return nil
    end

    local res = {}
    -- Insert self-IP-address, so tarantool cluster would be happy.
    local selfIP = 'rep:' .. self.tnt_replicator_passwd .. '@' .. self.tnt_listen_addr .. ':' .. self.tnt_listen_port
    table.insert(res, selfIP)
    for _, val in pairs(self.tnt_other_nodes) do
        -- konstantin:secret_password@tarantool.org:3301
        local replica = 'rep:' .. self.tnt_replicator_passwd .. '@' .. val
        table.insert(res, replica)
    end

    return res
end


function TNT_config:get_all_IP_ranges()
    if not self.valid then
        return nil
    end

    local ranges = {}
    for _, val in pairs(self.ip_ranges) do
        local ip_range = {
            site = val.site,
            site_port = val.site_port,
            res_name = val.res_name,

            ownNodeID = val.ownNodeID,
            node_ID = val.node_ID,

            startIP = val.startIP,
            endIP = val.endIP,
            queue_name = val.range_ID,
            queue_desc = '<fill-in>'
        }
        table.insert(ranges, ip_range)
    end

    local res = {
        ranges = ranges
    }
    setmetatable(res, IP_range_set)

    return res
end


function TNT_config:get_our_IP_ranges()
    local all_ranges = self:get_all_IP_ranges()

    if all_ranges == nil then
        return nil
    end

    local our_ranges = {}

    for _, val in pairs(all_ranges.ranges) do
        if val.ownNodeID == self.selfNodeID then
            table.insert(our_ranges, val)
        end
    end

    local res = {
        ranges = our_ranges
    }
    setmetatable(res, IP_range_set)

    return res
end


function TNT_config:get_sess_storage_memtx_mem()
    if not self.valid then
        return nil
    end

    local res = self.session_storage_size * 1024 * 1024

    return res
end


local function new(tnt_cnf_fname, session_key_fname)
    local res = {}

    setmetatable(res, TNT_config)
    res.valid = false
    local cnf = load_config(tnt_cnf_fname)

    if cnf ~= nil then
        res.tnt_listen_addr            = cnf['ng-tnt-config'].tnt_listen_addr
        res.tnt_listen_port            = cnf['ng-tnt-config'].tnt_listen_port
        res.tnt_replicator_passwd      = cnf['ng-tnt-config'].tnt_replicator_passwd
        res.session_absolute_timeout   = cnf['ng-tnt-config'].session_absolute_timeout
        res.session_parking_timeout    = cnf['ng-tnt-config'].session_parking_timeout
        res.session_aborting_timeout   = cnf['ng-tnt-config'].session_aborting_timeout
        res.session_extra_auth_timeout = cnf['ng-tnt-config'].session_extra_auth_timeout
        res.session_connecting_timeout = cnf['ng-tnt-config'].session_connecting_timeout
        res.log_level                  = cnf['ng-tnt-config'].log_level
        res.tnt_other_nodes            = cnf['ng-tnt-config'].tnt_other_nodes
        res.selfNodeID                 = cnf['ng-tnt-config'].selfNodeID
        res.selfCodename               = cnf['ng-tnt-config'].selfCodename
        res.ip_ranges                  = cnf['ng-tnt-config'].ip_ranges
        res.session_storage_size       = cnf['ng-tnt-config'].session_storage_size
        res.use_syslog                 = cnf['ng-tnt-config'].use_syslog
        res.log_nonblock               = cnf['ng-tnt-config'].log_nonblock
        res.replication_sync_lag       = cnf['ng-tnt-config'].replication_sync_lag
        res.background                 = cnf['ng-tnt-config'].background
        res.login_portal_tnt_index_enabled = cnf['ng-tnt-config'].login_portal_tnt_index_enabled
        res.expiry_rescan_interval     = cnf['ng-tnt-config'].expiry_rescan_interval
        res.expiry_sess_per_iteration  = cnf['ng-tnt-config'].expiry_sess_per_iteration
        if res.background == nil then
            res.background = true
        end
        if res.expiry_rescan_interval == nil then
            res.expiry_rescan_interval = constant.EXPIRY_RESCAN_INTERVAL_DEFAULT
        end
        if res.expiry_sess_per_iteration == nil then
            res.expiry_sess_per_iteration = constant.EXPIRY_SESS_PER_ITERATION_DEFAULT
        end
        res.valid = true
    end

    -- It is not possible codename to be empty
    if type(res.selfCodename) ~= 'string' or res.selfCodename == '' then
        log.error('selfCodename is missing. It is a bug. Please report it. Using NodeID instead')
        res.selfCodename = res.selfNodeID
    end

    local session_key = load_config(session_key_fname)
    if session_key ~= nil then
        res.sessionKey    = session_key['Key']
        res.sessionExpKey = session_key['ExpKey']
        res.valid = true and res.valid and (res.sessionKey ~= nil) and (res.sessionExpKey ~= nil)
    end

    return res

end


local exports = {
    new = new
}

return exports