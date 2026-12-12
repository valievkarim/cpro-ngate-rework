local ngate = require "ngate"
local loginTools = require "login_data_processing"

local prefix
local ip_header

if ngx.var.proxy_protocol_addr then
    ip_header = 'proxy_protocol_addr'
else
    ip_header = 'remote_addr'
end

if loginTools.CertAuthType[ngx.var.ng_auth_type] then
    if ngx.var.ssl_client_verify ~= nil and ngx.var.ssl_client_verify == "SUCCESS" then
        prefix = 'ssl_'
    elseif ngx.var.sspi_client_verify ~= nil and ngx.var.sspi_client_verify == "SUCCESS" then
        prefix = 'sspi_'
    else
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Could not set secure headers: Client did not provide a valid certificate")
        return
    end
else
    prefix = (ngx.var.sspi_ssl == "on") and 'sspi_' or 'ssl_'
end

local headers = {
                 ip_header,
                 -- 'proxy_add_x_forwarded_for', -- Hash header Disabled
                 'host',
                 'server_port',
                 'scheme',
                 prefix .. 'protocol',
                 prefix .. 'alpn_protocol',
                 prefix .. 'cipher',
                 ip_header,
                 'ng_login',
                 'ng_username',
                 prefix .. 'client_s_dn',
                 prefix .. 'client_s_dn_base64',
                 prefix .. 'client_i_dn',
                 prefix .. 'client_i_dn_base64',
                 prefix .. 'client_v_start',
                 prefix .. 'client_v_end',
                 prefix .. 'client_EKU',
                 prefix .. 'client_serial',
                 prefix .. 'client_escaped_cert',
                 prefix .. 'client_fingerprint',
                 prefix .. 'client_ms_upn',
                 'ng_password'}

for _, header in ipairs(headers) do
    if ngx.var[header .. '_hash_enabled'] == "1" then
        if ngx.var[header] ~= nil and ngx.var[header] ~= '' then
            ngx.var[header .. '_hash'] = ngate.create_header(ngx.var[header])
        end
    end
end

return
