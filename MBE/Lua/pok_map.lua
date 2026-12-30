

-- Filename: pok_map.lu
-- Usage: lua pok_map.lua
-- Description: Displays a map of the plane of knowledge in game, with the major locations on it.

-- -----------------------
-- Functions
-- -----------------------
local function validateParams(args)
    local args = {...}
    local logPath = args[1]
    local logMessage = args[2]

    if not logPath or not logMessage then
        print("Usage: lua log.lua <logPath> <logMessage>")
        os.exit(1)
end

location function showMap()

end

-- -----------------------
-- Core Thread
-- -----------------------

-- validateParams(args)
showMap()



