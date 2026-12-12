local ress = require "ng_res_module"
local loginTools = require "login_data_processing"

local http = require "resty.http"


local httpc = http.new()


if ngx.var.ng_auth_type == loginTools.AuthType.USER_LDAP then

    local tool = loginTools.new()

    ngx.req.read_body()
    local args, err = ngx.req.get_post_args()
    if not args then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to get post args for login and cln tunnels: ", err)
        ngx.status = ngx.HTTP_UNAUTHORIZED
        ngx.say("Failed to get post args for login and cln tunnels: ", err)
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

    local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_create_session", {
            method = "POST",
            body = post_req,
            headers = {
                ["Content-Type"] = "application/x-www-form-urlencoded",
                ["Host"] = ress.get_host(),
                ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
                ["X-Client-Type"] = "Client",
                ["X-Client-Algo"] = ress.get_client_algo(),
                ["User-Agent"] = ngx.req.get_headers()["User-Agent"] or "unknown"
            }
        })

    return tool.finalize(res, err, httpc, false)

elseif ngx.var.ng_auth_type == loginTools.AuthType.CERT_OOU then

    local tool = loginTools.new()

    if not tool.checkCerts("Certificate verification for certificate auth failed.") then
        return ngx.redirect("/ng_login_failed", ngx.HTTP_MOVED_TEMPORARILY)
	end
    local cert_text_name = "_client_raw_cert"
    local EKU = ""
	if tool.ssl_do_ssl() == false and tool.ssl_do_sspi() == false then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Nothing to show... Who are you, boy?")
	    ngx.say("Nothing to show... Who are you, boy?");
        return
	else
        local subj_dn

        if tool.ssl_do_ssl() == true then
            subj_dn = ngx.var.ssl_client_s_dn
            cert_text_name = "ssl" .. cert_text_name
            EKU = ngx.var.ssl_client_EKU or EKU
        elseif tool.ssl_do_sspi() == true then
            subj_dn = ngx.var.sspi_client_s_dn
            cert_text_name = "sspi" .. cert_text_name
            EKU = ngx.var.sspi_client_EKU or EKU
        end

        local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_create_cert_session", {
                method = "POST",
                body = "is_CSP="..tostring(tool.ssl_do_sspi())..
                        "&cert_subject_dn="..ngx.escape_uri(subj_dn)..
                        "&cert="..ngx.escape_uri(ngx.var[cert_text_name])..
                        "&client_EKU="..EKU,
                headers = {
                    ["Content-Type"] = "application/x-www-form-urlencoded",
                    ["Host"] = ress.get_host(),
                    ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
                    ["X-Client-Type"] = "Client",
                    ["X-Client-Algo"] = ress.get_client_algo(),
                    ["User-Agent"] = ngx.req.get_headers()["User-Agent"] or "unknown"
                }
            })

        return tool.finalize(res, err, httpc, false)
	end

elseif ngx.var.ng_auth_type == loginTools.AuthType.CERT_IN_LDAP then

    local tool = loginTools.new()

	if not tool.checkCerts("Certificate verification for certificate-in-LDAP auth failed.") then
        return ngx.redirect("/ng_login_failed", ngx.HTTP_MOVED_TEMPORARILY)
    end

    local cert_text_name = "_client_raw_cert"

    if tool.ssl_do_sspi() then
        cert_text_name = "sspi" .. cert_text_name
    else
        cert_text_name = "ssl" .. cert_text_name
    end

    if ngx.var[cert_text_name] == nil then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Why would you try to authenticate via cert-in-LDAP and not bring a certificate with you?")
        ngx.say("Why would you try to authenticate via cert-in-LDAP and not bring a certificate with you?")
        return
    end

    local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_create_cert_in_ldap_session", {
        method = "POST",
        body = "cert=" .. ngx.escape_uri(ngx.var[cert_text_name]),
        headers = {
            ["Content-Type"] = "application/x-www-form-urlencoded",
            ["Host"] = ress.get_host(),
            ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
            ["X-Client-Type"] = "Client",
            ["X-Client-Algo"] = ress.get_client_algo(),
            ["user-Agent"] = ngx.req.get_headers()["User-Agent"] or "unknown"
        }
    })

    return tool.finalize(res, err, httpc, false)

elseif ngx.var.ng_auth_type == loginTools.AuthType.CERT_UPN then

    local tool = loginTools.new()

    if not tool.checkCerts(tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Certificate verification for UPN-in-LDAP auth failed.") then
        return ngx.redirect("ng_login_failed", ngx.HTTP_MOVED_TEMPORARILY)
    end

    local upn_field_name = "_client_ms_upn"
    local cert_text_name = "_client_raw_cert"

    if tool.ssl_do_ssl() == true then
        cert_text_name = "ssl" .. cert_text_name
        upn_field_name = "ssl" .. upn_field_name
    elseif tool.ssl_do_sspi() == true then
        cert_text_name = "sspi" .. cert_text_name
        upn_field_name = "sspi" .. upn_field_name
    end

    if ngx.var[upn_field_name] == nil or ngx.var[upn_field_name] == "" then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Client's certificate does not have a UPN")
        ngx.say("Client's certificate does not have a UPN")
        return
    end


    local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_create_upn_in_ldap_session", {
        method = "POST",
        body = "UPN=" .. ngx.escape_uri(ngx.var[upn_field_name])..
               "&cert=" .. ngx.escape_uri(ngx.var[cert_text_name]),
        headers = {
            ["Content-Type"] = "application/x-www-form-urlencoded",
            ["Host"] = ress.get_host(),
            ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
            ["X-Client-Type"] = "Client",
            ["X-Client-Algo"] = ress.get_client_algo(),
            ["User-Agent"] = ngx.req.get_headers()["User-Agent"]  or "unknown"
        }
    })

    return tool.finalize(res, err, httpc, false)

