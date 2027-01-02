Route101_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route101_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route101_OnFrame
	.byte 0

Route101_OnTransition:
	call ProfBirch_EventScript_UpdateLocation
	end

Route101_OnFrame:
	map_script_2 VAR_ROUTE101_STATE, 0, Route101_EventScript_HideMapNamePopup
	.2byte 0

Route101_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_ROUTE101_STATE, 1
	end

Route101_EventScript_StartBirchRescue::
	lockall
	@ Breaking news first: a PELIPPER drops the headline right before the TYRANTRUM shows up.
	special StartNewsDeliveryAnim
	waitstate
	msgbox Route101_Text_PelipperTyrantrumNews, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Route101_Text_KidShout, MSGBOX_DEFAULT
	closemessage
	@ The kid runs in from the west edge, off screen, down whichever column of the 2-wide path the player is NOT in.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 10, Route101_EventScript_KidArrivesRight
	applymovement LOCALID_ROUTE101_KID, Route101_Movement_KidRunToPlayersLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_ROUTE101_KID, Common_Movement_FaceRight
	waitmovement 0
	goto Route101_EventScript_KidTalks
	end

Route101_EventScript_KidArrivesRight::
	applymovement LOCALID_ROUTE101_KID, Route101_Movement_KidRunToPlayersRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_ROUTE101_KID, Common_Movement_FaceLeft
	waitmovement 0
	goto Route101_EventScript_KidTalks
	end

Route101_EventScript_KidTalks::
	msgbox Route101_Text_KidTyrantrum, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_HELP, TRUE
	msgbox Route101_Text_HelpMe, MSGBOX_DEFAULT
	closemessage
	setobjectxy LOCALID_ROUTE101_BIRCH, 0, 15
	setobjectxy LOCALID_ROUTE101_ZIGZAGOON, 0, 16
	applymovement LOCALID_PLAYER, Route101_Movement_EnterScene
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchRunAway1
	applymovement LOCALID_ROUTE101_ZIGZAGOON, Route101_Movement_ZigzagoonChase1
	waitmovement 0
	applymovement LOCALID_ROUTE101_ZIGZAGOON, Route101_Movement_ZigzagoonChaseInCircles
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchRunInCircles
	waitmovement 0
	applymovement LOCALID_ROUTE101_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_ROUTE101_ZIGZAGOON, Route101_Movement_ZigzagoonFaceBirch
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchFaceZigzagoon
	waitmovement 0
	msgbox Route101_Text_PleaseHelp, MSGBOX_DEFAULT
	closemessage
	setvar VAR_ROUTE101_STATE, 2
	releaseall
	end

Route101_EventScript_PreventExitSouth::
	lockall
	msgbox Route101_Text_DontLeaveMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route101_Movement_PreventExitSouth
	waitmovement 0
	releaseall
	end

Route101_EventScript_PreventExitWest::
	lockall
	msgbox Route101_Text_DontLeaveMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route101_Movement_PreventExitWest
	waitmovement 0
	releaseall
	end

Route101_EventScript_PreventExitNorth::
	lockall
	msgbox Route101_Text_DontLeaveMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route101_Movement_PreventExitNorth
	waitmovement 0
	releaseall
	end

Route101_Movement_PreventExitSouth:
	walk_up
	step_end

Route101_Movement_PreventExitWest:
	walk_right
	step_end

Route101_Movement_PreventExitNorth:
	walk_down
	step_end

Route101_Movement_ZigzagoonChaseInCircles:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	step_end

Route101_Movement_ZigzagoonChase1:
	delay_16
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ Leftover data? This command is unused.
	step_end

Route101_Movement_ZigzagoonFaceBirch:
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	step_end

Route101_Movement_EnterScene:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_left
	step_end

Route101_Movement_BirchRunInCircles:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Route101_Movement_BirchRunAway1:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

@ Leftover data? This command is unused.
	step_end

Route101_Movement_BirchFaceZigzagoon:
	walk_in_place_fast_right
	walk_in_place_fast_right
	walk_in_place_fast_right
	walk_in_place_fast_right
	step_end

Route101_Movement_Unused1:
	walk_up
	walk_up
	step_end

Route101_Movement_Unused2:
	walk_up
	walk_left
	walk_up
	step_end

Route101_EventScript_Kid::
	msgbox Route101_Text_KidStillShaking, MSGBOX_NPC
	end

Route101_EventScript_Youngster::
	msgbox Route101_Text_TakeTiredPokemonToPokeCenter, MSGBOX_NPC
	end

Route101_EventScript_Boy::
	msgbox Route101_Text_WildPokemonInTallGrass, MSGBOX_NPC
	end

Route101_EventScript_RouteSign::
	msgbox Route101_Text_RouteSign, MSGBOX_SIGN
	end

Route101_EventScript_BirchsBag::
	lock
	faceplayer
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	msgbox Route101_Text_UseTheBag, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setobjectxy LOCALID_PLAYER, 6, 13
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	special ChooseHoennGift
	waitstate
	msgbox Route101_Text_AddToTeam, MSGBOX_YESNO
	setvar VAR_0x8004, 0
	call_if_eq VAR_RESULT, NO, Route101_EventScript_GiftToBox
	special GiveHoennGiftMon
	call Common_EventScript_GiftMon
	fadescreen FADE_FROM_BLACK
	special SetBirchTyrantrumBattle
	@ A stakeless fight: if the team is ever beaten the scene carries on as if the TYRANTRUM had been defeated.
	setflag FLAG_FINAL_REPLAY
	dowildbattle
	clearflag FLAG_FINAL_REPLAY
	specialvar VAR_RESULT, GetBattleOutcome
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ROUTE101_ZIGZAGOON
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchApproachPlayer
	waitmovement 0
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Route101_EventScript_TyrantrumCaught
	msgbox Route101_Text_TyrantrumHauledAway, MSGBOX_DEFAULT
	goto Route101_EventScript_BirchThanks
	end

