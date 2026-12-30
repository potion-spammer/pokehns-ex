PlayersHouse_2F_EventScript_BlockStairsUntilClockIsSet::
	setvar VAR_LITTLEROOT_INTRO_STATE, 5
	return

PlayersHouse_1F_EventScript_EnterHouseMovingIn::
	call PlayersHouse_1F_EventScript_SayIsntItNiceInHere
	applymovement VAR_0x8004, Common_Movement_FacePlayer
	waitmovement 0
	call_if_eq VAR_0x8005, MALE, PlayersHouse_1F_EventScript_MomFacePlayerMovingInMale
	call_if_eq VAR_0x8005, FEMALE, PlayersHouse_1F_EventScript_MomFacePlayerMovingInFemale
	call PlayersHouse_1F_EventScript_SayMoversPokemonGoSetClock
	closemessage
	@ The clock is already set (Johto save), so skip the set-the-clock steps and go straight to the gym broadcast.
	setvar VAR_LITTLEROOT_INTRO_STATE, 6
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerWalkIn
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	releaseall
	end

PlayersHouse_1F_EventScript_MomFacePlayerMovingInMale::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomFacePlayerMovingInFemale::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_Movement_PlayerWalkIn:
	walk_up
	step_end

PlayersHouse_1F_EventScript_MomGoSeeRoom::
	call PlayersHouse_1F_EventScript_SayArentYouInterestedInRoom
	closemessage
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_MovePlayerAwayFromDoor
	waitmovement 0
	releaseall
	end

LittlerootTown_BrendansHouse_2F_EventScript_WallClock::
	lockall
	setvar VAR_0x8004, MALE
	goto_if_unset FLAG_SET_WALL_CLOCK, PlayersHouse_2F_EventScript_WallClock
	msgbox PlayersHouse_2F_Text_ClockChange, MSGBOX_DEFAULT
	goto PlayersHouse_2F_EventScript_WallClock
	end

LittlerootTown_MaysHouse_2F_EventScript_WallClock::
	lockall
	setvar VAR_0x8004, FEMALE
	goto_if_unset FLAG_SET_WALL_CLOCK, PlayersHouse_2F_EventScript_WallClock
	msgbox PlayersHouse_2F_Text_ClockChange, MSGBOX_DEFAULT
	goto PlayersHouse_2F_EventScript_WallClock
	end

PlayersHouse_2F_Text_ClockChange:
	.string "Press the R Button to set the\n"
	.string "clock when looking at the time.$"

PlayersHouse_2F_EventScript_WallClock::
	goto_if_set FLAG_SET_WALL_CLOCK, PlayersHouse_2F_EventScript_CheckWallClock
	msgbox PlayersHouse_2F_Text_ClockIsStopped, MSGBOX_DEFAULT
	call PlayersHouse_2F_EventScript_SetWallClock
	delay 30
	setvar VAR_LITTLEROOT_INTRO_STATE, 6
	setflag FLAG_SET_WALL_CLOCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PlayersHouse_2F_EventScript_MomComesUpstairsMale
	call_if_eq VAR_RESULT, FEMALE, PlayersHouse_2F_EventScript_MomComesUpstairsFemale
	playse SE_EXIT
	removeobject VAR_0x8008
	releaseall
	end

PlayersHouse_2F_EventScript_MomComesUpstairsMale::
	setvar VAR_0x8008, LOCALID_PLAYERS_HOUSE_2F_MOM
	addobject VAR_0x8008
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomEntersMale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox PlayersHouse_2F_Text_HowDoYouLikeYourRoom, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomExitsMale
	waitmovement 0
	return

PlayersHouse_2F_EventScript_MomComesUpstairsFemale::
	setvar VAR_0x8008, LOCALID_PLAYERS_HOUSE_2F_MOM
	addobject VAR_0x8008
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomEntersFemale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PlayersHouse_2F_Text_HowDoYouLikeYourRoom, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomExitsFemale
	waitmovement 0
	return

PlayersHouse_2F_EventScript_CheckWallClock::
	incrementgamestat GAME_STAT_CHECKED_CLOCK
	fadescreen FADE_TO_BLACK
	special Special_ViewWallClock
	waitstate
	releaseall
	end

PlayersHouse_2F_EventScript_SetWallClock::
	fadescreen FADE_TO_BLACK
	special StartWallClock
	waitstate
	return

PlayersHouse_2F_Movement_MomEntersMale:
	delay_8
	walk_down
	walk_in_place_faster_left
	delay_16
	delay_8
	walk_left
	step_end