elseif ngx.var.ng_auth_type == loginTools.AuthType.CERT_AND_LDAP then

    local tool = loginTools.new()

    if not tool.checkCerts("Certificate verification for certificate auth failed.") then
        return ngx.redirect("/ng_login_failed", ngx.HTTP_MOVED_TEMPORARILY)
    end

	if tool.ssl_do_ssl() == false and tool.ssl_do_sspi() == false then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Nothing to show... Who are you, boy?")
        ngx.status = ngx.HTTP_UNAUTHORIZED
        ngx.say("Nothing to show... Who are you, boy?");
        return
    end

    local cert_text_name = "_client_raw_cert"
    local subj_dn
    local EKU = ""
    if tool.ssl_do_ssl() == true then
        cert_text_name = "ssl" .. cert_text_name
        subj_dn = ngx.var.ssl_client_s_dn
        EKU = ngx.var.ssl_client_EKU or EKU
    elseif tool.ssl_do_sspi() == true then
        subj_dn = ngx.var.sspi_client_s_dn
        cert_text_name = "sspi" .. cert_text_name
        EKU = ngx.var.sspi_client_EKU or EKU
    end

    ngx.req.read_body()
    local args, err = ngx.req.get_post_args()
    if not args then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to get post args for login and cln tunnels: ", err)
        ngx.status = ngx.HTTP_UNAUTHORIZED
        ngx.say("Failed to get post args for login and cln tunnels: ", err)
        return
    end

    for k, v in pairs(args) do
        if k == "cert" or k == "is_CSP" or k == "cert_subject_dn" or k == "client_EKU" then
            ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Received extra post args.")
            ngx.status = ngx.HTTP_UNAUTHORIZED
            ngx.say("Received incorrect post request for login. If you are, by any chance, a hacker, please report yourself to the nearest policeman. Thank you for your cooperation!")
            return
        end
    end
    local post_req = ""
    for key, val in pairs(args) do
        if type(val) == "table" then
            post_req = post_req .. key .. "=" .. table.concat(val, ", ") .. "&"
        else
            post_req = post_req .. key .. "=" .. ngx.escape_uri(val) .. "&"
        end
    end

    post_req = post_req .. "is_CSP=" .. tostring(tool.ssl_do_sspi())..
               "&cert_subject_dn=" .. ngx.escape_uri(subj_dn)..
               "&cert=" .. ngx.escape_uri(ngx.var[cert_text_name])..
               "&client_EKU=" .. EKU

    local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_create_cert_and_ldap_session", {
            method = "POST",
            body = post_req,
            headers = {
                ["Content-Type"] = "application/x-www-form-urlencoded",
                ["Host"] = ress.get_host(),
                ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
                ["X-Client-Type"] = "Client",
                ["X-Client-Algo"] = ress.get_client_algo(),
                ["User-Agent"] = ngx.req.get_headers()["User-Agent"] or "unknown"
            }
        })

    return tool.finalize(res, err, httpc, false)

elseif (ngx.var.ng_auth_type == loginTools.AuthType.NONE_TLS_OFFLOAD or
        ngx.var.ng_auth_type == loginTools.AuthType.CERT_TLS_OFFLOAD) and
        ngx.var.ng_allow_anon_vpn == '1' then

    local tool = loginTools.new()

    if (ngx.var.ng_auth_type == loginTools.AuthType.CERT_TLS_OFFLOAD) then
        if not tool.checkCerts("Certificate verification for certificate TLS offload auth failed.") then
            return ngx.redirect("/ng_login_failed", ngx.HTTP_MOVED_TEMPORARILY)
        end
    end

    local cert_text_name = "_client_raw_cert"
    if tool.ssl_do_ssl() == true then
        cert_text_name = "ssl" .. cert_text_name
    elseif tool.ssl_do_sspi() == true then
        cert_text_name = "sspi" .. cert_text_name
    end

    local res, err = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_create_anonymous_session", {
            method = "POST",
            body = "cert=" .. ngx.escape_uri(ngx.var[cert_text_name]),
            headers = {
                ["Content-Type"] = "application/x-www-form-urlencoded",
                ["Host"] = ress.get_host(),
                ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
                ["X-Client-Type"] = "Client",
                ["X-Client-Algo"] = ress.get_client_algo(),
                ["User-Agent"] = ngx.req.get_headers()["User-Agent"] or "unknown"
            }
        })

    return tool.finalize(res, err, httpc, false)

else
    ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Auth type " .. tostring(ngx.var.ng_auth_type) .. " unknown.")
    ngx.say("Auth type unknown (yet)")
end



