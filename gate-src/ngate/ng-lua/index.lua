local loginTools = require "login_data_processing"

if ngx.var.sspi_client_cert == nil and ngx.var.ssl_client_cert == nil or ngx.var.ng_auth_type == loginTools.AuthType.CERT_AND_LDAP then
    return ngx.redirect("/ng_login_form", ngx.HTTP_MOVED_TEMPORARILY)
else -- ngx.var.ssl_client_cert != nil
    local auth_cookie_value = ngx.var.cookie_nginxauth
    if not auth_cookie_value or auth_cookie_value == nil then
        return ngx.redirect("/ng_login", ngx.HTTP_MOVED_TEMPORARILY)
    else
        return ngx.redirect("/ng_portal", ngx.HTTP_MOVED_TEMPORARILY)
    end
end
