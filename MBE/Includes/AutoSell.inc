|----------------------------
| Chat Events
|----------------------------
#Event AutoSell_Show_Help       "MBE.AutoSell.Help"
#Event AutoSell_Reset	        "MBE.AutoSell.Reset" | if no chat channel specified, only picked up in MQ window
#Event AutoSell_Add             "MBE.AutoSell.Add"
#Event AutoSell_Remove          "MBE.AutoSell.Remove"
#Event AutoSell_Test            "MBE.AutoSell.Test"
#Event AutoSell_Compact_Soft    "MBE.AutoSell.Compact.Soft"
#Event AutoSell_Compact_Hard    "MBE.AutoSell.Compact.Hard"
#Event AutoSell_Sell_Flagged    "MBE.AutoSell.Sell.Flagged"
#Event AutoSell_Sell_Bags       "MBE.AutoSell.Sell.Bags.#0#"

|----------------------------
Sub AutoSell_Load_Plugin
|----------------------------
    | Plugin Banner
    /declare AUTOSELL_VERSION string outer v1.0
    /echo ===================================
    /call log True "MBE AutoSell Plugin ${AUTOSELL_VERSION}"
    /echo ===================================

    | Plugin Settings
    /declare AUTOSELL_INI_NAME          string outer ${Me.Name}_AutoSell.ini
    /declare AUTOSELL_DIR               string outer ${DIR_MBE}/AutoSell
    /declare AUTOSELL_INI_PATH          string outer ${AUTOSELL_DIR}/${AUTOSELL_INI_NAME}

    | Plugin Config
    /call AutoSell_Setup_Aliases
    /call Event_AutoSell_Compact_Soft

    | Display Instructions
    /echo AutoSell successfully loaded. Type /autosell.help for a list of commands. If you don't have an AutoSell folder or .ini file yet, run /autosell.reset.
    /echo 

/return
|----------------------------
Sub Event_AutoSell_Reset
|----------------------------
    | Creates a new autosell folder and new autosell.ini file, either for first time users or resetting purposes
    /echo
    /call AutoSell_Setup_Folder
    /call AutoSell_Validate_Ini
/return
|----------------------------
Sub AutoSell_Setup_Aliases
|----------------------------
    /echo Setting up aliases
    /alias /autosell.help /echo MBE.AutoSell.Help
    /alias /autosell.reset /echo MBE.AutoSell.Reset
    /alias /autosell.add /echo MBE.AutoSell.Add
    /alias /autosell.remove /echo MBE.AutoSell.Remove
    /alias /autosell.test /echo MBE.AutoSell.Test
    /alias /autosell.compact.soft /echo MBE.AutoSell.Compact.Soft
    /alias /autosell.compact.hard /echo MBE.AutoSell.Compact.Hard
    /alias /autosell.sell /echo MBE.AutoSell.Sell
    /alias /autosell.sell.bags.1 /echo MBE.AutoSell.Sell.Bags.1
    /alias /autosell.sell.bags.2 /echo MBE.AutoSell.Sell.Bags.2
    /alias /autosell.sell.bags.3 /echo MBE.AutoSell.Sell.Bags.3
    /alias /autosell.sell.bags.4 /echo MBE.AutoSell.Sell.Bags.4
    /alias /autosell.sell.bags.5 /echo MBE.AutoSell.Sell.Bags.5
    /alias /autosell.sell.bags.6 /echo MBE.AutoSell.Sell.Bags.6
    /alias /autosell.sell.bags.7 /echo MBE.AutoSell.Sell.Bags.7
    /alias /autosell.sell.bags.8 /echo MBE.AutoSell.Sell.Bags.8
    /alias /autosell.sell.bags.9 /echo MBE.AutoSell.Sell.Bags.9
/return
|----------------------------
Sub AutoSell_Setup_Folder
|----------------------------
    /echo Setting up AutoSell folder
    /call Utils_CreateFolder "${AUTOSELL_DIR}"
    /call Utils_WriteFile "createappend" "${AUTOSELL_DIR}/.gitinclude" ""
