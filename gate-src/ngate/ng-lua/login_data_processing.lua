local ress = require "ng_res_module"

local _M = {}

 _M.AuthType = {
    NONE_TLS_OFFLOAD = '0',
    CERT_TLS_OFFLOAD = '1',
    USER_LDAP = '2',
    CERT_OOU = '3',
    CERT_IN_LDAP = '4',
    CERT_UPN = '5',
    CERT_AND_LDAP = '6',
}

_M.CertAuthType = {
    [_M.AuthType.NONE_TLS_OFFLOAD] = false,
    [_M.AuthType.CERT_TLS_OFFLOAD] = false,
    [_M.AuthType.USER_LDAP] = false,
    [_M.AuthType.CERT_OOU] = true,
    [_M.AuthType.CERT_IN_LDAP] = true,
    [_M.AuthType.CERT_UPN] = true,
    [_M.AuthType.CERT_AND_LDAP] = true,
}

local function get_auth_error(res)
    if not res or not res.headers then
        return -1, ''
    end

    local error_code = res.headers['X-NG-Auth-Error-Code'] or -3
    local error_msg  = res.headers['X-NG-Auth-Error-Msg']  or 'No error reason'

    return error_code, error_msg
end


local function _finalize(res, err, httpc, delete_message)
    if not res then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request login: ", err)
        ngx.status = ngx.HTTP_BAD_GATEWAY
        ngx.say("Failed to request login: ", err)
        return
    end

    -- In this simple form, there is no manual connection step, so the body is read
    -- all in one go, including any trailers, and the connection closed or keptalive
    -- for you.

    ngx.status = res.status

    -- Forward any password change header
    ngx.header["X-NG-Password-Change"] = res.headers["X-NG-Password-Change"]

    if res.status == ngx.HTTP_MOVED_TEMPORARILY then
        local msg = res.headers['X-NG-Extra-Auth-Message']
        ngx.header['Set-Cookie'] = { 'nginxauth=' .. res.body .. '; httponly; secure', 'ngExtraAuthMessage=' .. msg .. '; httponly; secure' }
        if not httpc then
            return ngx.redirect('/ng_extra_auth_form', ngx.HTTP_MOVED_TEMPORARILY)
        else
            ngx.header['X-NG-Extra-Auth-Type'] = res.headers['X-NG-Extra-Auth-Type']
            ngx.header['X-NG-Extra-Auth-Message'] = msg
            return ngx.redirect('/ng_extra_auth_and_cln_tunnels', ngx.HTTP_MOVED_TEMPORARILY)
        end
    end

    -- If password change is required client should do it
    if (res.status == ngx.HTTP_OK and res.headers["X-NG-Password-Change"] == "required") then
        ngx.status = ngx.HTTP_MOVED_TEMPORARILY
        return
    end

    if (res.status == ngx.HTTP_OK and string.len(res.body) > 0) then
        ngx.header['Set-Cookie'] = 'nginxauth=' .. res.body .. '; httponly; secure'
        if delete_message then
            ngx.header['Set-Cookie'] = {ngx.header['Set-Cookie'], 'ngExtraAuthMessage=deleteThisMessage; httponly; secure; expires='.. ngx.cookie_time(ngx.now() - 1000)}
        end
    else
        local auth_err_code, auth_err_msg = get_auth_error(res)
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed login: ",
                '(' .. tostring(auth_err_code).. ', ' .. tostring(auth_err_msg) .. ') ', res.body)
        if not httpc then
            local template = require "resty.template"
            template.render("login_failed.lhtml",
                            {
                                ng_error_code = auth_err_code,
                                ng_error_msg  = auth_err_msg
                            }
                           )
            return
        else
            ngx.header['X-NG-Request-Password'] = ngx.var.ng_request_password
            ngx.header['X-NG-Request-OTP'] = ngx.var.ng_request_otp
            ngx.header['X-NG-Request-OTP-PIN'] = ngx.var.ng_request_otp_pin
            ngx.status = ngx.HTTP_UNAUTHORIZED
            ngx.say("Failed to request login and tunnels (login): ", tostring(res.body))
            return
        end
    end

    if not httpc then
        if ngx.var.ng_single_web == '1' then
            return ngx.redirect("/", ngx.HTTP_MOVED_TEMPORARILY)
        else
            return ngx.redirect("/ng_portal", ngx.HTTP_MOVED_TEMPORARILY)
        end
    end

    local auth_cookie_value = res.body

    local res2, err2 = httpc:request_uri("http://" .. ngx.var.ng_backend_addr .. "/ng_list_cln_tunnels_external", {
        method = "GET",
        headers = {
            Cookie = {"nginxauth=" .. auth_cookie_value},
            ["Host"] = ress.get_host(),
            ["X-Real-IP"] = ngx.var.proxy_protocol_addr or ngx.var.remote_addr,
            ["X-Client-Type"] = "Client",
            ["X-Client-Algo"] = ress.get_client_algo()
        }
    })

    if not res2 then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request login and tunnels (tunnels): ", err2)
        ngx.status = ngx.HTTP_BAD_GATEWAY
        ngx.say("Failed to request login and tunnels (tunnels): ", err2)
        return
    end

    if res2.status ~= ngx.HTTP_OK then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Failed to request login and tunnels (tunnels): ", res2.body)
        ngx.status = ngx.HTTP_UNAUTHORIZED
        ngx.say("Failed to request login and tunnels (tunnels): ", res2.body)
        return
    end

    ngx.status = res2.status
    ngx.say(res2.body)
end

function _M.new()
    local obj = {
        ssl_do_ssl = false,
        ssl_do_sspi = false,
    }

    local function _checkCerts(err_msg)
        local permitted = false
        obj.ssl_do_ssl = ngx.var.ssl_client_verify ~= nil and ngx.var.ssl_client_verify == "SUCCESS"
        permitted = obj.ssl_do_ssl
        obj.ssl_do_sspi = ngx.var.sspi_client_verify ~= nil and ngx.var.sspi_client_verify == "SUCCESS"
        permitted = obj.ssl_do_sspi or permitted

        if not permitted then
            ngx.log(ngx.ERR, err_msg)
        end

        return permitted
    end

    local function _do_ssl()
        return obj.ssl_do_ssl
    end

    local function _do_sspi()
        return obj.ssl_do_sspi
    end

    return {
        finalize = _finalize,
        checkCerts = _checkCerts,
        ssl_do_sspi = _do_sspi,
        ssl_do_ssl = _do_ssl,
    }
end

return _M
