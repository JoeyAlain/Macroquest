
|----------------------------
Sub ShowStartBanner
|----------------------------
	/echo
	/echo
	/echo ===================================
	/call Log True "Starting MyBoxEngine for EQ - Perky | ${MBE_VERSION}"
	/echo ===================================
/return
|----------------------------
Sub LoadEQBC
|----------------------------
	| load EQBC if needed
	/if (!${Plugin[mq2eqbc].Name.NotEqual[NULL]}) {
		/echo [SETUP] Loading MQ2EQBC...
		/plugin mq2eqbc
	} else {
        /delay 1s ${Plugin[mq2eqbc].Name.NotEqual[NULL]}
        /if (!${Plugin[mq2eqbc].Name.NotEqual[NULL]}) {
			/echo [SETUP] MQ2EQBC.dll has failed to load, ending script!
			/end
		}
	}
	
	| enabling EQBC Autoconnect
	/echo [SETUP] enabling EQBC AutoConnect
	/bccmd quit
	/bccmd set autoconnect on

	|connecting to EQBC server
	/if (!${EQBC.Connected}) {
		/echo [SETUP] Connecting to EQBC Server..
		/bccmd connect titanguard 2112
	} else {
		/delay 5s ${EQBC.Connected}
		/if (!${EQBC.Connected}) {
			/echo [SETUP] MQ2EQBC Was unable to connect, ending script!
			/end
		}
	}
/return
|----------------------------
Sub LoadNetbots
|----------------------------
	|load Netbots if needed
	/if (!${Plugin[mq2netbots].Name.NotEqual[NULL]}) {
		/plugin mq2netbots
		/echo [SETUP] Loading MQ2Netbots...
	} else {
        /delay 1s ${Plugin[mq2netbots].Name.NotEqual[NULL]}
        /if (!${Plugin[mq2netbots].Name.NotEqual[NULL]}) {
			/echo [SETUP] MQ2Netbots.dll has failed to load, ending script!
			/end
		}
	}

	|turn grab/send on
	/echo [SETUP] Enabling netbots reporting...
 	/netbots grab on
	/netbots send on
	/netbots ext on
/return
|----------------------------
Sub LoadCharacterConfigs
|----------------------------
	| var setup
	/declare myIniName string outer !_MBE_CHAR_${Me.Name}.ini
	/declare myIni string outer	..\Macros\\MBE\Characters\${myIniName}

	| load the character ini, and create if not found
	/echo Searching for !_MBE character .ini file
	/if (${Ini[${myIni}].NotEqual[NULL]}) {
		/echo -> Found ${myIniName}
	} else {
		/echo -> No character .ini found. Creating ${myIniName}.
		/ini ${myIni} Config Active 1
		/ini ${myIni} Buffs 1
		/ini ${myIni} Buffs 2
		/ini ${myIni} Burns 1
		/ini ${myIni} Burns 2
		/ini ${myIni} Auras 1
		/ini ${myIni} Upshits 1
		/ini ${myIni} Upshits 2
		/ini ${myIni} Downshits 1
		/ini ${myIni} Downshits 2
	}

/return
|----------------------------
Sub AdjustCaptionsAndColors
|----------------------------
	/echo Disabling custom NPC colors
	/captioncolor PCTrader OFF
	/captioncolor NPCCon OFF
	/captioncolor NPCMerchant OFF
	/captioncolor NPCBanker OFF
	/captioncolor NPCAssist OFF
	/captioncolor NPCMark OFF
	/caption MQCaptions off
/return
|----------------------------
Sub LoadDefaultPluginSettings
|----------------------------
	/echo Loading Default Plugin Settings
	
	| Time Stamps
	|/timestamp off

	| Misc
	|/memi off
	/beepontells off

	|mapfilter
	/mapfilter target show
	/mapfilter targetline show

/return
|----------------------------
Sub LoadDefaultPluginSettings_mq2otd
|----------------------------
	| MQ2otd
	/echo Configuring plugin mq2otd
	|/plugin mq2otd unload
	|/plugin mq2otd
	/otd on
	|/otd moveto 1305 880
	/otd moveto 1265 900 | for eq perky server.
/return
|----------------------------
Sub LoadAliases
|----------------------------
	| ...