/return
|----------------------------
Sub AutoSell_Validate_Ini
|----------------------------
	/if (${Ini[${AUTOSELL_INI_PATH}].NotEqual[NULL]}) {
		/echo Validating .ini -> Found ${AUTOSELL_INI_NAME}
	} else {
		/echo Validating .ini -> No autosell.ini found. Creating ${AUTOSELL_INI_NAME}.
        /call AutoSell_BuildIni
	}
/return
|----------------------------
Sub Event_AutoSell_Reset
|----------------------------
    /echo Resetting AutoSell
    /call Utils_DeleteFile "${AUTOSELL_INI_PATH}"
    /call AutoSell_Setup_Folder
    /call AutoSell_Validate_Ini
/return
|----------------------------
Sub AutoSell_BuildIni
|----------------------------
    | Build the starter autosell.ini file
    /echo Creating starter AutoSell .ini file
    /ini "${AUTOSELL_INI_PATH}" "SELL" "Item1" ""
/return
|----------------------------
Sub Event_AutoSell_Show_Help
|----------------------------
    /echo Available commands for AutoSell Plugin
    /echo > /autosell.help -> Displays help menu for autosell.
    /echo > /autosell.reset -> Rebuilds your AutoSell folder and .ini file.
    /echo > /autosell.add -> Adds item on cursor to autosell list.
    /echo > /autosell.remove -> Removes item on cursor from autosell list.
    /echo > /autosell.compact.soft -> Soft compacts the autosell.ini file, removing empty lines and placing them at the bottom.
    /echo > /autosell.compact.hard -> Hard compacts the autosell.ini file, rewriting it without empty lines.
    /echo > /autosell.sell.flagged -> Sells all flagged items to vendor.
    /echo > /autosell.sell.bags.# -> Sells # inventory slots, including items in bags, beginning with slot 1.
/return
|----------------------------
Sub Event_AutoSell_Add(string itemName)
|----------------------------
    | get item on cursor
    /declare cursor_item_id string local ${Cursor.ID}
    /declare cursor_item_name string local ${Cursor.Name}

    | return if null
    /if (${cursor_item_id.Equal[NULL]}) {
        /echo Item missing from cursor
        /return
    }

    | add this item to .ini, under SELL category
    /call Utils_AddItemToIni "${AUTOSELL_INI_PATH}" "SELL" "Item" "${cursor_item_name}|${cursor_item_id}"

/return
|----------------------------
Sub Event_AutoSell_Remove(string itemName)
|----------------------------
    | get item on cursor
    /declare cursor_item_id string local ${Cursor.ID}
    /declare cursor_item_name string local ${Cursor.Name}

    | return if null
    /if (${cursor_item_id.Equal[NULL]}) {
        /echo Item missing from cursor
        /return
    }

    | remove this item from .ini, under SELL category
    /call Utils_RemoveItemFromIni "${AUTOSELL_INI_PATH}" "SELL" "Item" "${cursor_item_name}|${cursor_item_id}"

/return
|----------------------------
Sub Event_AutoSell_Test
|----------------------------
    | for testing and debugging
    /echo ${Ini.File[${AUTOSELL_INI_PATH}].Section.Count}
/return
|----------------------------
Sub Event_AutoSell_Compact_Soft
|----------------------------
    /call Utils_SoftCompactIniSection "${AUTOSELL_INI_PATH}" "AutoSell.ini" "SELL" "Item"
/return
|----------------------------
Sub Event_AutoSell_Compact_Hard
|----------------------------
    /call Utils_HardCompactIniSection "${AUTOSELL_INI_PATH}" "AutoSell.ini" "SELL" "Item"
/return
|----------------------------
Sub Event_AutoSell_Sell_Flagged
|----------------------------
    | auto sells everything in your bags that is marked to sell.
    /call Event_AutoSell_Sell "byFlag"
/return
|----------------------------
Sub Event_AutoSell_Sell_Bags(int numBagsToSell)
|----------------------------
    | auto sells everything in your bags, starting with inventory slot 23 and going up to numBagsToSell
    /call Event_AutoSell_Sell "byBag" "${numBagsToSell}"
