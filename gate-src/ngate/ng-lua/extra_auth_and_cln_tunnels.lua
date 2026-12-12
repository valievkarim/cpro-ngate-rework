local loginTools = require "login_data_processing"
local ress = require "ng_res_module"

local auth_cookie_value = ngx.var.cookie_nginxauth
if not auth_cookie_value or auth_cookie_value == nil then
    return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
end


ngx.req.read_body()
local args, err = ngx.req.get_post_args()
if not args then
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to get post args for extra auth: ", err)
    ngx.say("Failed to get post args for extra auth: ", err)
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

local tool = loginTools.new()

if tool.checkCerts("Certificate verification for certificate and LDAP extra auth failed.") then
    local subj_dn
    local cert_text_name = "_client_raw_cert"
    local EKU = ""

    if tool.ssl_do_ssl() == true then
        subj_dn = ngx.var.ssl_client_s_dn
        cert_text_name = "ssl" .. cert_text_name
        EKU = ngx.var.ssl_client_EKU or EKU
    elseif tool.ssl_do_sspi() == true then
        subj_dn = ngx.var.sspi_client_s_dn
        cert_text_name = "sspi" .. cert_text_name
        EKU = ngx.var.sspi_client_EKU or EKU
    end

    if ngx.var[cert_text_name] == nil then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Why would you try to upgrade and not bring a certificate with you?")
        ngx.say("Why would you try to upgrade and not bring a certificate with you?")
        return
    end
    post_req = post_req .. "is_CSP="..tostring(tool.ssl_do_sspi())..
            "&cert_subject_dn="..ngx.escape_uri(subj_dn)..
            "&cert="..ngx.escape_uri(ngx.var[cert_text_name])..
            "&client_EKU="..EKU
end

local http = require "resty.http"
local httpc = http.new()
local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_upgrade_session", {
        method = "POST",
        body = post_req,
        headers = {
            Cookie = {"nginxauth=" .. auth_cookie_value},
            ["Content-Type"] = "application/x-www-form-urlencoded",
            ["Host"] = ress.get_host(),
            ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
            ["X-Client-Type"] = "Client",
            ["X-Client-Algo"] = ress.get_client_algo()
        }
    })

return tool.finalize(res, err, httpc, true)
