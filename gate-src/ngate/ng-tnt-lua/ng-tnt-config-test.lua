package.path = '/root/devel/ng-tnt-lua/?.lua;' .. package.path


local ng_tnt_config = require('ng-tnt-config')
local log           = require('log')
local table_print   = require('table-print')
local constant      = require('ng-constant')

-- local cnf = ng_tnt_config.new('sample.json')
local cnf = ng_tnt_config.new(constant.TNT_CNF_FNAME, constant.NG_SESSION_KEY_FILE)


if not cnf.valid then
    log.error('Error reading TNT configuration!')
else
    local res_str = table_print.to_string(cnf)

    log.info(res_str)

    local repl_src = cnf:get_replication_source()

    log.info('Replications: ' .. table_print.to_string(repl_src))


    local all_IP_ranges = cnf:get_all_IP_ranges()
    log.info('All IP ranges: ' .. table_print.to_string(all_IP_ranges ))

    local IP_ranges = cnf:get_our_IP_ranges()
    log.info('OUR IP ranges: ' .. table_print.to_string(IP_ranges))

    local our_queue_name = IP_ranges:get_queue_name(2886729730)
    log.info('Our (valid) queue name: ' .. our_queue_name)

    our_queue_name = IP_ranges:get_queue_name(1000000)
    log.info('Our (invalid) queue name: ' .. our_queue_name)
end

