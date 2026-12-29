
|----------------------------
Sub Event_AssistMe(string caller, string assistType, int assistID)
|----------------------------
	|confirm MBE membership
	/call MembershipCheck ${caller}
	/if (!${Macro.Return}) /return

	|confirm valid target type
	/if (${Spawn[${assistID}].Type.NotEqual[NPC]} && ${Spawn[${assistID}].Master.Type.NotEqual[NPC]}) {
		/echo Target not NPC. Skipping.
		/return
	}
	
	|If I'm the calling toon
	/if (${Me.Name.Equal[${caller}]}) {
		/echo Calling for ${assistType} assist
		/call PetAttack
		/return
	}

	|null check, if assist target is null, don't do anything
	/if (${assistID} == NULL) {
		/echo Null target, skipping.
		/return
	}

	|update outer var ${intAssistTargetID}
	/varset intAssistTargetID ${assistID}
	
	|Character specific actions
	|--------------------------

	|Sakred
	|...

	|Kandle
	/if (${Me.Name.Equal[Kandle]} && ${Me.Class.ShortName.Equal[BST]}) {

		|/say ^release all
		|/echo Doing TankAssist
		|/call DoTankAssist

		|pet assist
		/if (${assistType.Equal[pet]}) {
			/call PetAttack
		}

		|Standard assist
		/if (${assistType.Equal[full]}) {
			/call StopFollow
			/call PetAttack
			/call DoMeleeAssist
		}

		|buff check
		|/if (!${NetBots[Skul].Buff.Find[346]}) { /gsay WARNING: Master's Aura isn't active! }
	} else {
		/echo Assist was called but I don't have name|class combo setup in Assist.inc.
	}

	|Disz
	|** /if (${Me.Name.Equal[Disz]}) {
		|if feign death, do not get up.
		/if (${Me.State.Equal[FEIGN]}) { 
			/echo Assist was called while I was feigned.
			|/return
		}
		/call DoMeleeAssist
	}
	|Tone
	/if (${Me.Name.Equal[Tone]}) {
		/call DoTwist "Combat"
		/call DoMeleeAssist
	}
	|Alch
	/if (${Me.Name.Equal[Alch]}) {
		/call AcquireAssistTarget
		/call PetAttack

		|if we're in fight mode
		/if (${boolShamanFightMode}) {
			/call DoMeleeAssist
		} else {
			/face fast nolook
		}
	} **|

	:DoMeleeAssist_End
	
/return
|----------------------------
Sub DoMeleeAssist
|----------------------------
	/echo Doing Melee Assist

	|reset first in case this is being called while already assisting
	/melee reset

	|Targeting
	/call AcquireAssistTarget
	/delay 2
	/call AcquireAssistTarget
	
	|face
	/if (${Me.Underwater}) {
		/face fast
	} else {
		/face fast nolook
	}

	|stick override
	/echo Sticking ${strMeleeStickString}
	/stick ${strMeleeStickString}
	/delay 2
	/stick ${strMeleeStickString}
	
	|attack
	/attack on
	/delay 5
	/attack on
	
/return
|----------------------------
Sub DoTankAssist
|----------------------------
	|reset first in case this is being called while already assisting
	/melee reset

	|Targeting
	/call AcquireAssistTarget
	/delay 2
	/call AcquireAssistTarget
	
	|face
	/if (${Me.Underwater}) {
		/face fast
	} else {
		/face fast nolook
	}

	|stick override
	/echo Sticking ${strTankStickString}
	/stick ${strTankStickString}
	/delay 2
	/stick ${strTankStickString}
	
	|attack
	/attack on
	/delay 5
	/attack on
	
/return
|----------------------------
Sub Event_UpdateMeleeStick(string caller,string newStickString)
|----------------------------
	|announce the change
	/echo Adjusting melee stick to ${newStickString}
	
	|stop here if I'm the caller
	/if (${Me.Name.Equal[${caller}]}) {
		/return
	}
	
	|update our stick variable
	/varset strMeleeStickString ${newStickString}
	
	|implement new stick immediately if we're in combat
	/if (${Me.Combat}) {
		/stick ${strMeleeStickString}
		/delay 2
		/stick ${strMeleeStickString}			
	}