/return
|----------------------------
Sub Event_AutoSell_Sell(string sellType, int numBagsToSell)
|----------------------------
    | Setup
    /declare invItem                string  local ""
    /declare invSlot                int     local 0
    /declare bagSlot                int     local 0
    /declare bagSlotsToIterate      int     local 0

    | Calc sellType
    /if (${sellType.NotEqual[byBag]}) {
        /varset sellType byFlag
    }

    | calc bagSlotsToIterate
    /if (${sellType.Equal[byFlag]}) {
        /varset bagSlotsToIterate 10
        /echo -- Auto selling marked items to vendor.
    } else /if (${sellType.Equal[byBag]}) {
        /echo -- Auto selling everything in the first [${numBagsToSell}] bag slots.
        /varset bagSlotsToIterate ${numBagsToSell}
    }
    
    | Vendor window open
    /if (${Window[MerchantWnd].Open}) {
        
        | Iterate through inventory slots
        /for invSlot 23 to ${Math.Calc[${bagSlotsToIterate} + 22].Int}
            | If this is a bag
            /if (${Me.Inventory[${invSlot}].Container} > 0) {
                | Iterate through all bag slots
                /for bagSlot 1 to ${Me.Inventory[${invSlot}].Container}
                    | mark this item as current item
                    /varset invItem ${Me.Inventory[${invSlot}].Item[${bagSlot}]}
                    /call AutoSell_Sell_Process_Item "${invItem}" "${invSlot}" "${bagSlot}" "${sellType}"
                /next bagSlot
            | Not a bag, just an item
            } else {
                | mark this item as current item
                /varset invItem ${Me.Inventory[${invSlot}]}
                /call AutoSell_Sell_Process_Item "${invItem}" "${invSlot}" "0" "${sellType}"
            }
        /next invSlot
        /echo -- Done selling
    | No vendor window open
    } else {
        /echo Open a merchant sell window first!
    }

/return
|----------------------------
Sub AutoSell_Sell_Process_Item(string invItem, int invSlot, int bagSlot, string sellType)
|----------------------------
    | helper function called by Event_AutoSell_Sell

    | setup
    /declare sellListTotalKeys      int     local 0
    /declare sellListItemString     string  local ""
    /declare sellListItem           string  local ""
    /declare sellListKey            int     local 0

    | load autosell list
    /varset sellListTotalKeys ${Ini.File[${AUTOSELL_INI_PATH}].Section[SELL].Key.Count}

    | If this is a valid, real item
    /if (${invItem.NotEqual[NULL]}) {
        | If we're selling by flag
        /if (${sellType.Equal[byFlag]}) {
            | Iterate through each item on our autosell list
            /for sellListKey 1 to ${sellListTotalKeys} {
                /varset sellListItemString ${Ini.File[${AUTOSELL_INI_PATH}].Section[SELL].Key[Item${sellListKey}].Value}
                /call Utils_GetStringElement "${sellListItemString}" "|" 1
                /varset sellListItem ${Macro.Return} 
                | Validate this sell item isn't null
                /if (${sellListItem.NotEqual[NULL]} && ${sellListItem.NotEqual[.]}) {
                    | if this inventory item matches this sell list item, sell it.
                    /if (${invItem.Equal[${sellListItem}]}) {
                        /call AutoSell_Sell_Do_Item_Sale "${invItem}" "${invSlot}" "${bagSlot}"
                    }
                }
            }
            /next sellListKey
        | If we're selling byBag
        } else /if (${sellType.Equal[byBag]}) {
            /call AutoSell_Sell_Do_Item_Sale "${invItem}" "${invSlot}" "${bagSlot}"
        }
    }
/return false
|----------------------------
Sub AutoSell_Sell_Do_Item_Sale(string invItem, int invSlot, int bagSlot)
|----------------------------
    | setup
    /declare itemQty int local 0

    | select the item by invSlot bagSlot so we get the right one, and not a duplicate.
    /delay 4
    /itemnotify in pack${Math.Calc[${invSlot}-22].Int} ${bagSlot} leftmouseup
    | set item qty
    /if (${bagSlot} == 0) {
        /varset itemQty ${Me.Inventory[${invSlot}].Stack}
    } else {
        /varset itemQty ${Me.Inventory[${invSlot}].Item[${bagSlot}].Stack}
    }
    /echo Selling! [${invItem}] x ${itemQty}
    /delay 4
    /sellitem ${itemQty}
/return true







