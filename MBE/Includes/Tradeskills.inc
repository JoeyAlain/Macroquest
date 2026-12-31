

|----------------------------
Sub DoTradeskillRoutines
|----------------------------
    /if (${doAutoCombine}) {
        /call AutoCombine
    }
/return
|----------------------------
Sub AutoCombine
|----------------------------
    #Event MissingItem "#*#You are missing#*#"
    #Event NoSpace "#*#There was no place to put that#*#"
    #Event WrongContainer "#*#You cannot combine these items in this container type!#*#"
    /if (${Cursor.ID}) /autoinventory
    /delay 2
    /nomodkey /notify TradeskillWnd CombineButton leftmouseup
    /delay 3
    /if (${Cursor.ID}) /autoinventory
    /delay 2
/return
|----------------------------
Sub Event_MissingItem
|----------------------------
    /echo Out of components. Stopping macro.
    /endmacro
/return
|----------------------------
Sub Event_NoSpace
|----------------------------
    /echo Inventory is full. Stopping macro.
    /endmacro
/return
|----------------------------
Sub Event_WrongContainer
|----------------------------
    /echo Wrong container selected. Stopping macro.
    /endmacro
/return