PlayersHouse_2F_Movement_MomExitsMale:
	walk_right
	walk_up
	delay_8
	step_end

PlayersHouse_2F_Movement_MomEntersFemale:
	delay_8
	walk_down
	walk_in_place_faster_right
	delay_16
	delay_8
	walk_right
	step_end

PlayersHouse_2F_Movement_MomExitsFemale:
	walk_left
	walk_up
	delay_8
	step_end

PlayersHouse_1F_EventScript_SetWatchedBroadcast::
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	releaseall
	end

PlayersHouse_1F_EventScript_PetalburgGymReportMale::
	applymovement VAR_0x8005, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call PlayersHouse_1F_EventScript_MomNoticeGymBroadcast
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForGymMale
	waitmovement 0
	playbgm MUS_ENCOUNTER_INTERVIEWER, FALSE
	msgbox PlayersHouse_1F_Text_MaybeDadWillBeOn, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomMakeRoomToSeeTVMale
	waitmovement 0
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerMoveToTVMale
	waitmovement 0
	call PlayersHouse_1F_EventScript_WatchGymBroadcast
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PlayersHouse_1F_Text_ItsOverWeMissedHim, MSGBOX_DEFAULT
	msgbox PlayersHouse_1F_Text_GoIntroduceYourselfNextDoor, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_1, 1
	applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomReturnToSeatMale
	waitmovement 0
	goto PlayersHouse_1F_EventScript_SetWatchedBroadcast
	end

PlayersHouse_1F_EventScript_PetalburgGymReportFemale::
	applymovement VAR_0x8005, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call PlayersHouse_1F_EventScript_MomNoticeGymBroadcast
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForGymFemale
	waitmovement 0
	playbgm MUS_ENCOUNTER_INTERVIEWER, FALSE
	msgbox PlayersHouse_1F_Text_MaybeDadWillBeOn, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomMakeRoomToSeeTVFemale
	waitmovement 0
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerMoveToTVFemale
	waitmovement 0
	call PlayersHouse_1F_EventScript_WatchGymBroadcast
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox PlayersHouse_1F_Text_ItsOverWeMissedHim, MSGBOX_DEFAULT
	msgbox PlayersHouse_1F_Text_GoIntroduceYourselfNextDoor, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_1, 1
	applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomReturnToSeatFemale
	waitmovement 0
	goto PlayersHouse_1F_EventScript_SetWatchedBroadcast
	end

PlayersHouse_1F_EventScript_MomNoticeGymBroadcast::
	playse SE_PIN
	applymovement VAR_0x8005, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8005, Common_Movement_Delay48
	waitmovement 0
	msgbox PlayersHouse_1F_Text_OhComeQuickly, MSGBOX_DEFAULT
	closemessage
	return

PlayersHouse_1F_EventScript_WatchGymBroadcast::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PlayersHouse_1F_Text_ReportFromPetalburgGym, MSGBOX_DEFAULT
	fadedefaultbgm
	special TurnOffTVScreen
	setflag FLAG_SYS_TV_HOME
	delay 35
	return

PlayersHouse_1F_Movement_MomApproachDadMale:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_MomApproachDadFemale:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerMale:
	walk_right
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerFemale:
	walk_left
	step_end

PlayersHouse_1F_Movement_MomNoticesLatiBroadcastMale:
	walk_in_place_faster_left
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	step_end

PlayersHouse_1F_Movement_MomNoticesLatiBroadcastFemale:
	walk_in_place_faster_right
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	delay_16
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerAfterTVMale:
	walk_up
	walk_left
	walk_left
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerAfterTVFemale:
	walk_up
	walk_right
	walk_right
	step_end

PlayersHouse_1F_Movement_MomMakeRoomToSeeTVMale:
	walk_left
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_MomMakeRoomToSeeTVFemale:
	walk_right
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_Movement_MomReturnToSeatMale:
	walk_left
	walk_down
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_MomReturnToSeatFemale:
	walk_right
	walk_down
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_EventScript_Mom::
	lock
	faceplayer
	goto_if_eq VAR_LITTLEROOT_HOUSES_STATE_MAY, 4, PlayersHouse_1F_EventScript_DontPushYourselfTooHard
	goto_if_eq VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 4, PlayersHouse_1F_EventScript_DontPushYourselfTooHard
	goto_if_set FLAG_HAS_MATCH_CALL, PlayersHouse_1F_EventScript_TryRegisterMom
	goto_if_set FLAG_RESCUED_BIRCH, PlayersHouse_1F_EventScript_MomHealsParty
	goto_if_eq VAR_TEMP_1, 1, PlayersHouse_1F_EventScript_SeeYouHoney
	goto_if_eq VAR_LITTLEROOT_INTRO_STATE, 7, PlayersHouse_1F_EventScript_DidYouMeetProfBirch
	call PlayersHouse_1F_EventScript_SayIsntItNiceInHere
	release
	end

