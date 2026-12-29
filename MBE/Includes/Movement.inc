
|----------------------------
Sub Event_ICalledFollow(string followCommand)
|----------------------------
	|specific event that's only fired by the caller to run commands for that toon
	/if (${followCommand.Equal[Land]}) {
		|/stance passive
	}
	/if (${followCommand.Equal[Water]}) {
		|/stance passive		
	}
	/if (${followCommand.Equal[Stop]}) {
		|/stance balanced
		|/stance aggressive
	}
/return
|----------------------------
Sub Event_Follow(string caller, string followCommand)
|----------------------------
	|preconditions
	|/if (!${NetBots[${theAsker}].InZone} || ${Me.State.Equal[DEAD]} || ${Me.State.Equal[FEIGN]}) {
	|	/return
	|}
	|confirm MBE membership
	/call MembershipCheck ${caller}
	/if (!${Macro.Return}) /return

	|common stuff
	/pet ghold on
	/pet back off

	|Follow (Land)
	/if (${followCommand.Equal[land]}) {

		|theAsker
		/if (${Me.Name.Equal[${caller}]}) {
			/echo Calling: Follow (land)
			/return
		}
		
		|Everyone else
		/call StopEverything
		/delay 1
		/target PC ${caller}
		/target PC ${caller}
		/echo Following ${caller} on land
		/look |resets viewing angle to level with ground
		/face fast nolook
		/stick -5
		/varset boolFollowInProgress true
		|bards
		|/if (${Me.Class.ShortName.Equal[BRD]}){
		|	/call DoTwist "Rest"
		|}
	}
	
	|Follow (Water) - includes look to maintain angle and swim up/down
	/if (${followCommand.Equal[water]}) {
	
		|caller
		/if (${Me.Name.Equal[${caller}]}) {
			/echo Calling: Follow (water)
			/return
		}
		
		|Everyone else
		/call StopEverything
		/target PC ${caller}
		/target PC ${caller}
		/echo Following ${caller} in water
		/stick 5 underwater
		/varset boolFollowInProgress true
		|bards
		|/if (${Me.Class.ShortName.Equal[BRD]}) /call DoTwist "Rest"
	}
	
	|Follow (Stop)
	/if (${followCommand.Equal[stop]}) {

		|caller
		/if (${Me.Name.Equal[${caller}]}) {
			/echo Calling: Follow (stop)
			/return
		}
		
		|Everyone else
		/call StopFollow
		|/call ResetMercs
		
		|bards
		|/if (${Me.Class.ShortName.Equal[BRD]}) {
		|	/call DoTwist "Rest"
		|}
	}

/return
|----------------------------
Sub StopFollow
|----------------------------
	|stops autofollow
	/echo Stopping auto-follow
	/varset boolFollowInProgress false
	/stick off
	/keypress a
	/stick off
	/keypress a
/return
|----------------------------
Sub Event_RunForward(string theAsker)
|----------------------------
	|locks autorun to help zone all toons
	|Toons must be in zone and within 250 distance
	/if (${Spawn[${theAsker}].Distance} < 250) {
		|proceed
		/stand
		/stand
		/delay 5
		/echo Running Forward
		/target pc ${theAsker}
		/keypress d
		/keypress a
		/delay 5
		/face fast heading ${Target.Heading.DegreesCCW}
		/keypress w
		/keypress `
	}
/return
|----------------------------
Sub Event_DoSit
|----------------------------
	|sit if not sitting
	/if (${Me.State.NotEqual[SIT]}) {
		/sit
		/echo sitting
	}
/return
|----------------------------
Sub Event_DoStand
|----------------------------
	|stand if not standing
	/if (${Me.State.NotEqual[STAND]}) {
		/stand
		/echo standing
	}
/return
|----------------------------
Sub ReturnToAnchor
|----------------------------
	/echo returning to Anchor toon
	/target PC ${strAnchorToon}
	/delay 2
	/target PC ${strAnchorToon}
	/delay 2
	/face fast
	/face fast
	/stick 8
/return
|----------------------------
Sub Event_Dismount(string caller)
|----------------------------
	| Does a /dismount

	| Confirm MBE membership
	/call MembershipCheck ${caller}
	/if (!${Macro.Return}) /return

	| Dismount
	/echo Dismounting
	/dismount

/return