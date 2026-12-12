-- LAB-ONLY SHIM: bypass CSP cookie-HMAC (ngate_nginx.check_cookie) and
-- Tarantool check_access, validate the raw nginxauth cookie against the
-- Python backend instead. NOT for production.
-- Original: gate-src/ngate/ng-lua/res_access.lua
local loginTools = require "login_data_processing"

local auth_cookie_value = ngx.var.cookie_nginxauth
if auth_cookie_value == nil then
    ngx.log(ngx.WARN, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " LAB-SHIM: cookie not provided")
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

local http = require "resty.http"
local httpc = http.new()
local be = ngx.var.ng_backend_addr or "127.0.0.1:8080"
local res, err = httpc:request_uri("http://" .. be .. "/ng_list_cln_tunnels", {
    method = "GET",
    headers = {
        Cookie = {"nginxauth=" .. auth_cookie_value},
        Host = ngx.var.host or "localhost",
        ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
        ["X-Client-Type"] = "Client",
    }
})

if res and res.status == 200 then
    ngx.var.ng_login = "lab-shim"
    ngx.var.ng_username = ""
    ngx.var.ng_password = ""
    ngx.log(ngx.WARN, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " LAB-SHIM access granted cookie_len=" .. tostring(#auth_cookie_value))
    return
end

ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " LAB-SHIM access denied status=" .. tostring(res and res.status) .. " err=" .. tostring(err))
return ngx.redirect("/ng_logout", ngx.HTTP_MOVED_TEMPORARILY)