Route101_EventScript_GiftToBox::
	setvar VAR_0x8004, 1
	return

Route101_EventScript_TyrantrumCaught::
	msgbox Route101_Text_TyrantrumCaught, MSGBOX_DEFAULT
	goto Route101_EventScript_BirchThanks
	end

Route101_EventScript_BirchThanks::
	msgbox Route101_Text_YouSavedMe, MSGBOX_DEFAULT
	setflag FLAG_HIDE_ROUTE_101_KID
	special HealPlayerParty
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_BIRCH_LAB_STATE, 2
	setvar VAR_ROUTE101_STATE, 3
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	checkplayergender
	call_if_eq VAR_RESULT, FEMALE, Route101_EventScript_HideMayInBedroom
	call_if_eq VAR_RESULT, MALE, Route101_EventScript_HideBrendanInBedroom
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	release
	end

Route101_EventScript_HideMayInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	return

Route101_EventScript_HideBrendanInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	return

Route101_Movement_KidRunToPlayersLeft:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Route101_Movement_KidRunToPlayersRight:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Route101_Movement_BirchApproachPlayer:
	walk_right
	step_end

Route101_Text_HelpMe:
	.string "H-help me!$"

Route101_Text_PleaseHelp:
	.string "Hello! You over there!\n"
	.string "Please! Help!\p"
	.string "This TYRANTRUM won't leave me alone!\p"
	.string "My BAG! There are POKé BALLS in it!\n"
	.string "Grab one!$"

Route101_Text_AddToTeam:
	.string "Add the new POKéMON to your team?\n"
	.string "(NO sends it to a BOX.)$"

Route101_Text_UseTheBag:
	.string "PROF. BIRCH: My BAG! Quick, take one of\n"
	.string "the POKé BALLS inside!\p"
	.string "Colleagues abroad sent me those rare\n"
	.string "POKéMON. Choose one to help you, then\l"
	.string "keep that TYRANTRUM off me!$"

Route101_Text_KidShout:
	.string "KID: Hey! Hey, you! Wait!$"

Route101_Text_KidTyrantrum:
	.string "KID: H-HELP! HELP!!\p"
	.string "THE TYRANTRUM! IT'S AFTER\n"
	.string "PROF. BIRCH!\p"
	.string "Somebody do something!$"

Route101_Text_PelipperTyrantrumNews:
	.string "PELIPPER POST\n"
	.string "EXTRA! EXTRA!\p"
	.string "A TYRANTRUM HAS ESCAPED FROM\n"
	.string "FOSSIL PARK!\p"
	.string "LAST SEEN HEADING FOR ROUTE 101.\n"
	.string "STAY CLEAR!$"

Route101_Text_KidStillShaking:
	.string "I've never seen a POKéMON that big up\n"
	.string "close. My knees still won't stop\l"
	.string "shaking!$"

Route101_Text_TyrantrumHauledAway:
	.string "A truck marked FOSSIL PARK\n"
	.string "rumbles in. Handlers wrap the TYRANTRUM\l"
	.string "in nets and haul it away.\p"
	.string "PROF. BIRCH: Fossil POKéMON, loose on\n"
	.string "ROUTE 101…\p"
	.string "I guess life… uh… finds a way.$"

Route101_Text_TyrantrumCaught:
	.string "PROF. BIRCH: You… caught it?!\p"
	.string "Well! That's one way to keep it from\n"
	.string "eating me. The FOSSIL PARK will want\l"
	.string "a word, but thank you!\p"
	.string "I guess life… uh… finds a way.$"

Route101_Text_DontLeaveMe:
	.string "Wh-Where are you going?!\n"
	.string "Don't leave me like this!$"

Route101_Text_YouSavedMe:
	.string "PROF. BIRCH: Whew…\p"
	.string "I was in the tall grass studying wild\n"
	.string "POKéMON when… that happened.\p"
	.string "You saved me. Thanks a lot!\p"
	.string "Oh?\p"
	.string "Hi, you're {PLAYER}{KUN}! The one who\n"
	.string "moved in down the street!\p"
	.string "This is not the place to chat, so come\n"
	.string "by my POKéMON LAB later, okay?$"

Route101_Text_TakeTiredPokemonToPokeCenter:
	.string "If POKéMON get tired, take them to\n"
	.string "a POKéMON CENTER.\p"
	.string "There's a POKéMON CENTER in OLDALE\n"
	.string "TOWN right close by.$"

Route101_Text_WildPokemonInTallGrass:
	.string "Wild POKéMON will jump out at you in\n"
	.string "tall grass.\p"
	.string "If you want to catch POKéMON, you have\n"
	.string "to go into the tall grass and search.$"

Route101_Text_RouteSign:
	.string "ROUTE 101\n"
	.string "{UP_ARROW} OLDALE TOWN$"

