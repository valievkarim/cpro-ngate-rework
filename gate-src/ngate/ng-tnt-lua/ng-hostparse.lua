
local function parse_host(host)
    if host == nil or host == '' then
        return {'', 443}
    end

    local port

    host = string.gsub(host, ":([^:%]]*)$", function(p) port = p; return "" end)

    local hostname = string.match(host, "^%[(.+)%]$") or host

    port = tonumber(port)
    if port == nil then
        port = 443
    end

    return {hostname, port}
end


local exports = {
    parse = parse_host
}


return exports