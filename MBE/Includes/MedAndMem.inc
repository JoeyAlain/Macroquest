
|----------------------------
Sub MemSpells
|----------------------------
	|vars
	/varset x 						0
	/varset strSpellToMem 			""
	/varset strCurrentSpellInGem 	""
			
	|Am I a caster class?
	/if (${Me.Class.CanCast}) {
		|yes, let's mem spells!
		/echo I'm a caster, memming spells
		|loop through spell file to memorize all (supports 20 spells memmed)
		/for x 1 to 10
			/varset strSpellToMem ${strSpellBook${x}}
			/varset strCurrentSpellInGem ${Me.Gem[${x}]}
			|only process valid spell entries
			/if (${strSpellToMem.NotEqual[NULL]} && ${strSpellToMem.NotEqual[-]}) {
				|is it a valid spell? IE: Wasn't spelled incorrectly.
				/if (!${Spell[${strSpellToMem}].ID}) {
					/echo Problem Memming: ${strSpellToMem}, check spelling.
					/goto :NextMem
				} 
				|if the spell doesn't already match the one there
				/if (${strSpellToMem.NotEqual[${strCurrentSpellInGem}]}) {
					/echo Memorizing ${strSpellToMem} to Gem ${x}
					/memspell ${x} "${strSpellToMem}"
					|memming loop to allow for long spells to mem before proceeding
					:StillMemming
					/delay 10	
					/varset strCurrentSpellInGem ${Me.Gem[${x}]}
					/if (${strSpellToMem.NotEqual[${strCurrentSpellInGem}]}) {
						/echo waiting...
						/goto :StillMemming
					}
					/delay 10
				}
			}
		:NextMem
		/next x
		/echo initial spells mem complete
	} else {
		/echo I have no spells.
	}
	|Memming complete, delay before proceeding
	/delay 10
	
/return
|----------------------------
Sub DoMed
|----------------------------
	|med conditions met?
	/if (${Me.PctMana}<90 && !${Me.Casting.ID} && !${boolFollowInProgress} && !${Me.Moving} && ${Me.State.NotEqual[SIT]} && ${Me.CombatState.NotEqual[COMBAT]}) {
		
		|additionally, if anyone is in combat and too close to us, end routine
		|/varset x	0
		|/for x 0 to ${Group}
		| 	/if (${NetBots[${Group.Member[${x}]}].CombatState}==1 && ${Group.Member[${x}].Distance} <= 35) {
		|		/echo I want to med, but can't.
		|		/return
		|	}
		|/next x
		|safe to med, are we already counting down?
		/if (!${boolMedTimerStarted}) {
			|no, begin counting
			/varset tmrMed 2s
			/varset boolMedTimerStarted true
		} else {
			|yes, do nothing and let timer continue
		}
	} else {
		|not safe or don't need to med
		/varset tmrMed 2s
		/varset boolMedTimerStarted false
	}
	|timer and flag check
	/if (${boolMedTimerStarted} && ${tmrMed}==0) {
		/sit
		/varset tmrMed 2s
		/varset boolMedTimerStarted false
	}
/return
|----------------------------
Sub SpellMemCheck(string strTheSpell)
|----------------------------
	|Memorizes spells, delays thread processing until spell is properly memorized to prevent run away code
	|and out of sync problems.

	|vars
	/varset boolSpellAlreadyMemmed	false
	/varset strCurrentSpellInGem 	""
	/varset x						0
	
	|is our desired spell already memmed?
	/for x 1 to 12
		/varset strCurrentSpellInGem ${Me.Gem[${x}]}
		/if (${strCurrentSpellInGem.Equal[${strTheSpell}]}) {
			/varset boolSpellAlreadyMemmed true
		}
	/next x
		
	|If not memmed, mem and loop until finished.
	/if (!${boolSpellAlreadyMemmed}) {
		/echo Memorizing ${strTheSpell} to Gem 5
		/memspell "5" "${strTheSpell}"
		/delay 15
	} else {
		/echo ${strTheSpell} memorized
		/delay 2
	}
	
/return
|----------------------------
Sub WaitForMemToFinish
|----------------------------
	|waits for current spell to finish then returns
	:SpellBookStillOpen
	/if (${Window[SpellBookWnd].Open}) /goto :SpellBookStillOpen
/return