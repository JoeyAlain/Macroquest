-- write_file.lua
-- Usage:
-- /lua run write_file.lua "<filePath>" "<fileAction>" "<fileContent>"
-- this lua script when called will create a file with the given filePath. fileAction determines if we're appending only, or overriding entirely. fileContent is what to write.

------------------------------------------------------------
-- Read args (MQ passes args via ...)
------------------------------------------------------------
local args = {...}
local fileAction = args[1] -- [create|createappend|appendonly]
local filePath = args[2]
local fileContent = args[3]

------------------------------------------------------------
-- Functions
------------------------------------------------------------
local function fileExists(path)
    local f = io.open(path, "rb")
    if f then f:close() return true end
    return false
end
local function trim(s)
    return (s:gsub("^%s+", ""):gsub("%s+$", ""))
end

------------------------------------------------------------
-- Core Thread
------------------------------------------------------------
-- invalid filepath
if not filePath then
    print("ERROR: invalid filePath.")
    return
end
filePath = trim(filePath)

-- empty filepath
if filePath == "" then
    print("ERROR: filePath is empty.")
    return
end

-- invalid fileAction
if not fileAction == "create" or not fileAction == "createappend" or not fileAction == "append" then
    print("ERROR: fileAction must be one of [create|createappend|appendonly].")
    return
end

-- file exists
if fileExists(filePath) then
    if fileAction == "create" then
        local f = io.open(filePath, "w")
        print("SUCCESS: File overwritten.")
        f:write(fileContent .. "\n")
        f:close()
        return
    elseif fileAction == "createappend" or fileAction == "appendonly" then
        local f = io.open(filePath, "a")
        f:write(fileContent .. "\n")
        f:close()
        print("SUCCESS: File updated.")
        return
    end
end

-- file does not exist
if not fileExists(filePath) then
    if fileAction == "create" or fileAction == "createappend" then
        local f = io.open(filePath, "w")
        f:write(fileContent .. "\n")
        f:close()
        print("SUCCESS: File created.")
        return
    elseif fileAction == "appendonly" then
        print("ERROR: No file to append.")
        return
    end
end

