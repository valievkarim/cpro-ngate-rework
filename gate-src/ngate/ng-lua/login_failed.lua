local template = require "resty.template"
template.render("login_failed.lhtml",
                    {
                                error_code = -1,
                                error_msg  = ''
                              }
               )
