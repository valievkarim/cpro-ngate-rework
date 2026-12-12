local ng_res_module = {}


function ng_res_module.get_host()
    local full_host = ngx.var.host
    if ngx.var.server_port ~= '443' then
        full_host = full_host .. ':' .. ngx.var.server_port
    end
    return full_host
end


function ng_res_module.get_client_algo()
    local gost_ciphers = {"TLS_GOSTR341001_WITH_28147_CNT_IMIT", "TLS_GOSTR341112_256_WITH_28147_CNT_IMIT",
                          "TLS_GOSTR341112_256_WITH_KUZNYECHIK_CTR_OMAC", "TLS_GOSTR341112_256_WITH_MAGMA_CTR_OMAC",
                          "TLS_GOSTR341112_256_WITH_28147_CNT_IMIT_IANA" }
    local cipher = ngx.var.sspi_cipher
    if not cipher then
        return "Other"
    end
    for _, gost_cipher in ipairs(gost_ciphers) do
        if cipher == gost_cipher then
            return "GOST"
        end
    end
    return "Other"
end


function ng_res_module.get_resource_list(res_list)

    local resource_list = {};
    for _, res in ipairs(res_list.Resources) do
        --	   ngx.say (res.Name)
        local r = {name=res.UserVisibleName, desc=res.UserVisibleDescription, icon=res.Icon}
        if res.PortalLink and res.PortalLink ~= '' then
            r['base_url'] = res.PortalLink
        else
            r['base_url'] = res.Name .. '/'
        end
        table.insert(resource_list, r);
    end

    return resource_list;
end



function ng_res_module.parse_json_resource(json_str)
    local json = require ("dkjson")
    local obj, pos, err = json.decode(json_str, 1, nil)

    if err then
        ngx.log(ngx.ERR, tostring(ngx.var.proxy_protocol_addr or ngx.var.remote_addr) .. " Error parsing resources list:", err)
        ngx.exit(ngx.HTTP_NOT_FOUND)
    else
        --[[
        ngx.log(ngx.DEBUG, "Version: ", obj.Version)
        ngx.log(ngx.DEBUG, "Res amount: ", #obj.Resources)

        for _, res in ipairs(obj.Resources) do
            ngx.log(ngx.DEBUG, "Res name: ", res.Name)
        end
--]]
    end
    return obj
end

return ng_res_module