/return
|----------------------------
Sub DoSpellDamage
|----------------------------
	|ON flag set?
	/if (${boolDoSpellDamage}) {
	
		|setup assist
		/attack off
		/stick off
		/stick off
		/delay 2
		
		|target assist target
		/call AcquireAssistTarget
		/face fast nolook
		/delay 2
		/call AcquireAssistTarget
		/face fast nolook
		
		|if PC targeted, cancel
		/if (${Target.Type.Equal[PC]}) /return
		
		|begin casting, cancel if dies
		/if (${Target.Name.Find[corpse]} > 0 || ${Target.State.Equal[DEAD]} || ${Target.PctHPs} <= 0) {
			|target dead
			/echo target dead, stopping spell dps
			/call StopSpellDamage
		} else {
			|target alive, proceed if timer is up
			/if (${tmrRecastDelay1} == 0) {
				/face fast nolook
				/call SmartCast "${strDPSSpellName}" "Spell" "${Target}" "${Target.ID}" "NPC"
				
				|post cast processing
				/if (${Macro.Return.Equal[CAST_SUCCESS]}) {
					/bct ${strCallingToon} ${strDPSSpellName} on ${Target} [S]
				} else /if (${Macro.Return.Equal[CAST_RESIST]}) {
					/bct ${strCallingToon} ${strDPSSpellName} on ${Target} [R]
				}	
				
				|recast timer (whether successful or not)
				/varset tmrRecastDelay1 ${intDPSSpellDelay}s
			} else {
				|timer not up, continue waiting
			}
		}
	}
/return
|----------------------------
Sub Event_Backoff(string caller)
|----------------------------
	|confirm MBE membership
	/call MembershipCheck ${caller}
	/if (!${Macro.Return}) /return

	|Calling Toon
	/if (${Me.Name.Equal[${caller}]}) {
		/echo Backing everyone off
		/call PetBackOff
		/return
		
	|Anchor Toon
	} else /if (${Me.Name.Equal[${strAnchorToon}]}) {
		/echo Back off called but I'm anchor toon. Not moving.
		/call ClearAssistTarget
		/call PetBackOff
		/stick off

	|Bards
	} else /if (${Me.Class.ShortName.Equal[BRD]}) {
		/call ClearAssistTarget
		/call StopEverything
		/call ReturnToAnchor
		/call DoTwist "Rest"
		|/stance passive
		
	|All other toons
	} else {
		/call ClearAssistTarget
		/call StopEverything
		/call ReturnToAnchor
		|/stance passive
	}
	
/return
|----------------------------
Sub ClearAssistTarget
|----------------------------
	/varset intAssistTargetID 0
/return
|----------------------------
Sub AcquireAssistTarget
|----------------------------
	|Targeting
	/target ID ${intAssistTargetID}
	/target ID ${intAssistTargetID}
/return
|----------------------------
Sub StopSpellDamage
|----------------------------
	|stops spell dps
	/varset boolDoSpellDamage false
/return
|----------------------------
Sub Event_DoBurn
|----------------------------
	|Will cast the next available burn spell in the line
	/delay 10
	/echo burning
	
	|vars reset
	/varset x 				0
	/varset strBurnSpell 	""
	/varset strBurnType		""
	
	|cast next available burn spell (supports up to 20 burns)
		/for x 1 to 20
			|only process valid burns
			/if (${strBurn${x}.NotEqual[NULL]} && ${strBurn${x}.NotEqual[-]}) {
				|Indexing
				/call IndexThisString "${strBurn${x}}" "2" "_"
				/varset strBurnSpell ${strIndexPart[1]}
				/varset strBurnType ${strIndexPart[2]}
				|do spell/ability
				/call SimpleCast "${strBurnSpell}" "${strBurnType}"
				/if (${Macro.Return} == 1) /echo Burn: ${strBurnSpell}
			}
		/next x
	/return
|----------------------------
Sub StopEverything
|----------------------------
	|stops all actions
	/delay 1
	/call PetBackOff
	/call StopMelee
	/call StopSpellDamage
	/call StopCasting
	/stick off
	/varset boolFollowInProgress false
/return
|----------------------------
Sub StopMelee
|----------------------------
	|stops all melee
	/melee reset
/return
|----------------------------
Sub StunCasters
|----------------------------
	|In combat, Target is NPC, and they are casting
	/if (${Me.Combat} && ${Target.Type.Equal[NPC]} && ${Target.Casting}) {
	
	}