PlayersHouse_1F_EventScript_DontPushYourselfTooHard::
	msgbox PlayersHouse_1F_Text_DontPushYourselfTooHard, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_TryRegisterMom::
	@ Heart & Soul: the Emerald AMULET COIN gift is dropped (its "already received" flag is not tracked here).
	goto_if_set FLAG_ENABLE_MOM_MATCH_CALL, PlayersHouse_1F_EventScript_PartnerGifts
	msgbox PlayersHouse_1F_Text_IsThatAPokenav, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox PlayersHouse_1F_Text_RegisteredMom, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_MOM_MATCH_CALL
	release
	end

PlayersHouse_1F_EventScript_CheckGiveAmuletCoin::
	goto_if_set FLAG_BADGE05_GET, PlayersHouse_1F_EventScript_TryGiveAmuletCoin
	goto PlayersHouse_1F_EventScript_MomHealsParty

PlayersHouse_1F_EventScript_TryGiveAmuletCoin::
	goto_if_set FLAG_RECEIVED_AMULET_COIN, PlayersHouse_1F_EventScript_MomHealsParty
	msgbox PlayersHouse_1F_Text_GotDadsBadgeHeresSomethingFromMom, MSGBOX_DEFAULT
	giveitem ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox PlayersHouse_1F_Text_DontPushYourselfTooHard, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_AMULET_COIN
	release
	end

PlayersHouse_1F_EventScript_MomHealsParty::
	specialvar VAR_RESULT, IsPokecenterChallengeActivated
	goto_if_eq VAR_RESULT, TRUE, PlayersHouse_1F_EventScript_MomHealsParty_PokecenterChallenge
	call PlayersHouse_1F_EventScript_SayYouShouldRestABit
	goto PlayersHouse_1F_EventScript_HealParty
	end


PlayersHouse_1F_EventScript_MomHealsParty_PokecenterChallenge::
	msgbox PlayersHouse_1F_Text_YouShouldRestABit_PokecenterChallenge, MSGBOX_DEFAULT
	closemessage
	end

PlayersHouse_1F_Text_YouShouldRestABit_PokecenterChallenge:
	.string "{PARTNER}: Sorry dear, you are playing\n"
	.string "with the POKéCENTER challenge!$"

PlayersHouse_1F_EventScript_SeeYouHoney::
	call PlayersHouse_1F_EventScript_SaySeeYouHoney
	release
	end

PlayersHouse_1F_EventScript_HealParty::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	incrementgamestat GAME_STAT_RESTED_AT_HOME
	call PlayersHouse_1F_EventScript_SayTakeCareHoney
	release
	end

PlayersHouse_1F_EventScript_DidYouMeetProfBirch::
	msgbox PlayersHouse_1F_Text_DidYouMeetProfBirch, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_Vigoroth1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
	msgbox PlayersHouse_1F_Text_Vigoroth1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_EventScript_Vigoroth2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
	msgbox PlayersHouse_1F_Text_Vigoroth2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_Movement_PlayerApproachTVForGymMale:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

PlayersHouse_1F_Movement_PlayerMoveToTVMale:
	walk_left
	step_end

PlayersHouse_1F_Movement_PlayerApproachTVForGymFemale:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

PlayersHouse_1F_Movement_PlayerMoveToTVFemale:
	walk_right
	step_end

PlayersHouse_1F_Movement_MovePlayerAwayFromDoor:
	walk_up
	step_end

PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV::
	lockall
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PlayersHouse_1F_EventScript_SetUpObjectEventVarsMale
	call_if_eq VAR_RESULT, FEMALE, PlayersHouse_1F_EventScript_SetUpObjectEventVarsFemale
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_PlayerEnterRoomMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_PlayerEnterRoomFemale
	applymovement VAR_0x8009, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement VAR_0x8009, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8009, Common_Movement_Delay48
	waitmovement 0
	delay 20
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_DadApproachPlayerMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_DadApproachPlayerFemale
	call PlayersHouse_1F_EventScript_SayTicketFromBrineyCameForYou
	giveitem ITEM_SS_TICKET
	msgbox PlayersHouse_1F_Text_PortsInSlateportLilycove, MSGBOX_DEFAULT
	closemessage
	delay 20
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomApproachDadMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomApproachDadFemale
	msgbox PlayersHouse_1F_Text_BetterGetBackToGym, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_DadExitsMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_DadExitsFemale
	playse SE_DOOR
	removeobject VAR_0x8009
	setflag FLAG_RECEIVED_SS_TICKET
	delay 30
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomApproachPlayerMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomApproachPlayerFemale
	delay 20
	call PlayersHouse_1F_EventScript_SayDadShouldStayLonger
	closemessage
	setflag FLAG_SYS_TV_LATIAS_LATIOS
	special TurnOnTVScreen
	delay 60
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastFemale
	msgbox PlayersHouse_1F_Text_IsThatABreakingStory, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_PlayerApproachTVForLatiMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_PlayerApproachTVForLatiFemale
	msgbox PlayersHouse_1F_Text_LatiEmergencyNewsFlash, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SYS_TV_LATIAS_LATIOS
	setflag FLAG_LATIOS_OR_LATIAS_ROAMING
	special TurnOffTVScreen
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVFemale
	msgbox PlayersHouse_1F_Text_WhatColorDidTheySay, MSGBOX_DEFAULT
	multichoice 22, 8, MULTI_TV_LATI, TRUE
	copyvar VAR_0x8004, VAR_RESULT
	special InitRoamer
	copyvar VAR_ROAMER_POKEMON, VAR_RESULT
	msgbox PlayersHouse_1F_Text_StillUnknownPokemon, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 4
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 4
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SoloPartnerLeaves
	releaseall
	end

@ Never called.
PlayersHouse_1F_EventScript_AirLatiBroadcast::
	setflag FLAG_SYS_TV_LATIAS_LATIOS
	return

PlayersHouse_1F_EventScript_SetUpObjectEventVarsMale::
	setvar VAR_0x8008, MALE
	setvar VAR_0x8009, LOCALID_PLAYERS_HOUSE_1F_DAD
	setvar VAR_0x800A, LOCALID_PLAYERS_HOUSE_1F_MOM
	return

PlayersHouse_1F_EventScript_SetUpObjectEventVarsFemale::
	setvar VAR_0x8008, FEMALE
	setvar VAR_0x8009, LOCALID_PLAYERS_HOUSE_1F_DAD
	setvar VAR_0x800A, LOCALID_PLAYERS_HOUSE_1F_MOM
	return

PlayersHouse_1F_EventScript_DadApproachPlayerMale::
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadApproachPlayerMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_DadApproachPlayerFemale::
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadApproachPlayerFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachDadMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachDadMale
	waitmovement 0
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadFaceMomMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachDadFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachDadFemale
	waitmovement 0
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadFaceMomFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_DadExitsMale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadExitsMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_DadExitsFemale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadExitsFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerEnterRoomMale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerEnterRoomMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerEnterRoomFemale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerEnterRoomFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerApproachTVForLatiMale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForLatiMale
	waitmovement 0
	applymovement VAR_0x800A, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerApproachTVForLatiFemale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForLatiFemale
	waitmovement 0
	applymovement VAR_0x800A, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerMale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerFemale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomNoticesLatiBroadcastMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomNoticesLatiBroadcastFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerAfterTVMale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerAfterTVFemale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_Movement_DadApproachPlayerMale:
	walk_right
	walk_right
	step_end

PlayersHouse_1F_Movement_DadApproachPlayerFemale:
	walk_left
	walk_left
	step_end

PlayersHouse_1F_Movement_DadFaceMomMale:
	face_left
	step_end

PlayersHouse_1F_Movement_DadFaceMomFemale:
	face_right
	step_end

PlayersHouse_1F_Movement_DadExitsMale:
	walk_down
	walk_right
	walk_down
	delay_8
	step_end

PlayersHouse_1F_Movement_DadExitsFemale:
	walk_down
	walk_left
	walk_down
	delay_8
	step_end

PlayersHouse_1F_Movement_PlayerEnterRoomMale:
	delay_16
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit:
	delay_8
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

PlayersHouse_1F_Movement_PlayerEnterRoomFemale:
	delay_16
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_PlayerApproachTVForLatiMale:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

PlayersHouse_1F_Movement_PlayerApproachTVForLatiFemale:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

EventScript_RunningShoesManual::
	msgbox PlayersHouse_1F_Text_RunningShoesManual, MSGBOX_SIGN
	end

