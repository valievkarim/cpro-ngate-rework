
local ress = require "ng_res_module"

local auth_cookie_value = ngx.var.cookie_nginxauth
if not auth_cookie_value or auth_cookie_value == nil then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " No authentication cookie provided")
    ngx.status = 401
    ngx.say("No authentication cookie provided");
    return
end

local http = require "resty.http"
local httpc = http.new()
local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_refresh_tunnel_session", {
        method = "GET",
        headers = {
            ["Content-Type"] = "application/x-www-form-urlencoded",
            ["Host"] = ress.get_host(),
            Cookie = {"nginxauth=" .. auth_cookie_value},
            ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
            ["X-Client-Type"] = "Client",
            ["X-Client-Algo"] = ress.get_client_algo()
        }
    })

if not res then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request refresh tunnel session: ", err)
    ngx.status = 502
    ngx.say("Failed to request refresh tunnel session: ", err)
    return
end

if res.status ~= ngx.HTTP_OK then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Error refresh session: ", res.body)
    ngx.status = 401
    ngx.say("Error refresh session: ", res.body)
    return
end

ngx.status = res.status
local new_auth_cookie_value = res.body
ngx.header['Set-Cookie'] = 'nginxauth=' .. new_auth_cookie_value .. '; httponly; secure'




