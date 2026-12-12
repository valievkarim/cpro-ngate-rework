local ress = require "ng_res_module"

ngx.req.read_body()
local args, err = ngx.req.get_post_args()
if not args then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to get post args for password change: ", err)
    ngx.say("Failed to get post args for password change: ", err)
    return
end
local post_req = ""
for key, val in pairs(args) do
    if type(val) == "table" then
        post_req = post_req .. key .. "=" .. table.concat(val, ", ") .. "&"
    else
        post_req = post_req .. key .. "=" .. ngx.escape_uri(val) .. "&"
    end
end

local http = require "resty.http"
local httpc = http.new()
local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_change_password", {
        method = "POST",
        body = post_req,
        headers = {
            ["Content-Type"] = "application/x-www-form-urlencoded",
            ["Host"] = ress.get_host(),
            ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
            ["X-Client-Algo"] = ress.get_client_algo()
        }
    })

if not res then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request refresh tunnel session: ", err)
    ngx.status = ngx.HTTP_BAD_GATEWAY
    ngx.say("Failed to request refresh tunnel session: ", err)
    return
end

if res.status ~= ngx.HTTP_OK then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Error refresh session: ", res.body)
    ngx.status = 401
    ngx.header['X-NG-Auth-Error-Msg'] = res.headers['X-NG-Auth-Error-Msg']
    ngx.header['X-NG-Auth-Error-Code'] = res.headers['X-NG-Auth-Error-Code']
    ngx.say("Error refresh session: ", res.body)
    return
end

ngx.status = res.status
ngx.say(res.body)