@ Presents from the player's partner, one set per two Hoenn badges. Each set is given once. The flag is set
@ only after checking the bag has room for everything in the set, so nothing is lost to a full bag.
PlayersHouse_1F_EventScript_PartnerGifts::
	goto_if_unset FLAG_BADGE18_GET, PlayersHouse_1F_EventScript_MomHealsParty
	goto_if_set FLAG_PARTNER_GIFT_STONES_1, PlayersHouse_1F_EventScript_PartnerGifts2
	goto PlayersHouse_1F_EventScript_PartnerGiftStones1
	end

PlayersHouse_1F_EventScript_PartnerGifts2::
	goto_if_unset FLAG_BADGE20_GET, PlayersHouse_1F_EventScript_MomHealsParty
	goto_if_set FLAG_PARTNER_GIFT_STONES_2, PlayersHouse_1F_EventScript_PartnerGifts3
	goto PlayersHouse_1F_EventScript_PartnerGiftStones2
	end

PlayersHouse_1F_EventScript_PartnerGifts3::
	goto_if_unset FLAG_BADGE22_GET, PlayersHouse_1F_EventScript_MomHealsParty
	goto_if_set FLAG_PARTNER_GIFT_CANDY, PlayersHouse_1F_EventScript_PartnerGifts4
	goto PlayersHouse_1F_EventScript_PartnerGiftCandy
	end

PlayersHouse_1F_EventScript_PartnerGifts4::
	goto_if_unset FLAG_BADGE24_GET, PlayersHouse_1F_EventScript_MomHealsParty
	goto_if_set FLAG_PARTNER_GIFT_CAPSULE, PlayersHouse_1F_EventScript_MomHealsParty
	goto PlayersHouse_1F_EventScript_PartnerGiftCapsule
	end

PlayersHouse_1F_EventScript_PartnerGiftNoRoom::
	msgbox PlayersHouse_1F_Text_PartnerGiftNoRoom, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_PartnerGiftStones1::
	checkitemspace ITEM_FIRE_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_WATER_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_THUNDER_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_LEAF_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	setflag FLAG_PARTNER_GIFT_STONES_1
	msgbox PlayersHouse_1F_Text_PartnerGiftStones1, MSGBOX_DEFAULT
	giveitem ITEM_FIRE_STONE
	giveitem ITEM_WATER_STONE
	giveitem ITEM_THUNDER_STONE
	giveitem ITEM_LEAF_STONE
	giveitem ITEM_MOON_STONE
	goto PlayersHouse_1F_EventScript_PartnerGifts2
	end

PlayersHouse_1F_EventScript_PartnerGiftStones2::
	checkitemspace ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_SHINY_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_DUSK_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_DAWN_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_ICE_STONE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	setflag FLAG_PARTNER_GIFT_STONES_2
	msgbox PlayersHouse_1F_Text_PartnerGiftStones2, MSGBOX_DEFAULT
	giveitem ITEM_SUN_STONE
	giveitem ITEM_SHINY_STONE
	giveitem ITEM_DUSK_STONE
	giveitem ITEM_DAWN_STONE
	giveitem ITEM_ICE_STONE
	goto PlayersHouse_1F_EventScript_PartnerGifts3
	end

PlayersHouse_1F_EventScript_PartnerGiftCandy::
	checkitemspace ITEM_RARE_CANDY, 5
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_PP_MAX, 3
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	setflag FLAG_PARTNER_GIFT_CANDY
	msgbox PlayersHouse_1F_Text_PartnerGiftCandy, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 5
	giveitem ITEM_PP_MAX, 3
	goto PlayersHouse_1F_EventScript_PartnerGifts4
	end

PlayersHouse_1F_EventScript_PartnerGiftCapsule::
	checkitemspace ITEM_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	checkitemspace ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, PlayersHouse_1F_EventScript_PartnerGiftNoRoom
	setflag FLAG_PARTNER_GIFT_CAPSULE
	msgbox PlayersHouse_1F_Text_PartnerGiftCapsule, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_CAPSULE
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto PlayersHouse_1F_EventScript_MomHealsParty
	end

PlayersHouse_1F_Text_PartnerGiftNoRoom:
	.string "{PARTNER}: Oh, your BAG is full.\n"
	.string "I have a present for you, but there's\l"
	.string "no room to carry it.\p"
	.string "Make some space and come see me.$"

