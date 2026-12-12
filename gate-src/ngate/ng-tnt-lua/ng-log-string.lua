local constant = require('ng-constant')
local ng_ip    = require('ng-ip')

local exports = {}

function exports.prefix(params)
    local p = params.remote_addr or 'None'
    if type(params.tuple) == 'nil' then
        return '-  - ' .. p .. ' None '
    elseif type(params.tuple) == 'string' then
        return '-  - ' .. p .. ' ' .. params.tuple .. ' '
    elseif type(params.tuple) == 'table' or type(params.tuple) == 'cdata' then
        local login = params.tuple[constant.SESS_LOGIN_NAME] or ''
        local ip = 'None'
        if params.tuple[constant.SESS_CLIENT_IP] ~= 0 then
            ip = ng_ip.ip_to_string(params.tuple[constant.SESS_CLIENT_IP])
        end
        return '- ' .. login .. ' - ' .. p .. ' ' .. ip .. ' '
    else
        return p .. ' ' .. tostring(params.tuple) .. ' '
    end
end

function exports.suffix(tuple)
    if type(tuple) == 'nil' then
        return ' - '
    elseif type(tuple) == 'string' then
        return ' - ' .. tuple
    elseif type(tuple) == 'table' or type(tuple) == 'cdata' then
        return ' - ' .. (tuple[constant.SESS_ID] or '')
    else
        return ' - ' .. tostring(tuple)
    end
end

return exports
