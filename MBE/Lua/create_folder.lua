-- make_folder.lua
-- Usage:
-- /lua run make_folder.lua "<folderPath>"

local args = {...}
local folderPath = args[1]

os.execute('mkdir "' .. folderPath .. '" 2>nul')