PlayersHouse_1F_Text_PartnerGiftStones1:
	.string "{PARTNER}: {PLAYER}, wait. I have\n"
	.string "something for you.\p"
	.string "I found these at a little shop while\n"
	.string "you were away. Odd, glowing stones.\p"
	.string "The shopkeeper said some POKéMON\n"
	.string "change when they touch them.$"

PlayersHouse_1F_Text_PartnerGiftStones2:
	.string "{PARTNER}: More stones!\p"
	.string "I kept an eye out for them while I\n"
	.string "was out. I like seeing what\l"
	.string "surprises you find.\p"
	.string "Here, these are for you.$"

PlayersHouse_1F_Text_PartnerGiftCandy:
	.string "{PARTNER}: Six BADGES. I wanted to do\n"
	.string "something to help.\p"
	.string "I saved up. Here, take these.\n"
	.string "Treat your team well.$"

PlayersHouse_1F_Text_PartnerGiftCapsule:
	.string "{PARTNER}: You did it, all of HOENN.\p"
	.string "I have one last present. I've been\n"
	.string "holding on to it for a long time.\p"
	.string "Something rare, for someone rare.$"

@ The player's own dog (GROWLITHE or HOUNDOUR, chosen during the time skip; VAR_OBJ_GFX_ID_D holds its overworld graphic).
@ After the Hoenn League it is shown evolved (ARCANINE / HOUNDOOM). The partner's cat (SKITTY for MAY, ZIGZAGOON for
@ BRENDAN, evolved to DELCATTY / LINOONE) uses VAR_OBJ_GFX_ID_F, rebuilt every time the house loads.
PlayersHouse_1F_EventScript_UpdatePets::
	call PlayersHouse_1F_EventScript_UpdatePetVisibility
	goto_if_unset FLAG_IS_HOENN_CHAMPION, PlayersHouse_1F_EventScript_UpdatePets_Cat
	goto_if_ne VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( GROWLITHE ), PlayersHouse_1F_EventScript_UpdatePets_NotGrowlithe
	setvar VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( ARCANINE )
	goto PlayersHouse_1F_EventScript_UpdatePets_Cat

PlayersHouse_1F_EventScript_UpdatePets_NotGrowlithe::
	goto_if_ne VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( HOUNDOUR ), PlayersHouse_1F_EventScript_UpdatePets_Cat
	setvar VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( HOUNDOOM )

@ The dog is the player's own: it is there once the time skip has chosen it, partner or not.
PlayersHouse_1F_EventScript_UpdatePetVisibility::
	setflag FLAG_HIDE_HOME_PET
	goto_if_eq VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( GROWLITHE ), PlayersHouse_1F_EventScript_ShowPet
	goto_if_eq VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( ARCANINE ), PlayersHouse_1F_EventScript_ShowPet
	goto_if_eq VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( HOUNDOUR ), PlayersHouse_1F_EventScript_ShowPet
	goto_if_eq VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( HOUNDOOM ), PlayersHouse_1F_EventScript_ShowPet
	return

PlayersHouse_1F_EventScript_ShowPet::
	clearflag FLAG_HIDE_HOME_PET
	return

PlayersHouse_1F_EventScript_UpdatePets_Cat::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, PlayersHouse_1F_EventScript_UpdatePets_Zigzagoon
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SPECIES ( SKITTY )
	goto_if_unset FLAG_IS_HOENN_CHAMPION, PlayersHouse_1F_EventScript_UpdatePets_Done
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SPECIES ( DELCATTY )
	return

PlayersHouse_1F_EventScript_UpdatePets_Zigzagoon::
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SPECIES ( ZIGZAGOON )
	goto_if_unset FLAG_IS_HOENN_CHAMPION, PlayersHouse_1F_EventScript_UpdatePets_Done
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SPECIES ( LINOONE )

PlayersHouse_1F_EventScript_UpdatePets_Done::
	return

@ The cat belongs to the partner, so it is absent on the solo path.
PlayersHouse_1F_EventScript_HideCat::
	setflag FLAG_HIDE_HOME_PARTNER_CAT
	return

PlayersHouse_1F_EventScript_ShowCat::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_HideCat
	clearflag FLAG_HIDE_HOME_PARTNER_CAT
	return