/return
|----------------------------
Sub Event_MezTarget(string theAsker,string theTargetName,string theTargetID)
|----------------------------
	|acknowledge request
	/bct ${theAsker} Mezzing (${theTargetName}) (${theTargetID})
	
	|cancel movement
	/call StopFollow
	
	|String indexing
	/call IndexThisString "${strMezSpellSingle}" "2" "_"
	/varset theSpellName ${strIndexPart[1]}
	/varset theSpellType ${strIndexPart[2]}
	
	|Targeting
	/delay 2
	/face fast ${theTargetName}
	/target ${theTargetName}
	/delay 2
	/face fast ${theTargetName}
	/target ${theTargetName}
	
	|Cast
	/call SmartCast "${theSpellName}" "${theSpellType}" "${theTargetName}" "${theTargetID}" "NPC"
	
	|Results
	/if (${Macro.Return.Equal[CAST_SUCCESS]}) {
		/bct ${theAsker} Mezzing (${theTargetName}) (${theTargetID}) -> [S]
	} else /if (${Macro.Return.Equal[CAST_RESIST]}) {
		/bct ${theAsker} Mezzing (${theTargetName}) (${theTargetID}) -> [R]
	}
/return
|----------------------------
Sub SlowTarget
|----------------------------
	|reset flag
	/varset boolRequestSlowTarget false
	
	|target has enough HP left to debuff
	/if (${Target.PctHPs} > 10) {
		|cast
		/call SmartCast "${strSlowSpellName}" "Spell" "${Target}" "${Target.ID}" "NPC"
			
		|post cast processing
		/if (${Macro.Return.Equal[CAST_SUCCESS]}) {
			/bct ${strCallingToon} ${strSlowSpellName} on ${Target} [S]
		} else /if (${Macro.Return.Equal[CAST_RESIST]}) {
			/bct ${strCallingToon} ${strSlowSpellName} on ${Target} [R]
		}
	|target dead or not enough HP left to debuff
	} else {
		/echo skipping slow, target low hp or dead
	}
/return
|----------------------------
Sub Event_Debuff(string strTheAsker,string strDebuffSize,string strDebuffTargetName,int intDebuffTargetID)
|----------------------------

	|If I'm not a caster, skip
	/if (!${Me.Class.CanCast}) { /return }
	
	|Only proceed if you actually have debuffs you use, loop through them.
	/varset d 1
	/for d 1 to 6
		/if (${str${strDebuffSize}Debuff${d}.NotEqual[NULL]} && ${str${strDebuffSize}Debuff${d}.NotEqual[-]}) {
			|valid debuff found, proceed
			/goto :DebuffTarget_IHaveDebuffs
		} else {
			|check next debuff
		}
	/next d
	/return
	
	|Valid debuffers only beyond this point
	:DebuffTarget_IHaveDebuffs
	
	|Messaging
	/echo Doing ${strDebuffSize} Debuff on ${strDebuffTargetName}(${intDebuffTargetID})
	
	|Acquire target if valid
	/if (${intDebuffTargetID}) {
		/target ID ${intDebuffTargetID}
		/target ID ${intDebuffTargetID}
		/face fast nolook
	} else {
		/echo No valid target, skipping.
		/return
	}

	|remove stick
	/stick off
	/stick off
	
	|vars
	/varset d 0
	
	|target has enough HP left to debuff
	/if (${Target.PctHPs} > 10) {
		|cycle through debuffs for this level (Short/Long)
		/varset d 1
		/for d 1 to 6
			|select debuff
			/if (${str${strDebuffSize}Debuff${d}.NotEqual[NULL]} && ${str${strDebuffSize}Debuff${d}.NotEqual[-]}) {
				|cast
				/face fast nolook
				/call SmartCast "${str${strDebuffSize}Debuff${d}}" "Spell" "${strDebuffTargetName}" "${intDebuffTargetID}" "NPC"
				|post cast processing
				/if (${Macro.Return.Equal[CAST_SUCCESS]}) {
					/bct ${strTheAsker} ${str${strDebuffSize}Debuff${d}} on ${strDebuffTargetName}${intDebuffTargetID} [S]
				} else /if (${Macro.Return.Equal[CAST_RESIST]}) {
					/bct ${strTheAsker} ${str${strDebuffSize}Debuff${d}} on ${strDebuffTargetName}${intDebuffTargetID} [R]
				}			
			}
		/next d
	|target dead or not enough HP left to debuff
	} else {
		/echo skipping debuff, target low hp or dead
	}
	
	:SkipDebuffTarget
/return
