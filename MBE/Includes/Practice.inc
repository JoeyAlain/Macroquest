
|----------------------------
Sub PracticeMonkSkills
|----------------------------
	/doability Sneak
	|/doability "Feign Death"
	/doability Mend
	/delay 10
	/stand
/return
|----------------------------
Sub PracticeSKSkills
|----------------------------
	/doability "Forage"
	/delay 10
	/autoinv
	/delay 10
	/stand
/return
|----------------------------
Sub PracticeRogueSkills
|----------------------------
	/doability Sneak
	/doability Hide
	/delay 30
/return
|----------------------------
Sub PracticePaladinSpells
|----------------------------
	/if (${Me.PctMana} > 90) {
		/casting "Yaulp II" -maxtries|99
		/delay 40
		/casting "Light Healing" -targetid|29608 -maxtries|99
		/delay 60
		/casting "Light Healing" -targetid|29608 -maxtries|99
		/delay 60
		/casting "Light Healing" -targetid|29608 -maxtries|99
		/delay 60
		/casting "Sense the Dead" -maxtries|99
		/delay 50
		/casting "Hammer of Wrath" -maxtries|99
		/delay 60
		/destroy
		/delay 20
		/destroy
		/casting "Desist" -targetid|29608 -maxtries|99
		/delay 60
	}
/return
|----------------------------
Sub PracticeBeastlordSpells
|----------------------------
	/if (${Me.PctMana} > 90) {
		/casting "Spirit of the Scorpion" -maxtries|99
		/delay 120
		/casting "Blast of Frost" -targetid|29608 -maxtries|99
		/delay 50
		/casting "Inner Fire" -targetid|29604 -maxtries|99
		/delay 50
		/casting "Sense Animals" -maxtries|99
		/delay 50
		/casting "Summon Drink" -maxtries|99
		/delay 100
		/destroy
		/delay 20
		/destroy
	}
/return
|----------------------------
Sub PracticeSKSpells
|----------------------------
	/if (${Me.PctMana} > 10) {
		/casting "Death Peace"
		/delay 10
	}
/return
|----------------------------
Sub PracticeEnchanterSpells
|----------------------------
	/if (${Me.PctMana} > 90) {
		/casting "Tashani" -targetid|29608 -maxtries|99
		/delay 100
		/casting "Clarity" -targetid|29600 -maxtries|99
		/delay 50
		/casting "Clarity" -targetid|29604 -maxtries|99
		/delay 50
		/casting "Clarity" -targetid|29602 -maxtries|99
		/delay 50
		/casting "Entrance" -targetid|29608 -maxtries|99
		/delay 50
		/casting "Illusion: Air Elemental" -maxtries|99
		/delay 70
		/casting "Sanity Warp" -targetid|29608 -maxtries|99
		/delay 70
	}
/return
|----------------------------
Sub PracticeTracking
|----------------------------
	/doability tracking
 /return
|----------------------------
Sub PracticeGreystone
|----------------------------
	|/if (${Me.State.Equal[STAND]}) {
	|	/casting "Feign Death"
	|}
	|/if (${Me.State.Equal[FEIGN]}) {
	|	/delay 30
	|	/stand
	|}
	|/target ${Me}
	|/delay 30
	|/say Doing stuff

	|/if (${Me.PctMana} < 10) {
	|	/sit
	|	/delay 2000
	|}

 /return
|----------------------------
Sub PracticeDisz
|----------------------------
	|/doability "Feign Death"
	|/delay 15
	|/stand
	|/doability "sneak"
	|/delay 15
	|/doability "Mend"
	|/delay 15
	
 /return
|----------------------------
Sub PracticeAlch
|----------------------------
	/if (${Me.PctMana} < 10) {
		/sit
		/delay 2000
	}
	
	/target ${Me}
	/delay 15
	/casting "Turtle Skin" -maxtries|1
	/delay 70
	
 /return
 |----------------------------
Sub PracticeForaging
|----------------------------
	/doability forage
/return
|----------------------------
Sub PracticeLanguage
|----------------------------
	|spams to train language.
	/gsay This is me training us in a language. I hope you like it. The language is great once you get to learn it!
/return