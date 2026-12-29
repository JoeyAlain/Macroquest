

|----------------------------
| Chat Events
|----------------------------
|...

|----------------------------
Sub GetElementCountInIni(string iniString)
|----------------------------
	| returns the number of items in an ini string
	/declare count int local ${Math.Calc[${iniString.Count[|]}-1]}
/return ${count}
|----------------------------
Sub GetStringElementCountBySeparator(string theString, string separator)
|----------------------------
	| PURPOSE: returns the number of elements in a string separated by an indicated character

	| identify string length, leading and trailing characters
	/declare leadCharacter string local ${theString.Left[1]}
	/declare trailCharacter string local ${theString.Right[1]}

	| if leading or trailing character is separator, trim that.
	/if (${leadCharacter.Equal[${separator}]}) {
		/call TrimString "${theString}" "${separator}" "fromStart"
		/varset theString ${Macro.Return}
	}
	/if (${trailCharacter.Equal[${separator}]}) {
		/call TrimString ${theString} ${separator} "fromEnd"
		/varset theString ${Macro.Return}
	}

	| count the number of occurrences of separator, and the number of string elements is equal to that number, + 1.
	/declare elementCount int local ${Math.Calc[${theString.Count[${separator}]}+1]}

/return ${elementCount}
|----------------------------
Sub TrimString(string paramString, string paramCharacter, string paramType)
|----------------------------
	| PURPOSE: trims a string, removing characters from various places in the string based on your parameters
	| INPUTS: paramString, paramCharacter, and paramType. paramType can be one of [fromStart, fromEnd, all].
	| OUTPUTS: the trimmed string

	/declare leadCharacter string local ${paramString.Left[1]}
	/declare trailCharacter string local ${paramString.Right[1]}

	| trim from start
	/if (${paramType.Equal[fromStart]}) {
		/if (${leadCharacter.Equal[${paramCharacter}]}) {
			/varset paramString ${paramString.Right[${Math.Calc[${paramString.Length}-1]}]}
		}
	}
	| trim from end
	/if (${paramType.Equal[fromEnd]}) {
		/if (${trailCharacter.Equal[${paramCharacter}]}) {
			/varset paramString ${paramString.Left[${Math.Calc[${paramString.Length}-1]}]}
		}
	}
	| trim all
	/if (${paramType.Equal[all]}) {
		/varset paramString ${paramString.Replace[${paramCharacter},]}
	}
/return ${paramString}
|----------------------------
Sub IndexThisString(string strStringToIndex,int intSegmentsToIndex,string strBreakChar)
|----------------------------
	|receives a string and breaks it up using a break character, then sets each segment
	|as an outer variable accessible by other macros. To ensure these variables aren't used 
	|erroneously without being wiped they are cleaned when this macro is called.
	|/echo IndexThisString called, strStringToIndex=${strStringToIndex},intSegmentsToIndex=${intSegmentsToIndex},strBreakChar=${strBreakChar}
	
	|clean vars
	/varset strWorkingString 		""
	/varset n 						0
	/varset intIndexBreak[9] 		0
	/varset strIndexPart[9] 		""

	|Indexing Loop
	/varset strWorkingString ${strStringToIndex}
	/for n 1 to ${intSegmentsToIndex}
		/delay 0.5
		/if (${n} < ${intSegmentsToIndex}) {
		|/echo trying to find break char ${strBreakChar}
			/if (${Int[${strWorkingString.Find[${strBreakChar}]}]} > 0) {
				/varset intIndexBreak[${n}] ${Int[${strWorkingString.Find[${strBreakChar}]}]}
				/varset strIndexPart[${n}] ${strWorkingString.Left[${Int[${Math.Calc[${intIndexBreak[${n}]}-1]}]}]}
				/varset strWorkingString ${strWorkingString.Right[-${intIndexBreak[${n}]}]}
			} else {
				/echo first instance of -> ${strBreakChar} <- break character, resulting in array value of 0. Error.
				/varset strIndexPart[${n}] ${strWorkingString}
			}
		} else /if (${n} == ${intSegmentsToIndex}) {
			/varset strIndexPart[${n}] ${strWorkingString}
		}
	/next n
