-- delete_file.lua
-- Usage:
-- /lua run delete_file.lua "<filePath>" 
-- this lua script when called will create a file with the given filePath. fileAction determines if we're appending only, or overriding entirely. fileContent is what to write.

------------------------------------------------------------
-- Read args (MQ passes args via ...)
------------------------------------------------------------
local args = {...}
local filePath = args[1]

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
if not fileExists(filePath) then
    print("Nothing to delete, file doesn't exist.")
    return
end
filePath = trim(filePath)

-- empty filepath
if filePath == "" then
    print("ERROR: filePath is empty.")
    return
end

-- file exists
if fileExists(filePath) then
    local ok, err = os.remove(filePath)
    if ok then
        print("SUCCESS: File deleted.")
    else
        print("ERROR: Could not delete file." .. err)
    end
end