PlayersHouse_1F_EventScript_Pet::
	lock
	faceplayer
	goto_if_eq VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( HOUNDOUR ), PlayersHouse_1F_EventScript_PetHoundour
	goto_if_eq VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( HOUNDOOM ), PlayersHouse_1F_EventScript_PetHoundoom
	goto_if_eq VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_SPECIES ( ARCANINE ), PlayersHouse_1F_EventScript_PetArcanine
	playmoncry SPECIES_GROWLITHE, 0
	msgbox PlayersHouse_1F_Text_PetGrowlithe, MSGBOX_DEFAULT
	waitmoncry
	goto PlayersHouse_1F_EventScript_PetRest

PlayersHouse_1F_EventScript_PetArcanine::
	playmoncry SPECIES_ARCANINE, 0
	msgbox PlayersHouse_1F_Text_PetArcanine, MSGBOX_DEFAULT
	waitmoncry
	goto PlayersHouse_1F_EventScript_PetRest

PlayersHouse_1F_EventScript_PetHoundour::
	playmoncry SPECIES_HOUNDOUR, 0
	msgbox PlayersHouse_1F_Text_PetHoundour, MSGBOX_DEFAULT
	waitmoncry
	goto PlayersHouse_1F_EventScript_PetRest

PlayersHouse_1F_EventScript_PetHoundoom::
	playmoncry SPECIES_HOUNDOOM, 0
	msgbox PlayersHouse_1F_Text_PetHoundoom, MSGBOX_DEFAULT
	waitmoncry
	goto PlayersHouse_1F_EventScript_PetRest

@ On the solo path nobody at home heals the party, so the player's own dog stands in for it.
PlayersHouse_1F_EventScript_PetRest::
	goto_if_unset FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_PetRestDone
	specialvar VAR_RESULT, IsPokecenterChallengeActivated
	goto_if_eq VAR_RESULT, TRUE, PlayersHouse_1F_EventScript_PetRestDone
	msgbox PlayersHouse_1F_Text_PetRest, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	incrementgamestat GAME_STAT_RESTED_AT_HOME
	msgbox PlayersHouse_1F_Text_PetRested, MSGBOX_DEFAULT

PlayersHouse_1F_EventScript_PetRestDone::
	release
	end

PlayersHouse_1F_Text_PetRest:
	.string "Curling up by the fire with your pet\n"
	.string "is the best way to rest.\p"
	.string "You and your POKéMON take a long,\n"
	.string "quiet break.$"

PlayersHouse_1F_Text_PetRested:
	.string "Your POKéMON look fully rested!$"

PlayersHouse_1F_EventScript_PartnerCat::
	lock
	faceplayer
	goto_if_eq VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SPECIES ( ZIGZAGOON ), PlayersHouse_1F_EventScript_CatZigzagoon
	goto_if_eq VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SPECIES ( LINOONE ), PlayersHouse_1F_EventScript_CatLinoone
	goto_if_eq VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SPECIES ( DELCATTY ), PlayersHouse_1F_EventScript_CatDelcatty
	playmoncry SPECIES_SKITTY, 0
	msgbox PlayersHouse_1F_Text_CatSkitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_EventScript_CatDelcatty::
	playmoncry SPECIES_DELCATTY, 0
	msgbox PlayersHouse_1F_Text_CatDelcatty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_EventScript_CatZigzagoon::
	playmoncry SPECIES_ZIGZAGOON, 0
	msgbox PlayersHouse_1F_Text_CatZigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_EventScript_CatLinoone::
	playmoncry SPECIES_LINOONE, 0
	msgbox PlayersHouse_1F_Text_CatLinoone, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_Text_PetGrowlithe:
	.string "Your GROWLITHE bounds over, tail\n"
	.string "going a mile a minute.\p"
	.string "It has been waiting by the door\n"
	.string "all day.$"

PlayersHouse_1F_Text_PetArcanine:
	.string "Your ARCANINE trots over and presses\n"
	.string "against your leg.\p"
	.string "It has grown so much since the\n"
	.string "days of the long journey.$"

PlayersHouse_1F_Text_PetHoundour:
	.string "Your HOUNDOUR circles you, then\n"
	.string "gives a sharp, happy bark.\p"
	.string "It guards the house like it owns\n"
	.string "the place.$"

PlayersHouse_1F_Text_PetHoundoom:
	.string "Your HOUNDOOM leans against you,\n"
	.string "warm as a hearth.\p"
	.string "It has grown so much since the\n"
	.string "days of the long journey.$"

PlayersHouse_1F_Text_CatSkitty:
	.string "Your partner's SKITTY chases its own\n"
	.string "tail, then flops at your feet.$"

PlayersHouse_1F_Text_CatDelcatty:
	.string "Your partner's DELCATTY glides over\n"
	.string "and rubs against your leg.\p"
	.string "It has grown into quite the\n"
	.string "elegant housecat.$"

