
|----------------------------
Sub Event_ChatTrigger_Help(string theAsker)
|----------------------------
	|Only sudz responds
	/if (!${Me.Name.Equal[Sudz]}) /return
	
	|Chat Trigger: 'Help'
	/if (${Me.Name.Equal[Sudz]}) /tell ${theAsker} I can help with [buffs] or [ports], tell me which you're interested in.
/return
|----------------------------
Sub Event_ChatTrigger_Buffs(string theAsker)
|----------------------------
	|Only sudz responds
	/if (!${Me.Name.Equal[Sudz]}) /return
	
	|Chat Trigger: 'Buffs'
	/tell ${theAsker} Whisper [buff me] and I'll buff you and your group with Pack Spirit (movement speed), Legacy of Daggerspurs (Damage Shield), Talisman of the Faithful (hp regen), and Shieldstone Blessing (big druid hp buff). These buffs won't hit low level toons. I'll try casting 5 times. If you're out of range or I can't find you, you'll have to ask me again.
/return
|----------------------------
Sub Event_ChatTrigger_BuffMe(string theAsker)
|----------------------------
	|Only sudz responds
	/if (!${Me.Name.Equal[Sudz]}) /return
	
	|Chat Trigger: 'Buff Me'
	|Buffs have been requested, cast on requester
	/r Alright, buffs incoming. Sit tight! I'll let you know when it's done...
	/delay 10
	/target ${theAsker}
	/target ${theAsker}
	/delay 10
	
	|cast buffs, always wait for them to be ready first
	|Pack Spirit
	:Event_ChatTrigger_BuffMe_Wait_PackSpirit
	/if (${Cast.Ready[Pack Spirit]}) {
		/tell ${theAsker} First up, Pack Spirit to help you move swiftly.
		/casting "Pack Spirit" -maxtries|5
	} else {
		/goto :Event_ChatTrigger_BuffMe_Wait_PackSpirit
	}
	
	|Legacy of Daggerspurs
	:Event_ChatTrigger_BuffMe_Wait_LegacyofDaggerspurs
	/if (${Cast.Ready[Legacy of Daggerspurs]}) {
		/tell ${theAsker} Second, Legacy of Daggerspurs to deal damage to those who would harm you.
		/casting "Legacy of Daggerspurs" -maxtries|5
	} else {
		/goto :Event_ChatTrigger_BuffMe_Wait_LegacyofDaggerspurs
	}

	|Talisman of the Faithful
	:Event_ChatTrigger_BuffMe_Wait_TalismanoftheFaithful
	/if (${Cast.Ready[Talisman of the Faithful]}) {
		/tell ${theAsker} Thirdly, some Talisman of the Faithful to heal your wounds.
		/casting "Talisman of the Faithful" -maxtries|5
	} else {
		/goto :Event_ChatTrigger_BuffMe_Wait_TalismanoftheFaithful
	}

	|Shieldstone Blessing
	:Event_ChatTrigger_BuffMe_Wait_ShieldstoneBlessing
	/if (${Cast.Ready[Shieldstone Blessing]}) {
		/tell ${theAsker} And finally, some Shieldstone Blessing to raise your hitpoints.
		/casting "Shieldstone Blessing" -maxtries|5
	} else {
		/goto :Event_ChatTrigger_BuffMe_Wait_ShieldstoneBlessing
	}	
	
	|completion message
	:Event_ChatTrigger_BuffMe_Wait_Completion
	/if (${Cast.Ready}) {
		/tell ${theAsker} Alright, that's the last one! Good luck!
	} else {
		/goto :Event_ChatTrigger_BuffMe_Wait_Completion
	}
/return
|----------------------------
Sub Event_ChatTrigger_Ports(string theAsker)
|----------------------------
	|Only sudz responds
	/if (!${Me.Name.Equal[Sudz]}) /return
	
	|Chat Trigger: 'Ports'
	/tell ${theAsker} In need of a port eh? I can port you one at a time (no group ports, sorry) to any of the following locations. Whisper 'port me (XXXX)' and replace XXXX with the zone name listed below. Spell it exactly like it's written below with correct punctuation, and it must be in brackets like (this) or I won't understand! Please wait until I've ported you before asking on another character!
	/delay 5
	/tell ${theAsker} ===================================
	/delay 5
	/tell ${theAsker} Blightfire Moors, Nexus, Toxxulia, Butcherblock, Iceclad, Karana, Commonlands, Surefall Glade, Stonebrunt, Grimling, Feerrott, Steamfont, Combines, Ro, Twilight, Great Divide, Wakening Lands, Cobalt Scar, Misty
	/delay 5
	/tell ${theAsker} Knowledge, Lavastorm, Undershore, Arcstone, Natimbi, Dawnshroud, Barindu, Bloodfields, The Steppes, Buried Sea, Slaughter, Direwind, Loping Plains, Plane of Time, Brell's Rest, the Grounds, Beasts' Domain
	/delay 5
	/tell ${theAsker} Pillars of Alra, Shard's Landing, West Karana, Lceanium, Tempest Temple, Skyfire.
	/return