/return
|----------------------------
Sub BuildTargetArray(string strTargetLabel)
|----------------------------
	|receives a target label and breaks it apart into an array of targets for casting
	/varset strTargetNameArray[20]	""
	/varset intTargetIDArray[20]	0
	/varset strTargetTypeArray[20]	""
	/varset intTargetCount			0
	/varset boolIsValidTarget		false

	/delay 1

	|Self
	/if (${strTargetLabel.Equal[Self]}) {
		/varset boolIsValidTarget true
		|increase target counter
		/varcalc intTargetCount ${intTargetCount}+1
		|load values into array
		/call AddThisToTargetArray "1" "${Me.Name}" "${Me.ID}" "${Me.Type}"
	}
	|Toons or All
	/if (${strTargetLabel.Equal[Toons]} || ${strTargetLabel.Equal[All]}) {
		/varset boolIsValidTarget true
		|Identify all group members
		/for g 0 to ${Group}
			|increase target counter
			/varcalc intTargetCount ${intTargetCount}+1
			|load values into array
			/call AddThisToTargetArray "${intTargetCount}" "${Group.Member[${g}].Spawn.Name}" "${Group.Member[${g}].Spawn.ID}" "${Group.Member[${g}].Spawn.Type}"
		/next g
	}	
	|Melee or MeleeAndPets
	/if (${strTargetLabel.Equal[Melee]} || ${strTargetLabel.Equal[MeleeAndPets]}) {
		/varset boolIsValidTarget true
		/for g 0 to ${Group}
			|If Melee class
			/varset gClass ${Group.Member[${g}].Class}
			/if (${gClass.Equal[Warrior]} || ${gClass.Equal[Paladin]} || ${gClass.Equal[Shadow Knight]} || ${gClass.Equal[Ranger]} || ${gClass.Equal[Monk]} || ${gClass.Equal[Rogue]} || ${gClass.Equal[Beastlord]} || ${gClass.Equal[Berserker]} || ${gClass.Equal[Bard]}) {
				|increase target counter
				/varcalc intTargetCount ${intTargetCount}+1
				|load values into array
				/call AddThisToTargetArray "${intTargetCount}" "${Group.Member[${g}].Spawn.Name}" "${Group.Member[${g}].Spawn.ID}" "${Group.Member[${g}].Spawn.Type}"
			}
		/next g
	}
	|PureCasters
	/if (${strTargetLabel.Equal[PureCasters]}) {
		/varset boolIsValidTarget true
		|Identify pure casters in group
		/for g 0 to ${Group}
			/varset gClass ${Group.Member[${g}].Class}
			/if (${gClass.Equal[Enchanter]} || ${gClass.Equal[Magician]} || ${gClass.Equal[Wizard]} || ${gClass.Equal[Necromancer]}) {
				|increase target counter
				/varcalc intTargetCount ${intTargetCount}+1
				|load values into array
				/call AddThisToTargetArray "${intTargetCount}" "${Group.Member[${g}].Spawn.Name}" "${Group.Member[${g}].Spawn.ID}" "${Group.Member[${g}].Spawn.Type}"
			}
		/next g
	}
	|Casters
	/if (${strTargetLabel.Equal[Casters]}) {
		/varset boolIsValidTarget true
		|Identify all casters in group
		/for g 0 to ${Group}
			/if (${Group.Member[${g}].Class.CanCast}) {
				|increase target counter
				/varcalc intTargetCount ${intTargetCount}+1
				|load values into array
				/call AddThisToTargetArray "${intTargetCount}" "${Group.Member[${g}].Spawn.Name}" "${Group.Member[${g}].Spawn.ID}" "${Group.Member[${g}].Spawn.Type}"
			}
		/next g
	}
	|Pets or MeleeAndPets or All
	/if (${strTargetLabel.Equal[MeleeAndPets]} || ${strTargetLabel.Equal[Pets]} || ${strTargetLabel.Equal[All]}) {
		/varset boolIsValidTarget true
		|Identify Pets in group
		/for g 0 to ${Group}
			/varset gClass ${Group.Member[${g}].Class}
			/if (${gClass.Equal[Shadow Knight]} || ${gClass.Equal[Beastlord]} || ${gClass.Equal[Druid]} || ${gClass.Equal[Magician]} || ${gClass.Equal[Necromancer]} || ${gClass.Equal[Enchanter]} || ${gClass.Equal[Shaman]}) {
				|Is pet class, find pet.
				/varset thePetName ${Group.Member[${g}].Spawn.Pet.Name}
				/if (${thePetName.NotEqual[NO PET]}) {
					|Pet active
					/varset thePetID ${Group.Member[${g}].Spawn.Pet.ID}
					/varcalc intTargetCount ${intTargetCount}+1
					|load values into array
					/call AddThisToTargetArray "${intTargetCount}" "${thePetName}" "${thePetID}" "Pet"
				}
			}
		/next g
	}
	|Name (specific toon name), we check this by evaluating whether targetcount is 0 still, if so, might be a toon name.
	|/if (${intTargetCount}==0)
		|compare against all known toon names, checks group first and then just manually targets
		/for g 0 to ${Group} {}
			|group member match found
			/if (${Group.Member[${g}].Name.Equal[${strTargetLabel}]}) {
				/varset boolIsValidTarget true
				|increase target counter
				/varcalc intTargetCount ${intTargetCount}+1
				|load values into array
				/call AddThisToTargetArray "${intTargetCount}" "${Group.Member[${g}].Spawn.Name}" "${Group.Member[${g}].Spawn.ID}" "${Group.Member[${g}].Spawn.Type}"
			|no match found, check next group member
			} else {
				/next g
			}
		/next g
		|if no valid group member found, attempt to target manually
		|/if (${Spawn[${strTargetLabel}].ID} != NULL) {
		|	|target is a valid target in the world, attempt to target
		|	/target ${strTargetLabel}
		|	/delay 2
		|	/if (${Target.Name.Equal[${strTargetLabel}]}) {
		|		|valid target found
		|		/varset boolIsValidTarget true
		|		|increase target counter
		|		/varcalc intTargetCount ${intTargetCount}+1
		|		|load values into array
		|		/call AddThisToTargetArray "${intTargetCount}" "${Target.Name}" "${Target.ID}" "${Target.Type}"	
		|	}
		|}
	|/next
	|NamePet (specific toon name pet), this is the last check. If intTargetCount is still 0, and no group members match, we evaluate against this.
	/if (${intTargetCount}==0) {
		|search string and look for word 'Pet'
		/varset strWorkingString ${strTargetLabel}
		/if (${strWorkingString.Find[Pet]} > 0) {
			|the label contains the word 'Pet', beginning at the right of the string, strip off 3 characters (length of the word 'Pet')
			/varset strIndexPart[1] ${strWorkingString.Left[${Int[${Math.Calc[${intIndexBreak[${n}]}-3]}]}]}
			|the remainder is the toon's name, we can now loop through the group and look for matches
			/for g 0 to ${Group}
				|does this group member match target label?
				/if (${Group.Member[${g}].Name.Equal[${strIndexPart[1]}]}) {
					/varset boolIsValidTarget true
					|increase target counter
					/varcalc intTargetCount ${intTargetCount}+1
					|load values into array
					/call AddThisToTargetArray "${intTargetCount}" "${Group.Member[${g}].Spawn.Pet.Name}" "${Group.Member[${g}].Spawn.Pet.ID}" "${Group.Member[${g}].Spawn.Pet.Type}"
				}
			/next g
		}
	}
	|target label not found, boolIsValidTarget is still false
	/if (!${boolIsValidTarget}) {
		/echo "Target: [${strTargetLabel}] not found in BuildTargetArray function. Check my INI file."
		/return 0
	}

