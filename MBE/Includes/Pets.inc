
|----------------------------
Sub CheckMyPet
|----------------------------
	|Checks whether pet is up and alerts party if not.
	/if (${Me.Class.ShortName.Equal[BST]} || ${Me.Class.ShortName.Equal[MAG]} || ${Me.Class.ShortName.Equal[NEC]}) {
		/if (${Me.Pet.ID} == NULL) {
			/gsay ALERT: I have no pet up.
		}
	} else /if (${Me.Class.ShortName.Equal[SHM]} && ${Me.Level} >= 32) {
		/if (${Me.Pet.ID} == NULL) {
			/if (${Raid.Members} == 0) {
				|/gsay ALERT: I have no pet up.
			}
		}
	}
/return
|----------------------------
Sub PetAttack
|----------------------------
	/call CheckMyPet
	/pet ghold on
	/echo Sending in pet
	/pet back off
	/delay 3
	/pet attack
	/delay 3
	/pet attack
/return
|----------------------------
Sub PetBackOff
|----------------------------
	/if (${Me.Pet.ID}) {
		/pet back off
		/delay 2
		/pet back off
	}
/return
|----------------------------
Sub SummonPets
|----------------------------
	|summons pet if pet isn't up
	/if (${Me.Pet.ID} == NULL) {
		/if (${strMyPetSpell.NotEqual[NULL]} && ${strMyPetSpell.NotEqual[-]}) {
			/echo Summoning pet
			/call SmartCast "${strMyPetSpell}" "Spell" "${Me.Name}" "${Me.ID}" "PC"
		} else {
			/echo Not a pet class or no pet spell loaded.
		}
	} else {
		/echo I already have a pet.
	} 
	
	|reset flag
	/varset boolSummonPets false
/return