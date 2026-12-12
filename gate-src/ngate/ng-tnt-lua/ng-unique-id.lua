---------------------------------------------------------
-- Makes persistent uinue node ID from listen address. --
---------------------------------------------------------

local log           = require('log')

local vars = {}

local function make_queue_ID()
    local s = "ng_" -- Start string
    for _ = 1, 29 do
        -- Generate random number from 65 ('A') to 90 ('Z'), turn it into character and add to string
        s = s .. string.char(math.random(65, 90))
    end
    return s
end


local function create_uniqueID_space()
    local sp = box.schema.create_space('ng_unique_ID', {field_count = 2})
    log.info('Space ng_unique_ID created. ID=' .. sp.id)
    sp:create_index('primary', {type = 'HASH', unique = true, parts = {1, 'string'} })
end


local function create(listen_addr)
    box.once('Space ng_unique_ID', create_uniqueID_space)
    local tuple = box.space['ng_unique_ID'].index[0]:get({listen_addr})
    local uID
    if not tuple then
        uID = make_queue_ID()
        box.space['ng_unique_ID']:insert({listen_addr, uID})
    else
        uID = tuple[2]
    end

    return uID
end

local exports = {
    create = create,
}

return exports