/return
|----------------------------
Sub AddThisToTargetArray(int theCount,string theName,int theID,string theType)
|----------------------------
	|Adds to the existing TargetArray we're building, used in conjunction with BuildTargetArray
	/varset strTargetNameArray[${theCount}] ${theName}
	/varset intTargetIDArray[${theCount}] ${theID}
	/varset strTargetTypeArray[${theCount}] ${theType}
/return
|----------------------------
Sub BuildIniArray(string iniFile)
|----------------------------
	| *** UNDER CONSTRUCTION ***
	| *** UNDER CONSTRUCTION ***
	
	| takes in an ini file, and builds an multi-dimensional array representing all of the ini sections, keys, and values.

	| categories
	/declare categories string local ${Ini[${iniFile}]}
	/call GetIniCount ${categories}
	/declare count int local ${Macro.Return}
	/declare iniConfig[${count}] string outer ""
	/call IndexThisString "${categories}" "${Math.Calc[${count}+2]}" "|"
	/for x 1 to ${count}
		/varset iniConfig[${x}] ${strIndexPart[${x}]}
	/next x

/return
|----------------------------
Sub Utils_AddItemToIni(string iniPath, string section, string keyPrefix, string valueToAdd)
|----------------------------
	| this function adds an item to any .ini file
	/declare iniFile 			string 	local ${iniPath}
	/declare index   			int    	local 1
	/declare key     			string 	local
	/declare currentValue 		string 	local

	| Scan through existing key:value pairs
	:Utils_AddItemToIni_ScanStart
	/varset key ${keyPrefix}${index}
	/varset currentValue ${Ini[${iniFile},${section},${key}]}

	| Duplicate check (case-insensitive)
	/if (${currentValue.Equal[${valueToAdd}]}) {
		/echo [${valueToAdd}] already exists in section [${section}]. Skipping.
		/return
	}

	| If currentValue pair is a period(.) or empty, write our item to this key
	/if (${currentValue.Equal[.]} || ${currentValue.Equal[]} || ${currentValue.Equal[NULL]}) {
		/ini "${iniFile}" "${section}" "${key}" "${valueToAdd}"
		/echo Added [${valueToAdd}] to section [${section}].
		/return
	}

	| Increment and check next key
	/varcalc index ${index}+1
	/goto :Utils_AddItemToIni_ScanStart	

