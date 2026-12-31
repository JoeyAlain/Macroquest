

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
    /varset doAutoCombine false
/return
|----------------------------
Sub Event_NoSpace
|----------------------------
    /echo Inventory is full. Stopping macro.
    /varset doAutoCombine false
/return
|----------------------------
Sub Event_WrongContainer
|----------------------------
    /echo Wrong container selected. Stopping macro.
    /varset doAutoCombine false
/return