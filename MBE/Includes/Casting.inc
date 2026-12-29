
|----------------------------
Sub SimpleCast(string strSimpleSpell,string strSimpleSpellType)
|----------------------------
	|Simple version of SmartCast. Does nothing more than evaluate spell/ability type and 
	|cast using appropriate command if ready
	
	|post cast delay
	/delay 5
	
	|Alternate Abilities
	/if (${strSimpleSpellType.Equal[AltAbility]} && ${Me.AltAbilityReady[${strSimpleSpell}]}) {
		/delay 5
		/aa act "${strSimpleSpell}"
		/return 1
	|Combat Abilities
	} else /if (${strSimpleSpellType.Equal[CombatAbility]} && ${Me.CombatAbilityReady[${strSimpleSpell}]}) {
		/delay 5
		/doability "${strSimpleSpell}"
		/return 1
	|Items - just attempt to cast regardless.
	} else /if (${strSimpleSpellType.Equal[Item]} && ${Cast.Ready[${strSimpleSpell}]}) {
		/delay 10
		/casting "${strSimpleSpell}" 
		/return 1
	} else /if (${strSimpleSpellType.Equal[Spell]} && ${Cast.Ready[${strSimpleSpell}]}) {
		/delay 10
		/casting "${strSimpleSpell}"
		/return 1
	}
	
	|post cast delay for safety
	/delay 10
	
