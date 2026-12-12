local template = require "resty.template"
template.render("login_form.lhtml",
                {
                    request_password = ngx.var.ng_request_password,
                    request_otp      = ngx.var.ng_request_otp,
                    request_otp_pin  = ngx.var.ng_request_otp_pin
                }
               )
