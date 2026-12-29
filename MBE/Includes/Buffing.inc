|----------------------------
Sub GetBuffProxies
|----------------------------
	/echo Setting up buff proxies...
	| Returns an array of buff proxies so we can message those characters to record buffs. We have to message one proxy per 
	| client that is running characters, so all characters know about all other character buffs.

	| determine how many clients we have listed in the [CLIENTS] category
	/call GetElementCountInIni ${Ini[${iniConfig},CLIENTS]}
	/declare clientCount int local ${Macro.Return}
	| Setup our client array. We know how many client machines we need, but we don't
	| know how many characters are on each client so we'll have to convert this array to another one, later, to add that in.
	| For now we'll make the limit [6] characters per client.
	/declare maxToonsPerClient int local 6
	/declare clients[${clientCount},${maxToonsPerClient}] string local ""
	| loop through the clients
	/for x 1 to ${clientCount}
		/declare clientNameString ${Ini[${iniConfig},CLIENTS,${x}]}
		| ex: clientNameString = "Joe,John,Sue,Sally"
		/call GetStringElementCountBySeparator "${clientNameString}" ","
		/declare nameCount int local ${Macro.Return}
		| ex: nameCount = 4
		| loop through the names
		/for y 1 to ${nameCount}
			| setup the client/name combos in the array
			/varset clients[${x},${y}] ${String[${clientNameString}].Arg[${y},,]}
			| ex: clients[1,1] = Joe
			| ex: clients[1,2] = John
			| ex: clients[1,3] = Sue
			| ex: clients[1,4] = Sally
			| ex: clients[1,5] = ""
			| ex: clients[1,6] = ""
		/next y
		/deletevar clientNameString
		/deletevar nameCount
	/next x

	| at this point all clients, and toons on each client, are in arrays and accessible as shown above by reference [x][y], 
	| where x is the client and y is the toon on that client.

	| Now loop through each client and character, and load our buffProxies[] array.
	/declare buffProxies[${clientCount}] string outer NULL
	/for x 1 to ${clientCount}
		/for y 1 to ${maxToonsPerClient}
			| if our name is in this list, we are the buff proxy for this client. Record, and move to next x.
			/if (${clients[${x},${y}].Equal[${Me.Name}]}) {
				/varset buffProxies[${x}] ${clients[${x},${y}]}
				/goto :nextX
			}
		/next y
		| if we finish all names for this client and haven't found our own name, the buff proxy for this client is the first name on this client.
		/if (${buffProxies[${x}].Equal[NULL]}) {
			/varset buffProxies[${x}] ${clients[${x},1]}
		}
		:nextX
	/next x
		
/return ${buffProxies[]}
|----------------------------
Sub WriteMyBuffs
|----------------------------
	| This function reads all current buffs and songs on the player and writes them to files
	| in the \macros folder, alonside the MBE files. The file is updated real-time, so any other
	| functions wishing to know the buffs, debuffs, etc on that player can simply read the appropriate file
	| in.
	
	| Setup
	/varset strMyBuffFile !_BUFFS_${Me.Name}.ini
	/varset b 0

	| write my LONG buffs
	/for b 0 to 30
		/varset buffName ${NetBots[${Me}].Buff[${b}]}
		/if (${buffName.NotEqual[NULL]}) {
			/ini ${strMyBuffFile} "LONG" ${b} "${buffName}"
		}
	/next b
	
	| write my SHORT buffs
	/for b 0 to 30
		/varset buffName ${NetBots[${Me}].ShortBuff[${b}]}
		/if (${buffName.NotEqual[NULL]}) {
			/ini ${strMyBuffFile} "SHORT" ${b} "${buffName}"
		}
	/next b
	
