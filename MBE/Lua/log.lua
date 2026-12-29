

-- logger.lua
-- Usage:
-- lua log.lua <logPath> <logMessage>

--------------------------------------------------
-- Validate params
--------------------------------------------------
local args = {...}
local logPath = args[1]
local logMessage = args[2]

if not logPath or not logMessage then
    print("Usage: lua log.lua <logPath> <logMessage>")
    os.exit(1)
end

--------------------------------------------------
-- Build filename (YYYY-MM-DD.log)
--------------------------------------------------
local dateStr = os.date("%Y-%m-%d")
local timeStr = os.date("%H:%M:%S")

-- normalize slash (works on Windows/Linux)
local sep = package.config:sub(1,1)
if logPath:sub(-1) ~= sep then
    logPath = logPath .. sep
end

local filePath = logPath .. dateStr .. ".log"

--------------------------------------------------
-- Open in append mode (creates if missing)
--------------------------------------------------
local file, err = io.open(filePath, "a")

if not file then
    print("Failed to open log file: " .. tostring(err))
    os.exit(1)
end

--------------------------------------------------
-- Write entry
--------------------------------------------------
file:write(string.format("[%s] %s\n", timeStr, logMessage))
file:close()
