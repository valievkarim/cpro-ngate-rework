
local http = require "resty.http"
local httpc = http.new()

local ress = require "ng_res_module"

local ngate = require "ngate"


local auth_cookie_value = ngx.var.cookie_nginxauth

if not auth_cookie_value or auth_cookie_value == nil then
    if ngx.var.sspi_client_cert == nil and ngx.var.ssl_client_cert == nil then
        return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
    else
        return template.render("cert_logout.lhtml")
    end
end

ngx.header['Set-Cookie'] = 'nginxauth=' .. auth_cookie_value .. '; httponly; secure; expires='.. ngx.cookie_time(ngx.now() - 1000)

local is_valid, err = ngate.check_cookie(auth_cookie_value)

if not is_valid then
    ngx.status = ngx.HTTP_OK
    if ngx.var.sspi_client_cert == nil and ngx.var.ssl_client_cert == nil then
        return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
    else
        return template.render("cert_logout.lhtml")
    end
end

local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_abort_session", {
    method = "GET",
    headers = {
        Cookie = {"nginxauth=" .. auth_cookie_value},
        ["Host"] = ress.get_host(),
        ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
        ["X-Client-Type"] = "Browser",
        ["X-Client-Algo"] = ress.get_client_algo()
    }
})

if not res then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request logout (1): ", err)
    ngx.status = ngx.HTTP_BAD_REQUEST
    ngx.say("Failed to request logout (1): ", err)
    return
end

if res.status ~= ngx.HTTP_OK  then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request logout (2): ", res.body)
    ngx.status = ngx.HTTP_UNAUTHORIZED
    ngx.say("Failed to request logout (2): ", res.body)
    return
end

ngx.status = res.status

ngx.log(ngx.INFO, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Logging out client with IP", "Success")
if ngx.var.sspi_client_cert == nil and ngx.var.ssl_client_cert == nil then
    return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
else
    return template.render("cert_logout.lhtml")
end