/return
|----------------------------
Sub Event_BuffRequest(string buffAsker,string buffSpell,string buffTarget)
|----------------------------
	|This function responds to events to buff toons with requested buffs.
	|Format: /tell BUFFER BR SPELL on TARGET
	|IE: /tell Nyne BR Spirit of Wolf on me
	|Note that TARGET must exactly match a valid target label in BuildTargetArray

	|Vars
	/varset z 0

	|if target is 'me'
	/if (${buffTarget.Equal[me]}) {
		/varset buffTarget ${buffAsker}
	}

	|echo acknowledgement
	/echo Received BuffRequest to buff ${buffSpell} on ${buffTarget}
	/bct ${buffAsker} Buffing ${buffSpell} on ${buffTarget}

	|cancel autofollow
	/call StopFollow

	|Build TargetArray
	/call BuildTargetArray "${buffTarget}"
	/if (${Macro.Return} == 0) /return

	|check for events
	/doevents
	
	|Assign BuffSpellType (for now, all spells)
	/varset strBuffSpellType "Spell"

	|Begin buffing loop
	/for z 1 to ${intTargetCount}
		/call SmartCast "${buffSpell}" "${strBuffSpellType}" "${strTargetNameArray[${z}]}" "${intTargetIDArray[${z}]}" "${strTargetTypeArray[${z}]}"
	/next z
