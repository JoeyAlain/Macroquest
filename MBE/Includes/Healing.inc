
|----------------------------
Sub DoHealing
|----------------------------
	|skip if not safe to heal
	/if (${boolFollowInProgress}) /return
	
	|if shaman, is healmode on?
	/if (${Me.Class.ShortName.Equal[SHM]}) {
		/if (${boolShamanHealMode}) {
			|proceed
		} else {
			/return
		}
	}
	
	|Reset vars
	/varset intBotPtr 					1
	/varset intLowestHP 				100
	/varset intLowestID 				0
	/varset strLowestName 				""
	/varset strLowestType				""
	/varset intNumBots 					${Group}
	/varset strChosenHealName 			""
	/varset intChosenHealNum 			0
	/varset intChosenHealTrigger 		0
	/varset strChosenHealType 			""
	/varset intChosenHealID 			0
	/varset boolValidHealFound 			false
	/varset intGroupTotalHP 			0
	/varset intGroupAverageHP			0
	/varset strHealName					""
	/varset strHealType					""
	/varset intHealTrigger				0
	/varset strValidHealTargets			""
	/varset x 							0
	/varset y 							0
	/varset strThisTargetName			""
	/varset strPetMaster				""
	
	|cycle through all group members and pets
	/for intBotPtr 0 to ${intNumBots}
		|update group total health (skipped for now)
		|/varset intGroupTotalHP ${Math.Calc[${intGroupTotalHP} + ${Group.Member[${intGrpPtr}].PctHPs}]}
		|load working var to cut down on long vars
		/varset strThisTargetName ${Group.Member[${intBotPtr}]}
		|is this bot close and not dead?
		/if (${Group.Member[${intBotPtr}].Distance} <= 100 && ${Group.Member[${intBotPtr}].State.NotEqual[DEAD]}) {
			|is this bot's HP lower than our lowest so far?
			/if (${Group.Member[${intBotPtr}].PctHPs} < ${intLowestHP}) {
				|yes, save new lowest values
				/varset intLowestHP ${Group.Member[${intBotPtr}].PctHPs}
				/varset intLowestID ${Group.Member[${intBotPtr}].ID}
				/varset strLowestName ${strThisTargetName}
				/varset strLowestType ${Group.Member[${intBotPtr}].Type}
			}
			|If this bot has a pet, index pet as well
			/if (${Group.Member[${intBotPtr}].Pet.ID}) {
				/if (${Group.Member[${intBotPtr}].Pet.PctHPs} < ${intLowestHP}) {
					/varset intLowestHP ${Group.Member[${intBotPtr}].Pet.PctHPs}
					/varset intLowestID ${Group.Member[${intBotPtr}].Pet.ID}
					/varset strLowestName ${Group.Member[${intBotPtr}].Pet.Name}
					/varset strLowestType ${Group.Member[${intBotPtr}].Pet.Type}
				}
			}
		}
	/next intBotPtr

	|check for events
	/doevents
	
	|if the lowest is at 100%, or everyone is at, 100%, skip rest
	/if (${intLowestHP} == 100) {
		/return
	}
	
	|Group Heal check. If the lowest is above our danger threshhold (hard coded) and
	|the group average health is below group heal trigger, then cast group heal instead
	|--not built yet.--
	
	|lowest HP calculated now determine which spell to use based on HP (supports 10 heal spells)
	/for x 0 to 10
		|Index valid non-empty heal strings
		/if (${strHeal${x}.NotEqual[NULL]} && ${strHeal${x}.NotEqual[-]}) {
			/call IndexThisString "${strHeal${x}}" "4" "_"
			/varset strHealName ${strIndexPart[1]}
			/varset strHealType ${strIndexPart[2]}
			/varset intHealTrigger ${strIndexPart[3]}
			/varset strValidHealTargets ${strIndexPart[4]}
		} else {
			/goto :NextHeal
		}
		|is this heal valid for our target?
		/call BuildTargetArray "${strValidHealTargets}"
		/for y 1 to ${intTargetCount}
			/if (${intLowestID}==${intTargetIDArray[${y}]}) {
				|this heal is valid for our target, jump out of loop and proceed
				/goto :HealIsValidForTarget
			}
		/next y
		
		|If we reach this point, Heal is NOT valid
		/goto :NotValidHeal
		
		|If we reach this point, Heal IS valid
		:HealIsValidForTarget
		
		|compare heal trigger to our lowest HP value
		/if (${intLowestHP} <= ${intHealTrigger}) {
			|compare this heal trigger with our previously chosen heal trigger
			/if (${boolValidHealFound}) {
				/if (${intHealTrigger} < ${intChosenHealTrigger}) {
					|set this as the new best heal
				} else {
					/goto :NotBestHeal
				}
			}
			|Save heal
			/varset strChosenHealName ${strHealName}
			/varset intChosenHealID ${Spell[${strChosenHealName}].ID}
			/varset intChosenHealTrigger ${intHealTrigger}
			/varset strChosenHealType ${strHealType}
			/varset boolValidHealFound true
			:NotBestHeal
			:NotValidHeal
		}
		:NextHeal
	/next x
	
	|check for events
	/doevents
	
	|skip if we don't have the mana to cast this spell
	/if (${Me.CurrentMana} < ${Spell[${strChosenHealName}].Mana}) {
		/echo not enough mana to cast ${strChosenHealName}
		/return
	}
	|no heal chosen, IE: lowest health PC isn't low enough to warrant a heal
	/if (!${boolValidHealFound}) {
		/return
	}
	|Heal over time check - if chosen heal is duration heal, don't recast if it's still ticking on them
	/if (${strChosenHealType.Equal[HoT]}) {
		|does target currently have this buff?
		|PCs
		/if (${strLowestType.Equal[PC]}) {
			/if (${NetBots[${strLowestName}].ShortBuff.Find[${intChosenHealID}]}) {
				|Target has the heal over time we're about to cast, skip for now
			} else {
				|Target doesn't currently have heal over time on them, proceed
				/echo ${strLowestName}'s HP below ${intChosenHealTrigger}, casting ${strChosenHealName}
				/face fast nolook
				/call SmartCast "${strChosenHealName}" "Heal" "${strLowestName}" "${intLowestID}" ${strLowestType}
			}
		|Pets
		} else /if (${strLowestType.Equal[Pet]}) {
			/varset strPetMaster ${Spawn[${strLowestName}].Master}
			/if (${NetBots[${strPetMaster}].PetBuff.Find[${intChosenHealID}]}) {
				|Pet has the heal over time we're about to cast, skip for now
			} else {
				|Pet doesn't currently have heal over time on them, proceed
				/echo ${strLowestName}'s HP below ${intChosenHealTrigger}, casting ${strChosenHealName}
				/face fast nolook
				/call SmartCast "${strChosenHealName}" "Heal" "${strLowestName}" "${intLowestID}" "${strLowestType}"
			}			
		}	
	|If heal is direct heal, proceed regardless
	} else /if (${strChosenHealType.Equal[Direct]}) {
		/echo ${strLowestName}'s HP below ${intChosenHealTrigger}, casting ${strChosenHealName}
		/face fast nolook
		/call SmartCast "${strChosenHealName}" "Heal" "${strLowestName}" "${intLowestID}" "${strLowestType}"
	|If heal is item
	} else /if (${strChosenHealType.Equal[HealItem]} && ${Cast.Ready[${strChosenHealName}]}) {
		/echo ${strLowestName}'s HP below ${intChosenHealTrigger}, using item [${strChosenHealName}]
		/face fast nolook
		/call SmartCast "${strChosenHealName}" "HealItem" "${strLowestName}" "${intLowestID}" "${strLowestType}"		
	}
	|healing complete
/return
|----------------------------
Sub CheckPetHeal
|----------------------------
	|heals pet using pet heal spell if HP are below trigger
	|only proceed if I have pet
	/if (${Me.Pet.ID}) {
		|Indexing
		/call IndexThisString "${strPetHeal}" "2" "_"
		/varset strPetHealSpell ${strIndexPart[1]}
		/varset intPetHealTrigger ${strIndexPart[2]}
		|proceed if pet needs healing
		/if (${Me.Pet.PctHPs} <= ${intPetHealTrigger}) {
			/call SmartCast "${strPetHealSpell}" "Spell" "${Me.Name}" "${Me.ID}" "Pet"
		}
	}
/return
|----------------------------
Sub AFKHealUs
|----------------------------
	/targ Disz
	/delay 15
	/if (${Target.PctHPs} < 80) {
		/casting Healing"
	}
	/delay 40

	/targ Laef
	/delay 15
	/if (${Target.PctHPs} < 80) {
		/casting Healing"
	}
	/delay 40
	
	/if (${Me.Standing}) /sit

/return