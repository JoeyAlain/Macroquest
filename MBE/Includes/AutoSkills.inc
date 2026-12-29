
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
				/doability taunt

				| Bash
				/if (${Me.Inventory[offhand].Type.Equal[Shield]}) {
					/doability bash
				}

				| Kick
				/doability kick

			| I am not facing target
			} else {
				| do nothing
			}
		}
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