|----------------------------
Sub Event_ChatTrigger_PortMe(string theAsker, string theLocation)
|----------------------------
	|Only sudz responds
	/if (!${Me.Name.Equal[Sudz]}) /return
	
	|Chat Trigger: 'Port Me XXXX'
	
	|Was a valid spell or location chosen?
	/if (!${Spell[Zephyr: ${theLocation}].ID}) {
		|invalid or mistyped spell
		/tell ${theAsker} I didn't understand that. Check your spelling or punctuation maybe? Sorry...
		/return
	} else {
		|matches one of my ports, save the spell name
		/varset theSpellName "Zephyr: ${theLocation}"
	}
	
	|valid spell, memorize it
	/tell ${theAsker} Alright, got it. Give me a second while I memorize ${theSpellName}.
	/memorize ${theSpellName} 1
	
	:Event_ChatTrigger_PortMe_WaitingForMemorize
	/delay 15
	
	|is spell memorized?
	/if (!${Cast.Ready[1]}) {
		/goto :Event_ChatTrigger_PortMe_WaitingForMemorize
	}
	
	|Target the asker, save the ID and get ready to cast
	/target ${theAsker}
	/delay 3
	/target ${theAsker}
	/varset theAskerID ${Spawn[${theAsker}].ID}
	
	|Spell memorized and ready, notify the Asker and cast it!
	/tell ${theAsker} Alright we're ready to go, casting ${theSpellName} on you now! Hang on!
	/casting ${theSpellName} -maxtries|5 -targetid|${theAskerID}
