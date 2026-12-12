local loginTools = require "login_data_processing"
local ress = require "ng_res_module"

local auth_cookie_value = ngx.var.cookie_nginxauth
if auth_cookie_value == nil then
    ngx.log(ngx.WARN, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Authentication cookie not provided")

    if ngx.var.ng_single_web == '1' then
        if ngx.var.ng_auth_type == loginTools.AuthType.CERT_AND_LDAP or ngx.var.ng_auth_type == loginTools.AuthType.USER_LDAP then
            return ngx.redirect("/ng_login_form", ngx.HTTP_MOVED_TEMPORARILY)
        else
            return ngx.redirect("/ng_login", ngx.HTTP_MOVED_TEMPORARILY)
        end
    else
        ngx.exit(ngx.HTTP_NOT_FOUND)
    end
end

local ngate = require "ngate"

local m, err, is_valid, hashed_auth_coookie

is_valid, err = ngate.check_cookie(auth_cookie_value)
if not is_valid then
    ngx.log(ngx.ERR, err)
    return ngx.redirect("/ng_logout", ngx.HTTP_MOVED_TEMPORARILY)
end

hashed_auth_coookie, err = ngate.hash_cookie(auth_cookie_value)
if err then
    ngx.log(ngx.ERR, err)
    ngx.exit(ngx.HTTP_NOT_FOUND)
end

if ngx.var.ng_single_web == '1' then
	m = {[0] = '/'}
else
	local uri_root_regex = "(\\/[a-zA-Z0-9\\-\\._]+\\/)"
	m, err = ngx.re.match(ngx.var.uri, uri_root_regex, "ai")
	if err then
	    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Error in regexp: ", err)
	    ngx.exit(ngx.HTTP_NOT_FOUND)
	end
end

if m == nil then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Regexp returned nil value.")
    ngx.exit(ngx.HTTP_NOT_FOUND)
end

local uri_root = m[0]

-- ngx.log(ngx.ERR, "uri_root: ", uri_root)

if uri_root == nil then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " error in regexp")
    ngx.exit(ngx.HTTP_NOT_FOUND)
end

local tnt = require 'resty.tarantool'

local tar, err = tnt:new({
    host = ngx.var.ng_local_tnt_addr,
    port = ngx.var.ng_local_tnt_port,
    --Default value 2000
    socket_timeout = 500,
    call_semantics = 'new'
})

tar:hide_version_header()

if not tar:connect() then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " TNT connection failed.")
    ngx.exit(ngx.HTTP_NOT_FOUND)
end

--Tarantool stored procedure from ng-tnt-lua/ng_tnt.lua
local res, err = tar:call('check_access', {ress.get_host(), hashed_auth_coookie, uri_root, ngx.var.proxy_protocol_addr or ngx.var.remote_addr, ress.get_client_algo()})

if not tar:set_keepalive() then
    ngx.log(ngx.WARN, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " TNT connection not set as keep-alive.")
end


if not res then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " TNT call check_access failed: " .. err)
    ngx.exit(ngx.HTTP_NOT_FOUND)
end

if res[1] == nil or res[1][1] == nil then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Resource access denied: " .. uri_root .. " unknown error, check TNT logs")
    ngx.exit(ngx.HTTP_NOT_FOUND)
end

local access_flag = res[1][1]
local login       = res[1][2]

if access_flag == true then
    -- Access granted
    ngx.var.ng_login = login
    ngx.var.ng_username = res[1][3]
    ngx.var.ng_password = res[1][4]

    if loginTools.CertAuthType[ngx.var.ng_auth_type] then
        local tool = loginTools.new()
        if not tool.checkCerts(tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Resource access denied: Client did not provide a valid certificate") then
            return ngx.redirect("/ng_logout", ngx.HTTP_MOVED_TEMPORARILY)
        end
    end

    ngx.log(ngx.INFO, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Access granted. User: " .. login .. ", resource: " .. uri_root)
    return
else
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Access denied. User: " .. login .. ", resource: " .. uri_root)
    if ngx.var.ng_single_web == '1' then
        if ngx.var.ng_auth_type == loginTools.AuthType.CERT_AND_LDAP or ngx.var.ng_auth_type == loginTools.AuthType.USER_LDAP then
            return ngx.redirect("/ng_login_form", ngx.HTTP_MOVED_TEMPORARILY)
        else
            return ngx.redirect("/ng_login", ngx.HTTP_MOVED_TEMPORARILY)
        end
    else
        ngx.exit(ngx.HTTP_NOT_FOUND)
    end
end

ngx.exit(ngx.HTTP_NOT_FOUND)
