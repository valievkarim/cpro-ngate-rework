local ress = require "ng_res_module"

local auth_cookie_value = ngx.var.cookie_nginxauth
if not auth_cookie_value or auth_cookie_value == nil then
    return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
end

local http = require "resty.http"
local httpc = http.new()

local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_list_web_resources", {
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
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request portal (1): ", err)
    ngx.header['Set-Cookie'] = 'nginxauth=' .. auth_cookie_value .. '; httponly; secure; expires='.. ngx.cookie_time(ngx.now() - 1000)
    return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
end

if res.status ~= ngx.HTTP_OK then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request portal (2): ", res.body)
    ngx.header['Set-Cookie'] = 'nginxauth=' .. auth_cookie_value .. '; httponly; secure; expires='.. ngx.cookie_time(ngx.now() - 1000)
    return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
end

ngx.status = res.status
-- ngx.log(ngx.DEBUG, "portal body: ", res.body)
local resource_list = ress.parse_json_resource(res.body)
local rl = ress.get_resource_list(resource_list)

local template = require "resty.template"
template.render("portal_main.lhtml", {
        res_list = rl
    })
