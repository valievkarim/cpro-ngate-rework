local ngate_nginx = require "ngate_nginx"

local ngate_module = {}


function ngate_module.check_cookie(cookie)
    ngx.log(ngx.ERR, "DBG check_cookie in len=" .. tostring(cookie and #cookie or 0))
    local is_valid, err = ngate_nginx.check_cookie(cookie)
    ngx.log(ngx.ERR, "DBG check_cookie out valid=" .. tostring(is_valid) .. " err=" .. tostring(err))
    if err then
        return false, err
    end
    return is_valid, nil
end

function ngate_module.hash_cookie(cookie)
    return ngate_nginx.hash_G_256_bits(cookie)
end

function ngate_module.create_header(header)
    return ngate_nginx.create_header(header)
end

local function load_cnf_file(fname)
    local fh = io.open(fname, "r")
    if fh == nil then
        ngx.log(ngx.ERR, "Key file " .. fname .. " does not exists")
        return nil
    end

    -- local fsize = fh:stat().size
    local res = fh:read "*a"
    if res == nil then
        ngx.log(ngx.ERR, "Empty key file " .. fname)
    end

    fh:close()

    return res
end

local function parse_cnf_string(cnf_string)
    if cnf_string == nil then
        return nil
    end

    local ljson_decoder = require "json_decoder"
    local instance, erri = ljson_decoder.new()
    if instance == nil then
        ngx.log(ngx.ERR, "Can not create json parser: ", erri)
        return nil
    end

    local res, err = instance:decode(cnf_string)

    if err then
        ngx.log(ngx.ERR, "Bad file context: ", err)
        return nil
    end

    return res
end

local function load_config(fname)
    local file_content = load_cnf_file(fname)
    if file_content == nil then
        ngx.log(ngx.ERR, "Error loading key file " .. fname)
        return nil
    end

    local config = parse_cnf_string(file_content)
    return config
end

function ngate_module.init()
    local cookie_key_fname = '/etc/opt/ngate/ng-config-data/cookie.json'

    local cookie_key = load_config(cookie_key_fname)
    if cookie_key == nil then
        ngx.log(ngx.ERR, "Sessions keys was not loaded")
    else
        ngx.log(ngx.ERR, "DBG init_cookie_key Key_len=" .. tostring(cookie_key['Key'] and #cookie_key['Key'] or 0) .. " ExpKey_len=" .. tostring(cookie_key['ExpKey'] and #cookie_key['ExpKey'] or 0))
        local ok, rerr = pcall(ngate_nginx.init_cookie_key, cookie_key['Key'], cookie_key['ExpKey'])
        ngx.log(ngx.ERR, "DBG init_cookie_key ok=" .. tostring(ok) .. " err=" .. tostring(rerr))
    end

    local header_key_fname = '/etc/opt/ngate/ng-config-data/header.json'
    local header_key = load_config(header_key_fname)
    if header_key ~= nil then
        ngate_nginx.init_header_key(header_key['Key'], header_key['ExpKey'])
    end
end

return ngate_module