/return
|----------------------------
Sub SmartCast(string strSmartSpell,string strSmartSpellType,string strSmartTarget,int intSmartTargetID,string strSmartTargetType)
|----------------------------
	|This sub routine casts, waits and retries depending on Cast.Result, and gives information regarding cast results
	|This is intended for spells with cast times. For AltAbilities, Combat Abilities and other instant use items, use
	|SimpleCast instead.
	
	|Targeting
	/target clear
	/delay 5
	/target ID ${intSmartTargetID}
	/target ID ${intSmartTargetID}
	/delay 3
	
	|Valid target check
	/if (${Target.ID}==NULL || ${Target.ID}==0) {
		/echo Can't find target [${strSmartTarget} ${strSmartTargetType}]. Skipping.
		/return
	|Target type matching check
	} else /if (!${strSmartTargetType.Equal[${Target.Type}]}) {
		/echo My target type doesn't match expected type. Skipping.
		/return
	}

	|is casting available? (IE: we're not stuck/hung up?)
	|try casting
	:SmartCast_WaitForSpell
	:SmartCast_RepeatSmartCast
	:SmartCast_SpellMem
	
	|other event processing
	/doevents
	/if (${boolFollowInProgress} || ${Me.Moving} || !${Me.Grouped}) /return
	
	|Regular/Healing Spells	
	/if (${strSmartSpellType.Equal[Spell]} || ${strSmartSpellType.Equal[Heal]}) {
		|mem check
		/call SpellMemCheck "${strSmartSpell}"
		|is spell ready to cast?
		/if (${Cast.Ready[${strSmartSpell}]}) {
			|spell is ready to cast
			/delay 15
			|last minute cancel check
			/if (${boolFollowInProgress} || ${boolBackOffRequest}) /goto :SmartCast_EndOfCasting
			/echo casting(1) "${strSmartSpell}" on ${Target}
			/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
		} else {
			|spell not ready to cast
			/echo ${strSmartSpell} not ready to cast
			|what is recast time of this spell? Not using this portion right now as I believe
			|I can make due without cast time. We'll simply try a few times and give up if we can't cast.
			|/varset tmrBuffRecastTimeActual ${Math.Calc[${Spell[${strSmartSpell}].RecastTime}]}
			|if spell has a long recast time, greater than 10 seconds, set to 10 seconds.
			|/if (${tmrBuffRecastTimeActual} > 10000) /varset tmrBuffRecastTimeActual 10000
			
			|spell reattempt #2
			/delay 15
			/if (${Cast.Ready[${strSmartSpell}]}) {
				/echo casting(2) "${strSmartSpell}" on ${Target}
				/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
			}
			
			|spell reattempt #3
			/delay 15
			/if (${Cast.Ready[${strSmartSpell}]}) {
				/echo casting(3) "${strSmartSpell}" on ${Target}
				/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
			}
			
			|spell reattempt #4
			/delay 15
			/if (${Cast.Ready[${strSmartSpell}]}) {
				/echo casting(4) "${strSmartSpell}" on ${Target}
				/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
			}
			
			|spell reattempt #5
			/delay 15
			/if (${Cast.Ready[${strSmartSpell}]}) {
				/echo casting(5) "${strSmartSpell}" on ${Target}
				/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
			}
			
			|spell reattempt #6
			/delay 15
			/if (${Cast.Ready[${strSmartSpell}]}) {
				/echo casting(6) "${strSmartSpell}" on ${Target}
				/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
			}
			
		}
	|Alternate Abilities
	} else /if (${strSmartSpellType.Equal[AltAbility]} && ${Me.AltAbilityReady[${strSmartSpell}]}) {
		/delay 5
		|last minute cancel check
		/if (${boolFollowInProgress} || ${boolBackOffRequest}) /goto :SmartCast_EndOfCasting
		/echo using AltAbility [${strSmartSpell}] on ${Target}
		/aa act ${AltAbility[${strSmartSpell}].ID}
		/goto :SmartCast_EndOfCasting
	|Combat Abilities
	} else /if (${strSmartSpellType.Equal[CombatAbility]} && ${Me.CombatAbilityReady[${strSmartSpell}]}) {
		/delay 5
		|last minute cancel check
		/if (${boolFollowInProgress} || ${boolBackOffRequest}) /goto :SmartCast_EndOfCasting
		/echo using CombatAbility [${strSmartSpell}] on ${Target}
		/doability "${strSmartSpell}"
		/goto :SmartCast_EndOfCasting
	|Items
	} else /if (${strSmartSpellType.Equal[Item]} && ${Cast.Ready[${strSmartSpell}]}) {
		/delay 10
		|last minute cancel check
		/if (${boolFollowInProgress} || ${boolBackOffRequest}) /goto :SmartCast_EndOfCasting
		/echo using Item [${strSmartSpell}] on ${Target}
		/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
	|HealItem
	} else /if (${strSmartSpellType.Equal[HealItem]} && ${Cast.Ready[${strSmartSpell}]}) {
		/delay 10
		|last minute cancel check
		/if (${boolFollowInProgress} || ${boolBackOffRequest}) /goto :SmartCast_EndOfCasting
		/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
	} else {
		:SmartCast_SpellNotReady
		|/echo spell wasn't ready or invalid type.
	}
	
	|check for events
	/doevents
	
	|Safety delay after casting
	/delay 10
	
	|if it's a spell with a cast time, set timer to track cast progress
	/varset tmrCasting ${Math.Calc[${Spell[${strSmartSpell}].MyCastTime} / 1000]}

	|Since Cast.Result only updates once the spell finishes or fails, we can't rely on that to
	|tell us when we're done casting. And since Cast.Status waits well beyond the global cooldown
	|to update, we can't use that either. So we'll use Me.Casting.ID which is NULL immediately when
	|you stop/finish casting. We can use this to determine when we've finished/ended/failed.
	:SmartCast_WaitForSmartCast
	/if (${Me.Casting.ID}) {
		|we've begun casting...
		|while waiting for spell to complete, check spell type
		|If heal, ensure target didn't already receive a heal
		/if (${strSmartSpellType.Equal[Heal]}) {
			/if (${Target.PctHPs} > ${intChosenHealTrigger}) {
				/echo ${Target} received heal, attempting to cancel.
				/interrupt
				/interrupt
				/interrupt
				/goto :SmartCast_TargetAlreadyHealed
			}
		}
		
		|While casting, also do another range check
		|range check for items
		/if (${strSmartSpellType.Equal[HealItem]} && ${strSmartSpell.Equal[Rabbit of Superior Healing]}) {
			/call SpellRangeCheck "Superior Healing" "${intSmartTargetID}"
		|range check for everything else
		} else {
			/call SpellRangeCheck "${strSmartSpell}" "${intSmartTargetID}"
		}
		/if (${Macro.Return}==0) {
			|Target no longer in range, get out of casting entirely.
			/stopcast
			/stopcast
			/gsay ${strSmartTarget} moved out of range for ${strSmartSpell}
			/return
		}
		
		|At this point we're still casting, they haven't received a heal already and haven't moved out of range
		|just keep waiting...
		/goto :SmartCast_WaitForSmartCast
	} else /if (!${Me.Casting.ID}) {
		|Finished/Failed casting or had book open, delay 1.5s to let Cast.Result update then proceed. If we move too fast to check Cast.Result
		|it won't be updated and will still reflect the Result of the spell we cast last time.
		/delay 10
		|check if spell book open
		/if (${Window[SpellBookWnd]}) {
			/goto :SmartCast_SpellMem
		}
		/echo casting finished
	}
	
	|Cast.Result checking
	/if (${Cast.Result.Equal[CAST_DISTRACTED]}) {
		/echo casting distracted, restarting.
		/goto :SmartCast_RepeatSmartCast
	}
	/if (${Cast.Result.Equal[CAST_FIZZLE]}) {
		/echo casting fizzled, restarting.
		/goto :SmartCast_RepeatSmartCast
	}
	/if (${Cast.Result.Equal[CAST_INTERRUPTED]}) {
		/echo casting interrupted, restarting.
		/goto :SmartCast_RepeatSmartCast
	}
	/if (${Cast.Result.Equal[CAST_INVISIBLE]}) {
		/echo I am/was invisible.
	}
	/if (${Cast.Result.Equal[CAST_NOTARGET]}) {
		/echo I lost my target.
	}
	/if (${Cast.Result.Equal[CAST_NOTREADY]}) {
		/echo Cast not ready.
	}
	/if (${Cast.Result.Equal[CAST_OUTOFMANA]}) {
		/echo I'm out of mana. Can't cast.
	}
	/if (${Cast.Result.Equal[CAST_OUTOFRANGE]}) {
		/echo Target moved out of range
		/gsay ${strSmartTarget} is out of range for ${strSmartSpell}!
	}
	/if (${Cast.Result.Equal[CAST_OUTDOORS]}) {
		/echo Can't cast, maybe I'm mounted?
	}
	/if (${Cast.Result.Equal[CAST_PENDING]}) {
		/echo Casting in progress, waiting...
		/goto :SmartCast_WaitForSmartCast
	}
	/if (${Cast.Result.Equal[CAST_RECOVER]}) {
		/echo Spell recovering, trying to force cast, hang on.
		/casting "${strSmartSpell}" -targetid|${intSmartTargetID}
		/goto :SmartCast_WaitForSmartCast
	}
	/if (${Cast.Result.Equal[CAST_RESIST]}) {
		/echo Spell resisted.
	}
	/if (${Cast.Result.Equal[CAST_STANDING]}) {
		/echo Not standing, let's try that again...
		/stand
		/goto :SmartCast_RepeatSmartCast
	}
	/if (${Cast.Result.Equal[CAST_STUNNED]}) {
		/echo Can't cast while stunned. Aborting.
		/goto :SmartCast_RepeatSmartCast
	}
	/if (${Cast.Result.Equal[CAST_SUCCESS]}) {
		|if I'm still casting, set timer to zero and move on.
		/if (${tmrCasting}) {
			|nothing for now
		} 
	}
	/if (${Cast.Result.Equal[CAST_TAKEHOLD]}) {
		/echo Cast didn't take hold.
	}
	/if (${Cast.Result.Equal[CAST_CANNOTSEE]}) {
		/echo I can't see my target. Aborting.
	}
	/if (${Cast.Result.Equal[CAST_COMPONENTS]}) {
		/echo I'm missing components to cast this spell.
	}
	/if (${Cast.Result.Equal[CAST_ABORTED]}) {
		/echo The cast was aborted/interrupted by something.
	}
	/if (${Cast.Result.Equal[CAST_UNKNOWN]}) {
		/echo Unable to cast unknown spell.
	}
	|casting complete or reason given, return result
	:SmartCast_TargetAlreadyHealed
	:SmartCast_EndOfCasting

/return ${Cast.Result}
|----------------------------
Sub Event_CastThis(string caller,string whatToCast)
|----------------------------
	| Does a /casting on whatever is passed from caller.

	| Confirm MBE membership
	/call MembershipCheck ${caller}
	/if (!${Macro.Return}) /return

	| Cast item/spell that was passed
	/echo Casting "${whatToCast}"
	/casting "${whatToCast}"

/return
|----------------------------
Sub StopCasting
|----------------------------
	/stopcast
	/stopcast
/return
|----------------------------
Sub DoTwist(string twistType)
|----------------------------
	|These twists are bound directly to keys on the bard. If you adjust the bindings or buttons on the bard you MUST come back here
	|and update these values.
	
	|Bards only
	/if (${Me.Class.ShortName.Equal[BRD]}) {
		|Proceed
	} else {
		/return
	}

	|If Twist Rest is called
	/if (${twistType.Equal[Rest]} && ${currentTwist.NotEqual[Rest]}) {
		/echo Twisting "Rest"
		/varset currentTwist Rest
		/keypress 3
		/return
	}
	|If Twist Rest is called, was already set, but we're not currently twisting
	/if (${twistType.Equal[Rest]} && ${currentTwist.Equal[Rest]} && !${Twist}) {
		/echo Twisting "Rest"
		/varset currentTwist Rest
		/keypress 3
		/return
	}
	|If Twist Combat is called
	/if (${twistType.Equal[Combat]} && ${currentTwist.NotEqual[Combat]}) {
		/echo Twisting "Combat"
		/varset currentTwist Combat
		/keypress 2
		/return
	}
	|If Twist Combat is called, was already set, but we're not currently twisting
	/if (${twistType.Equal[Combat]} && ${currentTwist.Equal[Combat]} && !${Twist}) {
		/echo Twisting "Combat"
		/varset currentTwist Combat
		/keypress 2
		/return
	}
	|If Twist Stop is called
	/if (${twistType.Equal[None]}) {
		/echo Stopping Twist
		/varset currentTwist None
		/twist off
	}
	|If update is called, check if combat dropped
	/if (${twistType.Equal[Update]}) {
		/if (!${Me.Combat} && ${currentTwist.NotEqual[Rest]}) {
			/echo Combat seems to have stopped, Twisting "Rest"
			/varset currentTwist Rest
			/keypress 3
		}
	}
/return
|----------------------------
Sub SpellRangeCheck(string theSpell,int theTargetID)
|----------------------------
	|Checks range of passed spell and returns 1 if target in range, 0 if not

	|AE Spells
	/if (${Spell[${theSpell}].AERange} > 0) {
		|out of range
		/if (${Spawn[${theTargetID}].Distance} > ${Spell[${theSpell}].AERange}) {
			/return 0
		|in range
		} else {
			/return 1
		}
	}
	|Single Target Spells
	/if (${Spell[${theSpell}].AERange} <= 0) {
		|out of range
		/if (${Spawn[${theTargetID}].Distance} > ${Spell[${theSpell}].Range}) {
			/return 0
		|in range
		} else {
			/return 1
		}
	}
	|Error catching
	/echo SpellRangeCheck failed to return 0 or 1, investigate. Returning...
/return