/return
|----------------------------
Sub Utils_RemoveItemFromIni(string iniPath, string section, string keyPrefix, string valueToRemove)
|----------------------------
	| this function removes an item from any .ini file, leaving that key with an empty value
	/declare iniFile 			string 	local ${iniPath}
	/declare index   			int    	local 1
	/declare key     			string 	local
	/declare currentValue		string 	local
	/declare lastKey			int		local ${Ini.File[${iniPath}].Section[${section}].Key.Count}

	| Iterate through all keys for this section and look for our valueToRemove
	/for index 1 to ${lastKey}
		/varset key ${keyPrefix}${index}
		/varset currentValue ${Ini[${iniFile},${section},${key}]}
		/if (${currentValue.Equal[${valueToRemove}]}) {
			/ini "${iniFile}" "${section}" "${key}" "."
			/echo Removed [${valueToRemove}] from section [${section}].
			/return
		}
	/next index

	| Item not found
	/echo [${valueToRemove}] not found in section [${section}]. Nothing to remove.

/return
|----------------------------
Sub Utils_SoftCompactIniSection(string iniPath, string iniFriendlyName, string section, string keyPrefix)
|----------------------------
	/echo Soft Compacting ${iniFriendlyName}, section [${section}].
	
	| This function will iterate through all the keys for a given section in a given .ini, and compact the entries, removing empty or null values and moving all key:value pairs up.
	/declare index   			int    	local
	/declare key     			string 	local
	/declare keyToUse			string 	local NULL
	/declare currentValue		string 	local
	/declare lastKey			int		local ${Ini.File[${iniPath}].Section[${section}].Key.Count}
	
	| Iterate through all keys for this section until we find a period (.)
	/for index 1 to ${lastKey}
		/varset key ${keyPrefix}${index}
		/varset currentValue ${Ini[${iniPath},${section},${key}]}

		| found a period (.), NULL, or empty value - save this key index if we don't have one saved
		/if (${currentValue.Equal[.]} || ${currentValue.Equal[]} || ${currentValue.Equal[NULL]}) {
			/if (${keyToUse.Equal[NULL]}) {
				/varset keyToUse ${key}
			}
		| found a valid item, move it up if we have a free key open and then reset our counter
		} else {
			/if (${keyToUse.NotEqual[NULL]}) {
				/ini "${iniPath}" "${section}" "${keyToUse}" "${currentValue}"
				/ini "${iniPath}" "${section}" "${key}" "."
				/varset keyToUse NULL
				/varset index 0
			}
		}
	/next index