/return
|----------------------------
Sub InitializeVars
|----------------------------
	| General Config and Settings
	|/declare iniConfig 				string	outer	..\Macros\MBE\Config\!_MBE_CONFIG.ini
	/declare MBE_VERSION				string	outer	v2.3
	/declare DIR_MQ						string	outer	C:\Games\EQ_Perky\!_PlayFiles\MQNext	
	/declare DIR_MACROS					string	outer	${DIR_MQ}/Macros
	/declare DIR_MBE					string	outer	${DIR_MACROS}/MBE
	/declare DIR_LUA					string 	outer	${DIR_MBE}/Lua
	/declare DIR_LOGS					string	outer	${DIR_MBE}/Logs

	|MBE Group Setup Variables.
	/declare strAnchorToon 				string	outer	"Sakred"
	/declare strMainTank				string	outer	"Sakred"
	/declare validMBEMembers[2]			string 	outer	""
	/varset validMBEMembers[1] 			Sakred
	/varset validMBEMembers[2] 			Kandle
	|/varset validMBEMembers[3] 		Redmist
	|/varset validMBEMembers[4] 		Blackrock
	|/varset validMBEMembers[5] 		Bluestar
	|/varset validMBEMembers[6] 		Greensea

	|Autofollow
	/declare boolFollowInProgress 		bool	outer	false
	/declare fltHeadingToFace			float	outer	0.0
	
	|Memming spells
	/declare strSpellToMem				string 	outer 	""
	/declare strCurrentSpellInGem		string	outer	""
	/declare w							int		outer	0
	/declare boolSpellAlreadyMemmed		bool	outer	false
	
	|Mercenaries
	/declare boolSkulMercUp				bool	outer	false
	/declare strSkulMercName			string	outer	""
	/declare intSkulMercID				int		outer	0
	/declare boolNyneMercUp				bool	outer	false
	/declare strNyneMercName			string 	outer	""
	/declare intNyneMercID				int		outer	0
	/declare boolSuhmMercUp				bool	outer	false
	/declare strSuhmMercName			string 	outer	""
	/declare intSuhmMercID				int		outer	0
	/declare boolRejuMercUp				bool	outer	false
	/declare strRejuMercName			string 	outer	""
	/declare intRejuMercID				int		outer	0
	/declare booldiscMercUp				bool	outer	false
	/declare strdiscMercName			string 	outer	""
	/declare intdiscMercID				int		outer	0
	
	|Assisting
	/declare intAssistTargetID			int		outer	0
	/declare boolDoSpellDamage			bool	outer	false
	/declare boolRequestMezTarget		bool	outer	false
	/declare boolRequestSlowTarget		bool	outer	false
	/declare tmrRecastDelay1			timer	outer	0
	/declare strBurnSpell				string	outer	""
	/declare strBurnType				string	outer	""
	/declare strMeleeStickString		string	outer	10 moveback
	/declare strTankStickString			string	outer	10 front moveback
	/declare strCallingToon				string	outer	""
	
	|Casting
	/declare tmrBuffRecastTimeActual	timer	outer	0
	/declare tmrBuffRecastTimeAdjusted	timer	outer	0
	/declare theSpellName				string	outer	""
	/declare theSpellType				string	outer	""
	
	|Twisting
	/declare currentTwist				string	outer	""
	
	|Healing
	/declare intBotPtr 					int 	outer	0
	/declare intLowestHP 				int 	outer 	0
	/declare intLowestID 				int 	outer 	0
	/declare strLowestName 				string 	outer 	""
	/declare strLowestType				string	outer	""
	/declare intNumBots 				int 	outer 	0
	/declare strChosenHealName 			string 	outer 	""
	/declare intChosenHealNum			int		outer	0
	/declare intChosenHealTrigger		int		outer	0
	/declare strChosenHealType			string	outer	""
	/declare intChosenHealID			int		outer	0
	/declare boolValidHealFound 		bool	outer	false
	/declare tmrCasting					timer	outer	0
	/declare intGroupTotalHP			int		outer	0
	/declare intGroupAverageHP			int		outer	0
	/declare strHealName				string	outer	""
	/declare strHealType				string	outer	""
	/declare intHealTrigger				int		outer	0
	/declare strHealingMode				string	outer	""
	/declare strPetHealSpell			string	outer	""
	/declare intPetHealTrigger			int		outer	0
	/declare strValidHealTargets		string	outer	""
	/declare strThisTargetName			string	outer	""
	/declare boolShamanFightMode		bool	outer	false
	
	|Buffing
	/declare boolSummonPets				bool	outer	false
	/declare strBuffTarget				string	outer	""
	/declare intBuffID					int		outer	0
	/declare strPetMaster				string	outer	""
	/declare strBuffCheckResult			string	outer	""
	/declare intLengthOfBuffID			int		outer	0
	/declare intBuffIDToLookFor			int		outer	0
	/declare strMaintainWhen			string	outer	""
	/declare strMaintainOnTarget		string	outer	""
	/declare strFullBuffSpellString		string	outer	""
	/declare strFullBuffOnString		string	outer	""
	/declare strFullMaintainOnString	string	outer	""
	/declare intLeftBracket 			int 	outer 	0
	/declare intRightBracket 			int 	outer 	0
	/declare strBuffSpellAndID			string	outer	""
	/declare strBuffSpellType			string	outer	""
	/declare strBuffSpell				string	outer	""
	/declare strBuffOnTarget			string	outer	""
	/declare intSpellRetryArray[99999]	string	outer	0
	/declare tmrSpellRetry				timer	outer	0
	/declare strMyBuffFile				string	outer 	""		|used in writing buffs to ini file
	/declare buffName 					string 	outer 	""		|used in writing buffs to ini file

	|Utility and Targeting
	/declare boolSitRequest				bool	outer	false
	/declare boolStandRequest			bool	outer	false
	/declare boolMedTimerStarted		bool	outer	false
	/declare tmrMed						timer	outer	0
	/declare d							int		outer	0
	/declare x							int		outer	0
	/declare y							int		outer	0
	/declare z							int		outer	0
	/declare i 							int 	outer	0
	/declare g 							int 	outer	0 		|used for BuildTargetArray
	/declare b							int		outer	0		|misc temp var
	/declare ycount						int		outer	0
	/declare strShamanMode				string	outer	""
	/declare tmrManastone				timer	outer	0
	/declare boolShrinkRequest			bool	outer	false
	/declare strTargetNameArray[20]		string	outer	""
	/declare intTargetIDArray[20]		int		outer	0
	/declare strTargetTypeArray[20]		string	outer	""
	/declare intTargetCount				int		outer	0
	/declare tmrCanniTimer				timer	outer	0
	/declare intGroupPointer			int		outer	0 		|used for BuildTargetArray
	/declare gClass						string	outer	"" 		|used for BuildTargetArray
	/declare hasPet						bool	outer	false 	|used for BuildTargetArray
	/declare thePetName					string	outer	"" 		|used for BuildTargetArray
	/declare thePetID					int		outer	0 		|used for BuildTargetArray
	/declare boolIsValidTarget			bool	outer	false 	|used for BuildTargetArray
	/declare boolOutOfGroupCaster		bool	outer	false	|used for BuildTargetArray
	/declare theAskerID					int		outer	0		|generic, used for chat events mostly
	/declare intTempTargetID			int		outer	0		|used for temporary targeting
	/declare intAxeCount				int		outer	0		|used for zerker axe summoning
	/declare junkBuffToggle				bool	outer	false 	|junk buff maintenance toggle
	/declare myTargetID					int		outer	0		|misc targeting variable
	/declare warComboSelect				string	outer	IronSpark-ShieldBreaker
	/declare warComboNextAction			string	outer	""		|Warrior combo tracking
	
	|Debugging
	/declare boolDebugging				bool	outer	false
	
	|UpShits and DownShits
	/declare strTheUpSpell				string	outer	""
	/declare strTheUpSpellType			string	outer 	""
	/declare strTheDownSpell			string	outer	""
	/declare strTheDownSpellType		string	outer 	""
	
	|String Indexing
	/declare strWorkingString			string	outer	""
	/declare n							int		outer	""
	/declare strTheStringToIndex		string	outer	""
	/declare intIndexSegments			int		outer	""
	/declare intIndexBreak[9] 			int		outer	0
	/declare strIndexPart[9] 			string	outer	0		|used in IndexThisString,BuildTargetArray

	|Tradeskilling
	/declare doAutoCombine				bool	outer	false

/return