/return
|----------------------------
Sub MembershipCheck(string caller)
|----------------------------
	| Checks whether the caller and this toon, are valid MBE members as defined up top in the definition area.
	/declare callerValid bool local false
	/declare meValid bool local false

	| loop through MBE members
	/for y 1 to ${validMBEMembers.Size} {
		| validate caller
		/if (${validMBEMembers[${y}].Equal[${caller}]}) {
			/varset callerValid true
		}
		| validate receiver
		/if (${validMBEMembers[${y}].Equal[${Me.Name}]}) {
			/varset meValid true
		}		
	/next y

	| return results
	/if (${callerValid} && ${meValid}) {
		/return true
	} else {
		/return false
	}

/return
|----------------------------
Sub ManageInventory(string action,string itemName)
|----------------------------
	| Inventory Manager utilities
	/delay 5

	| [find]
	| Returns the InvSlot number holding the item if found. Returns false otherwise.
	/if (${action.Equal[find]}) {
		/declare itemFoundInInvSlot int local null
		/varset itemFoundInInvSlot ${FindItem[${itemName}].InvSlot}
		/if (${itemFoundInInvSlot} && ${itemFoundInInvSlot} >= 0) {
			/return ${itemFoundInInvSlot}
		} else {
			/return false
		}
	}

	| [destroyall]
	| Destroys all instances of a particular item, from your inventory
	|/itemnotify ${FindItem[${itemName}].InvSlot[${invSlot}]} leftmouseup
	|/delay 5
	|/destroy

/return
|----------------------------
Sub AFKMobFarm
|----------------------------
	| Declare targets
	/declare targetList[3] string local ""
	/varset targetList[1] Boogoog
	/varset targetList[2] Joojooga
	/varset targetList[3] A Berserk Brute
	
	| Check for targets (for loop must match number of target elements)
	/declare attackInProgress bool local false
	/declare validTargetFound bool local false
	/varset x 0
	/for x 1 to 3
		/if (!${attackInProgress}) {
			/targ ${strTargets[${x}]}
			/delay 40
			| valid target found
			/if (${Me.Target.ID}) {
				/varset validTargetFound true
				/varset attackInProgress true
				/echo ${targetList[${x}]} targeted at ${Time}. Engaging.
				/stick 15 moveback
				/delay 15
				/stick 15 moveback
				/attack on
				/delay 15
				/attack on
			}
		}
	/next x

	| to add, range checks in case we can't hit mob
	| finish building out the sections below.


	| Target was found and engaged
	/if (${attackInProgress}) {
		:WaitForTargetToDie
		/delay 20
		/if (${Target.ID}) {
			/goto :WaitForTargetToDie
		} else {
			/varset attackInProgress false
		}
	}

	| No valid target found
	|/return

	| Loot only the item we want
	/nomodkey /shift /itemnotify loot${slot} leftmouseup
	/delay 30
	/autoinventory
	/delay 15
	/keypress esc

	| head back to laef and reset
	/targ laef
	/delay 15
	/stick snaproll
	/delay 15
	/keypress esc

/return
|----------------------------
Sub Event_DoLesson
|----------------------------
	|Activates 'Lesson of the Devoted'
	/alt act 481
/return
|----------------------------
Sub ResetMercs
	|/stance aggressive
	|/stance balanced
/return
|----------------------------
Sub CheckAxes
|----------------------------
	| Handles zerker axe counts and resummoning
	| x to hold axe count
	/varset x 0
	
	| If I'm in a good state
	/if  (!${boolFollowInProgress} && !${Me.Moving} && ${Me.CombatState.NotEqual[COMBAT]}) {
		| If I'm low on axes, resummon
		/if (${FindItemCount[${strAxeType}]} < 180) {
			/echo Summoning stack of ${strAxeType}
			/doability ${strAxeType}
			/delay 35
			/autoinventory
		}
	}
/return
|----------------------------
Sub Event_DoAuras
|----------------------------
	/delay 5
	
	|do I have an aura?
	/if (${strAura1.NotEqual[NULL]} && ${strAura1.NotEqual[-]}) {
		|Yes, parse aura string.
		/call IndexThisString "${strAura1}" "2" "_"
		/varset theSpellName ${strIndexPart[1]}
		/varset theSpellType ${strIndexPart[2]}
		|message and cast
		/gsay Activating Aura: ${theSpellName}
		/call SmartCast "${theSpellName}" "${theSpellType}" "${Me}" "${Me.ID}" "PC"
	} else {
		|message and end
		/gsay No Aura
	}
/return
|----------------------------
Sub DoShrink
|----------------------------
	|Shrinks everyone and pets
	/varset boolShrinkRequest false
	/call StopFollow
	/varset x 0
	
	|** |Shaman does the PC shrinking
	/if (${Me.Name.Equal[Alka]}) {
		/echo Shrinking group
		/memspell 8 "Shrink"
		/call WaitForMemToFinish
		/for x 0 to ${Group.Members}
			/call SmartCast "Shrink" "Spell" "${Group.Member[${x}].Name}" "${Group.Member[${x}].ID}" "PC" 
		/next x
		/call SmartCast "Shrink" "Spell" "${Me.Name}" "${Me.ID}" "Pet"
		/call SmartCast "Shrink" "Spell" "${Me.Name}" "${Me.ID}" "Pet"
		/memspell 8 "${strMyPetSpell}"
		/call WaitForMemToFinish
		/bct ${strCallingToon} Shrinking Complete
	} **|
	
	|Pet shrinking
	/if (${Me.Name.Equal[None]} || ${Me.Name.Equal[Suhm]}) {
		/echo Shrinking pet
		/memspell 8 "Tiny Companion"
		/call WaitForMemToFinish
		/call SmartCast "Tiny Companion" "Spell" "${Me.Name}" "${Me.ID}" "Pet"
		/call SmartCast "Tiny Companion" "Spell" "${Me.Name}" "${Me.ID}" "Pet"
		/memspell 8 "${strMyPetSpell}"
		/call WaitForMemToFinish
		/bct ${strCallingToon} Shrinking Complete
	}
/return
|----------------------------
Sub DoCannibalize
|----------------------------
|Canni checks
/if (${tmrCanniTimer} <= 0) {
	/if (!${boolFollowInProgress} && !${Me.Casting.ID} && !${Me.Moving}) {
		/if (${Me.CombatState.Equal[COMBAT]}) {
			/if (${Me.PctMana} < 70 && ${Me.PctHPs} > 70) {
				/call SmartCast "Cannibalize II" "Spell" "${Me.Name}" "${Me.ID}" "PC"
				/varset tmrCanniTimer 5s
			}
		}
	}
}
|If I move, reset timer.
/if (${Me.Moving}) /varset tmrCanniTimer 5s
/return
|----------------------------
Sub DoSelfGrowl
|----------------------------
	/if (!${NetBots[${Me}].Buff.Find[30332]} && ${Me.PctMana} > 5 && ${Me.Pet.ID} != NULL) {
		/call SmartCast "Growl of the Lion" "Spell" "${Me}" "${Me.ID}" "PC"
	}
/return
|----------------------------
Sub GearCheck
|----------------------------
	|ensures specific gear that has a habit of being unequipped is re-equipped appropriately
	/if (${Me.Name.Equal[Skul]}) {
		/if (${Me.Combat}) {
			/exchange "Trinket of the Burgerz" "Charm"
		}
	}
/return
|----------------------------
Sub DoYaulp
|----------------------------
	|if out of combat
	/if (!${Me.Combat} && ${Me.PctMana} < 98 && ${Me.State.NotEqual[MOUNT]}) {
		|do spell/ability if ready
		/if (${Cast.Ready[${strMyYaulp}]}) {
			/casting "${strMyYaulp}"
		}
	}
/return
|----------------------------
Sub DoCuring
|----------------------------
	|curing loop
	
/return
|----------------------------
Sub Event_ShieldBashSwap()
|----------------------------
/declare myShield string local ""
/varset myShield ${Me.Inventory[14]}
	/if (${myShield.Equal[NULL]}) {
		/bandolier activate 1H
		/doability "Bash"
		/bandolier activate 2H
	} else {
		/doability "Bash"
	}
/return