/return
|----------------------------
Sub CheckMaintenanceBuffs
|----------------------------
	|pre-requisite conditions failures
	/if (${Me.Moving} || ${boolFollowInProgress} || !${Me.Grouped} || ${Me.State.Equal[FEIGN]}) {
		/return
	}
	
	|If I'm Shaman and healing mode is on, skip this.
	/if (${Me.Class.ShortName.Equal[SHM]} && ${boolShamanHealMode}) {
		/return
	}
	
	|close book
	|/if (${Window[SpellBookWnd].Open}) /keypress Ctrl+b

	|monitors and recasts buffs identified as maintenance buffs in toon.ini
	/varset x 						0
	/varset y						0
	/varset z						0
	/varset strFullBuffSpellString	""
	/varset strFullMaintainOnString ""
	/varset strBuffTarget 			""
	/varset strMaintainWhen			""
	/varset strMaintainOnTarget		""
	/varset strPetMaster			""
	/varset strBuffCheckResult 		""
	/varset intLeftBracket 			0
	/varset intRightBracket 		0
	/varset intLengthOfBuffID		0
	/varset intBuffIDToLookFor		0
	/varset strBuffSpellType		""
	
	|cycle through maintenance buffs (supports 20 maintenance buffs)
	/for x 1 to 20
		|index and load valid buffs
		/if (${strBuff${x}.NotEqual[NULL]} && ${strBuff${x}.NotEqual[-]}) {
			/call IndexThisString "${strBuff${x}}" "3" "_"
			/varset strFullBuffSpellString ${strIndexPart[1]}
			/varset strFullMaintainOnString ${strIndexPart[3]}
			
			|Index strFullBuffSpellString
			/call IndexThisString "${strFullBuffSpellString}" "2" ":"
			/varset strBuffSpellAndID ${strIndexPart[1]}
			/varset strBuffSpellType ${strIndexPart[2]}
			
			|Separate BuffSpell from BuffSpellID
			/varset intLeftBracket ${strFullBuffSpellString.Find[(]}
			/varset intRightBracket ${strFullBuffSpellString.Find[)]}
			/varcalc intLengthOfBuffID (${intRightBracket}-${intLeftBracket})-1
			/varset strBuffSpell ${strFullBuffSpellString.Left[${Math.Calc[${intLeftBracket}-1]}]}
			/varset intBuffIDToLookFor ${strFullBuffSpellString.Mid[${Math.Calc[${intLeftBracket}+1]},${intLengthOfBuffID}]}
			
			|Index strFullMaintainOnString
			/call IndexThisString "${strFullMaintainOnString}" "2" ":"
			/varset strMaintainWhen ${strIndexPart[1]}
			/varset strMaintainOnTarget ${strIndexPart[2]}
	
			|Check whether MaintainWhen matches our current state
			/if (${strMaintainWhen.Equal[MC]} && ${Me.CombatState.Equal[COMBAT]}) {
				|Maintain Combat
			} else /if (${strMaintainWhen.Equal[MR]} && ${Me.CombatState.NotEqual[COMBAT]}) {
				|Maintain Rest
			} else /if (${strMaintainWhen.Equal[MA]}) {
				|Maintain Always
			} else {
				|Maintain Never - Do Nothing
				/goto :InvalidMaintainWhen
			}
		
			|Mana Check
			/if (${Me.CurrentMana} < ${Spell[${strBuffSpell}].Mana}) /goto :CheckMaintenanceBuffs_NextBuff
			
			|If I have memmed but it's not ready to cast, go to next buff
			/if (${Me.Gem[${strBuffSpell}]}>0 && !${Me.SpellReady[${strBuffSpell}]}) /goto :CheckMaintenanceBuffs_NextBuff
			
			|build targeting array 
			/call BuildTargetArray "${strMaintainOnTarget}"
			
			|build in a bit of delay to prevent trying to cast buffs too quickly and spell not being ready
			/delay 1
			
			|begin looping through targets for this buff
			/for y 1 to ${intTargetCount}
				|debugging
				|/echo Target ${y}: ${strTargetNameArray[${y}]}, ${intTargetIDArray[${y}]}, ${strTargetTypeArray[${y}]}
			
				|Does target have a valid ID, and is in zone?
				|PCs
				/if (${strTargetTypeArray[${y}].Equal[PC]}) {
					/if (${Spawn[${strTargetNameArray[${y}]}].ID} && ${NetBots[${strTargetNameArray[${y}]}].InZone}) {
						|Proceed
					} else {
						|Next target
						/goto :CheckMaintenanceBuffs_NextTarget
					}
				|Pets
				} else /if (${strTargetTypeArray[${y}].Equal[PET]}) {
					/if (${Spawn[${strTargetNameArray[${y}]}].ID} && ${NetBots[${Spawn[${strTargetNameArray[${y}]}].Master}].InZone}) {
						|Proceed
					} else {
						|Next target
						/goto :CheckMaintenanceBuffs_NextTarget				
					}
				|MERCs (skipping for now)
				} else /if (${strTargetTypeArray[${y}].Equal[Mercenary]}) {
					/goto :CheckMaintenanceBuffs_NextTarget
					|if in PoK, skip. Issues with buffing overtop of valid buffs here.
					/if (${Zone.ShortName.Equal[PoKnowledge]}) /goto :CheckMaintenanceBuffs_NextTarget
				}
				
				|Range Checks
				/call SpellRangeCheck "${strBuffSpell}" "${intTargetIDArray[${y}]}"
				|target out of range
				/if (${Macro.Return}==0) {
					|if timer has reached 0, notify and reset timer.
					|/if (${intSpellRetryArray[${intBuffIDToLookFor}]} <= 0) {
					|	/varset intSpellRetryArray[${intBuffIDToLookFor}] 10000
					|	/gsay ${strTargetNameArray[${y}]} needs ${strBuffSpell} but is out of range. Retrying in 10 seconds.
					|} else {
					|	|otherwise if timer is still running, do nothing
					|}
					|skip to next target
					/goto :CheckMaintenanceBuffs_NextTarget
				}
			
				|other event processing
				/doevents
				/if (${boolFollowInProgress} || ${boolBackOffRequest}) /return
			
				|check whether target still has this buff (search for ID not name, and don't include leading 0s)
				|PCs
				/if (${strTargetTypeArray[${y}].Equal[PC]}) {
					/if (${NetBots[${strTargetNameArray[${y}]}].Buff.Find[${intBuffIDToLookFor}]}) {
						|target still has buff, do nothing
					} else {
						|target no longer has buff
						/echo ${strBuffSpell} has worn off ${strTargetNameArray[${y}]}
						/call SmartCast "${strBuffSpell}" "${strBuffSpellType}" "${strTargetNameArray[${y}]}" "${intTargetIDArray[${y}]}" "${strTargetTypeArray[${y}]}"
					}
				|Pets
				} else /if (${strTargetTypeArray[${y}].Equal[Pet]}) {
					/varset strPetMaster ${Spawn[${strTargetNameArray[${y}]}].Master}
					/if (${NetBots[${strPetMaster}].PetBuff.Find[${intBuffIDToLookFor}]}) {
						|target still has buff, do nothing
					} else {
						|target no longer has buff, cast it
						/echo ${strBuffSpell} has worn off ${strTargetNameArray[${y}]}, recasting.
						/call SmartCast "${strBuffSpell}" "${strBuffSpellType}" "${strTargetNameArray[${y}]}" "${intTargetIDArray[${y}]}" "${strTargetTypeArray[${y}]}"
					}
				|Mercenaries
				} else /if (${strTargetTypeArray[${y}].Equal[Mercenary]}) {
					|/echo checking if merc still has buffs
					|target merc
					/echo 2
					/target ID ${intTargetIDArray[${y}]}
					|this delay is necessary to prevent invalid buff check results
					/delay 5
					|/echo targeting ${intTargetIDArray[${y}]}
					|confirm we have merc targeted
					/if (${Target.ID} != ${intTargetIDArray[${y}]}) {
						|couldn't target, get out of loop
						/echo error: couldn't target merc.
						/goto :CheckMaintenanceBuffs_NextTarget
					} else {
						/if (${Target.Type.Equal[Mercenary]}) {
							|merc targeted successfully
							|do a spot check for this buff on merc.
							/varset strBuffCheckResult ${Target.Buff[${strBuffSpell}]}
							|/echo strBuffCheckResult = ${strBuffCheckResult}
							|/echo I have ${Target} targeted and am checking buffs...
							|/echo current buff is ${strBuffSpell}
							/if (${strBuffCheckResult.Equal[${strBuffSpell}]}) {
								|merc still has buff
								|/echo ${Target} still has buff ${strBuffSpell}, moving on.
								/goto :CheckMaintenanceBuffs_NextTarget
							} else {
								|merc needs buff
								/echo ${strBuffSpell} has worn off ${strTargetNameArray[${y}]}, recasting.
								/call SmartCast "${strBuffSpell}" "${strBuffSpellType}" "${strTargetNameArray[${y}]}" "${intTargetIDArray[${y}]}" "${strTargetTypeArray[${y}]}"
							}
						}
					}
				}
			:CheckMaintenanceBuffs_NextTarget
			/next y
		:InvalidMaintainWhen
		}
	:CheckMaintenanceBuffs_NextBuff
	/next x
	:CheckMaintenanceBuffs_EndOfFunction
/return
|----------------------------
Sub Event_ToggleJunkBuffs(string caller,string toggle)
|----------------------------
	| Toggles on/off automatic junk buffing. When on, the toons involved will all maintain a certain junk buff at all times.

	| Confirm MBE membership
	/call MembershipCheck ${caller}
	/if (!${Macro.Return}) /return

	| set toggle
	/if (${toggle.Equal[starts]}) {
		/varset junkBuffToggle true
	} else {
		/varset junkBuffToggle false
	}

/return
|----------------------------
Sub DoJunkBuffs()
|----------------------------
	/if (${junkBuffToggle}) {
		| all toons
		/if (!${Me.Buff[Illusion: Dwarf].ID}) {
			/casting "Rose Colored Dwarven Keg"
		}
		| skul
		|/if (${Me.Name.Equal[Skul]}) {
		|	/casting "Apocryphal Sword of Pain"
		|}
		| disz
		|/if (${Me.Name.Equal[Disz]}) {
		|	/casting "Berserkers Ring"
		|}
		| alch
		|/if (${Me.Name.Equal[Alch]}) {
		|	|/casting "??"
		|}		
	}

/return
|----------------------------
Sub Event_DoBuffs
|----------------------------
	|vars
	/varset w						0
	/varset y						0
	/varset z						0
	/varset intBuffID				0
	/varset strBuffTarget 			""
	/varset strBuffSpellType		""
	/varset strMaintainWhen			""
	/varset strFullBuffSpellString	""
	/varset strFullBuffOnString		""
	/varset strFullMaintainOnString	""
	
	|stop follow
	/delay 15
	/call StopFollow
	
	|close any windows etc
	/keypress esc
	/keypress esc
	/keypress esc
	
	|begin cycling through buffs and index them
	/for y 1 to 20 (number of buffs to loop through)
	
		|index buff string, jump out of loop if no more buffs
		/if (${strBuff${y}.NotEqual[NULL]} && ${strBuff${y}.NotEqual[-]}) {
			/call IndexThisString "${strBuff${y}}" "3" "_"
			/varset strFullBuffSpellString ${strIndexPart[1]}
			/varset strFullBuffOnString ${strIndexPart[2]}
			/varset strFullMaintainOnString ${strIndexPart[3]}
			|/echo strFullBuffSpellString=${strIndexPart[1]}
			|/echo strFullBuffOnString=${strIndexPart[2]}
			|/echo strFullMaintainOnString=${strIndexPart[3]}
		} else {
			/goto :NextBuff
		}
		
		|check for events
		/doevents
	
		|Index strFullBuffSpellString
		/call IndexThisString "${strFullBuffSpellString}" "2" ":"
		/varset strBuffSpellAndID ${strIndexPart[1]}
		/varset strBuffSpellType ${strIndexPart[2]}
		|/echo strBuffSpellAndID=${strIndexPart[1]}
		|/echo strBuffSpellType=${strIndexPart[2]}
		
		|Break apart strBuffSpellAndID
		/varset intLeftBracket ${strBuffSpellAndID.Find[(]}
		/varset strBuffSpell ${strBuffSpellAndID.Left[${Math.Calc[${intLeftBracket}-1]}]}
		|/echo strBuffSpell=${strBuffSpell}
		
		|Trim down strFullBuffOnString to remove 'B:' characters from string
		/varset strBuffOnTarget ${strFullBuffOnString.Right[-2]}
		|/echo strBuffOnTarget=${strBuffOnTarget}
		
		|If strBuffOnTarget is NONE, skip to next buff
		/if (${strBuffOnTarget.Equal[NONE]}) /goto :NextBuff
		
		|check for events
		/doevents
	
		|build targeting array
		/call BuildTargetArray "${strBuffOnTarget}"
		
		|mem spell if needed
		/for w 1 to 10
			/if (${strBuffSpell.Equal[${Me.Gem[${w}]}]}) {
				/goto :BuffIsMemmed
			}
		/next w
		|If we reach this point, buff isn't memmed, mem it.
		/echo ${strBuffSpell} isn't memmed, memming.
		:StillMemmingBuffSpell
		/memspell 5 "${strBuffSpell}"
		/delay 5
		/if (!${Cast.Ready[${strBuffSpell}]}) /goto :StillMemmingBuffSpell
		:BuffIsMemmed
		
		|cast the buff
		/for z 1 to ${intTargetCount}
			/call SmartCast "${strBuffSpell}" "${strBuffSpellType}" "${strTargetNameArray[${z}]}" "${intTargetIDArray[${z}]}" "${strTargetTypeArray[${z}]}"
		/next z

	|next buff
	:NextBuff
	/delay 5
	/next y
	
	:FinishedBuffing
	
	|reset vars
	
	|Buffing complete
	/echo Buffing complete. Memming main spells
	/call MemSpells
	/echo All done, let's do this!
	/gsay Buffing complete
/return