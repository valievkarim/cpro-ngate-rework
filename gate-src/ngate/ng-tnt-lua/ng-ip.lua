local strict = require('strict')
strict.on()

local math   = require('math')


local function ip_to_string(clientIP)
    local byte0 = clientIP - math.floor(clientIP/256)*256
    clientIP = math.floor(clientIP / 256)
    local byte1 = clientIP - math.floor(clientIP/256)*256
    clientIP = math.floor(clientIP / 256)
    local byte2 = clientIP - math.floor(clientIP/256)*256
    clientIP = math.floor(clientIP / 256)
    local byte3 = clientIP - math.floor(clientIP/256)*256

    return byte3 .. '.' .. byte2 .. '.' .. byte1 .. '.' .. byte0
end


local exports = {
    ip_to_string = ip_to_string
}

return exports