/return
|----------------------------
Sub Utils_HardCompactIniSection(string iniPath, string iniFriendlyName, string section, string keyPrefix)
|----------------------------
	/echo Hard Compacting ${iniFriendlyName}, section [${section}].
	
	| This function will rewrite an ini section, removing lines with a value of [.], entirely. Once rewritten, all values will use new keys and empty keys will be dropped.
	|**
	/declare index   			int    	local
	/declare key     			string 	local
	/declare keyToUse			string 	local NULL
	/declare currentValue		string 	local
	/declare lastKey			int		local ${Ini.File[${iniPath}].Section[${section}].Key.Count}
	
	| Iterate through all keys for this section until we find a period (.)
	/for index 1 to ${lastKey}
		/varset key ${keyPrefix}${index}
		/varset currentValue ${Ini[${iniPath},${section},${key}]}

		| found a period (.), NULL, or empty value - save this key index if we don't have one saved
		/if (${currentValue.Equal[.]} || ${currentValue.Equal[]} || ${currentValue.Equal[NULL]}) {
			/if (${keyToUse.Equal[NULL]}) {
				/varset keyToUse ${key}
			}
		| found a valid item, move it up if we have a free key open and then reset our counter
		} else {
			/if (${keyToUse.NotEqual[NULL]}) {
				/ini "${iniPath}" "${section}" "${keyToUse}" "${currentValue}"
				/ini "${iniPath}" "${section}" "${key}" "."
				/varset keyToUse NULL
				/varset index 0
			}
		}
	/next index
	**|
/return
|----------------------------
Sub Log(bool echoFlag, string logMessage)
|----------------------------
	| this function uses our Lua scripts to log messages to our log folder.
	/if (${echoFlag}) {
		/echo ${logMessage}
	}
   	/lua run "${DIR_LUA}/log.lua" "${DIR_LOGS}/" "${logMessage}"
/return
|----------------------------
Sub Utils_CreateFolder(string folderPath)
|----------------------------
	| this function creates a new folder if it doesn't exist.

   	/lua run "${DIR_LUA}/create_folder.lua" "${folderPath}"
/return
|----------------------------
Sub Utils_WriteFile(string fileAction, string filePath, string fileContent)
|----------------------------
	| this function performs file writing operations
   	/lua run "${DIR_LUA}/write_file.lua" "${fileAction}" "${filePath}" "${fileContent}"
/return
|----------------------------
Sub Utils_DeleteFile(string filePath)
|----------------------------
	| this function performs file deletion operations
   	/lua run "${DIR_LUA}/delete_file.lua" "${filePath}"
/return
|----------------------------
Sub Utils_IsItemWorn(string itemName)
|----------------------------
	| Checks itemName and returns TRUE if it's currently equipped.
	/if (${Me.Inventory[leftear].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[head].Name.Equal[${itemName}]}) /return TRUE
    /if (${Me.Inventory[face].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[rightear].Name.Equal[${itemName}]}) /return TRUE

	/if (${Me.Inventory[chest].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[arms].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[waist].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[leftwrist].Name.Equal[${itemName}]}) /return TRUE

    /if (${Me.Inventory[neck].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[back].Name.Equal[${itemName}]}) /return TRUE
    /if (${Me.Inventory[shoulders].Name.Equal[${itemName}]}) /return TRUE
    /if (${Me.Inventory[rightwrist].Name.Equal[${itemName}]}) /return TRUE
    
    /if (${Me.Inventory[legs].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[hands].Name.Equal[${itemName}]}) /return TRUE
    /if (${Me.Inventory[charm].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[feet].Name.Equal[${itemName}]}) /return TRUE

	/if (${Me.Inventory[leftfinger].Name.Equal[${itemName}]}) /return TRUE
    /if (${Me.Inventory[rightfinger].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[powersource].Name.Equal[${itemName}]}) /return TRUE

    /if (${Me.Inventory[mainhand].Name.Equal[${itemName}]}) /return TRUE
    /if (${Me.Inventory[offhand].Name.Equal[${itemName}]}) /return TRUE
    /if (${Me.Inventory[ranged].Name.Equal[${itemName}]}) /return TRUE
	/if (${Me.Inventory[ammo].Name.Equal[${itemName}]}) /return TRUE
	
    /return FALSE
/return
|----------------------------
Sub Utils_GetStringElement(string theString, string del, int pos)
|----------------------------
	| Accepts a string, splits it on the delimeter and returns the pos value, where pos is the position of the element you want, prior to the split.
	| Example: for a string like "Fine Steel Longsword|1008", if I wanted the item name I would call >> Utils_GetStringElement "|" 1 <<. 
	| And for the item ID I would call >> Utils_GetStringElement "|" 2 <<. 
	/declare stringElement string local ${String[${theString}].Arg[${pos},${del}]}
/return ${stringElement}
