local template = require "resty.template"

local auth_message = ngx.unescape_uri(ngx.var.cookie_ngExtraAuthMessage)

template.render("extra_auth_form.lhtml", {message = auth_message})
