-- LAB-ONLY SHIM: stock ng_tunnel_logout.lua validates the cookie with
-- ngate_nginx.check_cookie (CSP HMAC, broken in this lab). This shim
-- validates the raw nginxauth cookie against the Python backend instead,
-- then aborts the session there. NOT for production.
-- Original: gate-src/ngate/ng-lua/ng_tunnel_logout.lua
local ress = require "ng_res_module"
local http = require "resty.http"

local auth_cookie_value = ngx.var.cookie_nginxauth

if not auth_cookie_value or auth_cookie_value == nil then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " No authentication cookie provided")
    ngx.status = ngx.HTTP_UNAUTHORIZED
    ngx.say("No authentication cookie provided");
    return
end

ngx.header['Set-Cookie'] = 'nginxauth=' .. auth_cookie_value .. '; httponly; secure; expires='.. ngx.cookie_time(ngx.now() - 1000)

local httpc = http.new()
local be = ngx.var.ng_backend_addr or "127.0.0.1:8080"
local hdrs = {
    Cookie = {"nginxauth=" .. auth_cookie_value},
    ["Host"] = ress.get_host(),
    ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
    ["X-Client-Type"] = "Client",
    ["X-Client-Algo"] = ress.get_client_algo()
}

local chk, chkerr = httpc:request_uri("http://" .. be .. "/ng_list_cln_tunnels", {
        method = "GET", headers = hdrs })

if not chk or chk.status ~= 200 then
    ngx.log(ngx.WARN, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " LAB-SHIM logout denied")
    ngx.status = ngx.HTTP_FORBIDDEN
    return
end

local res, err = httpc:request_uri("http://" .. be .. "/ng_abort_session", {
        method = "GET", headers = hdrs })

if not res then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request logout (1): ", err)
    ngx.status = ngx.HTTP_BAD_REQUEST
    ngx.say("Failed to request logout (1): ", err)
    return
end

if res.status ~= ngx.HTTP_OK then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request logout (2): ", res.body)
    ngx.status = ngx.HTTP_UNAUTHORIZED
    ngx.say("Failed to request logout (2): ", res.body)
    return
end

ngx.status = res.status
return
