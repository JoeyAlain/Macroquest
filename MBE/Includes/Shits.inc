
|----------------------------
Sub DoUpShits
|----------------------------
	/if (!${Me.Combat} || ${Me.Moving}) /return
	
	|variable reset
	/varset x 						0
	/varset strTheUpSpell			""
	/varset strTheUpSpellType		""

	|handles combat abilities/spells (upshits)
	|cycle through upshits
	/for x 1 to 10 (supports up to 10 UpShits)
		|jump out if backoff called
		/if (${boolBackOffRequest}) /return
		|only process valid upshits
		/if (${strUpShit${x}.NotEqual[NULL]} && ${strUpShit${x}.NotEqual[-]}) {
			|Indexing
			/call IndexThisString "${strUpShit${x}}" "2" "_"
			/varset strTheUpSpell ${strIndexPart[1]}
			/varset strTheUpSpellType ${strIndexPart[2]}
			|do spell/ability
			/if (!${Me.Moving}) {
				/call SimpleCast "${strTheUpSpell}" "${strTheUpSpellType}"
				/if (${Macro.Return} == 1) /echo UpShit: ${strTheUpSpell}
			}
		}
	/next x
/return
|----------------------------
Sub DoDownShits
|----------------------------
	/if (${Me.Combat}) /return

	|variable reset
	/varset x 						0
	/varset strTheDownSpell			""
	/varset strTheDownSpellType		""

	|handles out of combat abilities/spells (downshits)
	|cycle through downshits
	/for x 1 to 10 (supports up to 10 DownShits)
		|jump out if backoff called
		/if (${boolBackOffRequest}) /return
		|only process valid downshits
		/if (${strDownShit${x}.NotEqual[NULL]} && ${strDownShit${x}.NotEqual[-]}) {
			|Indexing
			/call IndexThisString "${strDownShit${x}}" "2" "_"
			/varset strTheDownSpell ${strIndexPart[1]}
			/varset strTheDownSpellType ${strIndexPart[2]}
			|do spell/ability if ready
			/if (${Cast.Ready[${strTheDownSpell}]}) {
				/call SimpleCast "${strTheDownSpell}" "${strTheDownSpellType}"
				/if (${Macro.Return} == 1) /echo DownShit: ${strTheDownSpell}
			}
		}
	/next x
/return