PlayersHouse_1F_Text_CatZigzagoon:
	.string "Your partner's ZIGZAGOON zigzags\n"
	.string "around your ankles.$"

PlayersHouse_1F_Text_CatLinoone:
	.string "Your partner's LINOONE streaks past\n"
	.string "and skids to a stop at your feet.\p"
	.string "It has grown fast since the\n"
	.string "long journey began.$"

@ Solo path (FLAG_PARTNER_DECLINED): the partner is a friend helping with moving day, so the spouse-style lines
@ are swapped for friendly ones. Each helper picks the right text and returns to the calling script.
PlayersHouse_1F_EventScript_SayIsntItNiceInHere::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayIsntItNiceInHere_Friend
	msgbox PlayersHouse_1F_Text_IsntItNiceInHere, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayIsntItNiceInHere_Friend::
	msgbox PlayersHouse_1F_Text_FriendIsntItNiceInHere, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayMoversPokemonGoSetClock::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayMoversPokemonGoSetClock_Friend
	msgbox PlayersHouse_1F_Text_MoversPokemonGoSetClock, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayMoversPokemonGoSetClock_Friend::
	msgbox PlayersHouse_1F_Text_FriendMoversPokemonGoSetClock, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayArentYouInterestedInRoom::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayArentYouInterestedInRoom_Friend
	msgbox PlayersHouse_1F_Text_ArentYouInterestedInRoom, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayArentYouInterestedInRoom_Friend::
	msgbox PlayersHouse_1F_Text_FriendArentYouInterestedInRoom, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SaySeeYouHoney::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SaySeeYouHoney_Friend
	msgbox PlayersHouse_1F_Text_SeeYouHoney, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SaySeeYouHoney_Friend::
	msgbox PlayersHouse_1F_Text_FriendSeeYouHoney, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayYouShouldRestABit::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayYouShouldRestABit_Friend
	msgbox PlayersHouse_1F_Text_YouShouldRestABit, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayYouShouldRestABit_Friend::
	msgbox PlayersHouse_1F_Text_FriendYouShouldRestABit, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayTakeCareHoney::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayTakeCareHoney_Friend
	msgbox PlayersHouse_1F_Text_TakeCareHoney, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayTakeCareHoney_Friend::
	msgbox PlayersHouse_1F_Text_FriendTakeCareHoney, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayTicketFromBrineyCameForYou::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayTicketFromBrineyCameForYou_Friend
	msgbox PlayersHouse_1F_Text_TicketFromBrineyCameForYou, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayTicketFromBrineyCameForYou_Friend::
	msgbox PlayersHouse_1F_Text_FriendTicketFromBrineyCameForYou, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayDadShouldStayLonger::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayDadShouldStayLonger_Friend
	msgbox PlayersHouse_1F_Text_DadShouldStayLonger, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayDadShouldStayLonger_Friend::
	msgbox PlayersHouse_1F_Text_FriendDadShouldStayLonger, MSGBOX_DEFAULT
	return

@ Moving day ends. The friend heads off (Mom is on her way to PETALBURG, the friend to a JOHTO challenge of their own)
@ and leaves an AMULET COIN as a housewarming present. The player's house is then theirs alone.
PlayersHouse_1F_EventScript_SoloPartnerLeaves::
	delay 20
	msgbox PlayersHouse_1F_Text_FriendFarewell, MSGBOX_DEFAULT
	giveitem ITEM_AMULET_COIN
	setflag FLAG_RECEIVED_AMULET_COIN
	msgbox PlayersHouse_1F_Text_FriendFarewell2, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	removeobject VAR_0x800A
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_HidePartnerMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_HidePartnerFemale
	delay 30
	releaseall
	end

PlayersHouse_1F_EventScript_HidePartnerMale::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	return

PlayersHouse_1F_EventScript_HidePartnerFemale::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	return

PlayersHouse_1F_EventScript_SayGoSetTheClock::
	goto_if_set FLAG_PARTNER_DECLINED, PlayersHouse_1F_EventScript_SayGoSetTheClock_Friend
	msgbox PlayersHouse_1F_Text_GoSetTheClock, MSGBOX_DEFAULT
	return

PlayersHouse_1F_EventScript_SayGoSetTheClock_Friend::
	msgbox PlayersHouse_1F_Text_FriendGoSetTheClock, MSGBOX_DEFAULT
	return
