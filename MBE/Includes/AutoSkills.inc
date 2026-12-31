
|----------------------------
Sub DoAutoSkills
|----------------------------
	/if (${Me.Name.Equal[Mithrune]}) {
		| combat check
		/if (${Me.Combat} && ${Target.ID} && ${Target.Type.Equal[NPC]} && (${Target.Distance} <= ${Target.MaxRangeTo}) && !${Me.Stunned}) {
			/doability kick
		}
	}
	/if (${Me.Name.Equal[Treyekh]}) {
		| combat check
		/if (${Me.Combat} && ${Target.ID} && ${Target.Type.Equal[NPC]} && (${Target.Distance} <= ${Target.MaxRangeTo}) && !${Me.Stunned}) {
			| Check if I'm facing target
			|/if (${Math.Abs[${Math.Calc[${Me.Heading.Degrees} - ${Target.HeadingTo}]}]} <= 45) {
			|	/echo I am facing the target!
			|} else {
		|		/echo I am looking away!
		|	}
			/doability kick
		}
	}
	/if (${Me.Name.Equal[Sakred]} && ${Me.Class.ShortName.Equal[WAR]}) {

		| combat check
		/if (${Me.Combat} && ${Target.ID} && ${Target.Type.Equal[NPC]} && (${Target.Distance} <= ${Target.MaxRangeTo}) && !${Me.Stunned}) {
			
			| I am facing target
			/if (${Math.Abs[${Math.Calc[${Me.Heading.Degrees} - ${Target.HeadingTo}]}]} <= 45) {
			
				| Taunt
				/call DoAction_Taunt

				| Do combos
				/if (${warComboSelect.Equal[IronSpark-ShieldBreaker]}) {
					/call DoWarCombo_IronSpark_ShieldBreaker
				}

				| Bash
				|/call DoAction_Bash

				| Kick
				|/call DoAction_Kick

			| I am not facing target
			} else {
				| do nothing
			}
		}
	} else /if (!${Me.Combat}) {
		/call ResetWarCombo_IronSpark_ShieldBreaker
	}
	/if (${Me.Name.Equal[Sakred]} && ${Me.Class.ShortName.Equal[NEC]}) {
		| combat check
		/if (${Me.Combat} && ${Target.ID} && ${Target.Type.Equal[NPC]} && (${Target.Distance} <= ${Target.MaxRangeTo}) && !${Me.Stunned}) {
			| I am facing target
			|/if (${Math.Abs[${Math.Calc[${Me.Heading.Degrees} - ${Target.HeadingTo}]}]} <= 45) {
				| do stuff
			| I am not facing target
			|} else {
				| do nothing
			|}
		}
	}
	/if (${Me.Name.Equal[Kandle]} && ${Me.Class.ShortName.Equal[BST]}) {
		| combat check
		/if (${Me.Combat} && ${Target.ID} && ${Target.Type.Equal[NPC]} && (${Target.Distance} <= ${Target.MaxRangeTo}) && !${Me.Stunned}) {
			| I am facing target
			|/if (${Math.Abs[${Math.Calc[${Me.Heading.Degrees} - ${Target.HeadingTo}]}]} <= 45) {
				| do stuff
			| I am not facing target
			|} else {
				| do nothing
			|}
			/doability kick
		}
	}
/return
|----------------------------
Sub DoWarCombo_IronSpark_ShieldBreaker
|---------------------------
	/if (${warComboNextAction.Equal[bash]}) {
		/call DoAction_Bash
		/varset warComboNextAction kick
	}
	/if (${warComboNextAction.Equal[kick]}) {
		/call DoAction_Kick
		/varset warComboNextAction bash
	}
/return
|----------------------------
Sub ResetWarCombo_IronSpark_ShieldBreaker
|---------------------------
	/varset warComboNextAction bash
/return
|----------------------------
Sub DoAction_Bash
|---------------------------
	/if (${Me.Inventory[offhand].Type.Equal[Shield]}) {
		/doability bash
	}
/return
|----------------------------
Sub DoAction_Kick
|---------------------------
	/doability kick
/return
|----------------------------
Sub DoAction_Taunt
|---------------------------
	/doability taunt
/return
