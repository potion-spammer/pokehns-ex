EverGrandeCity_HallOfFame_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_HallOfFame_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_HallOfFame_OnWarp
	.byte 0

EverGrandeCity_HallOfFame_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_HallOfFame_EventScript_TurnPlayerNorth
	.2byte 0

EverGrandeCity_HallOfFame_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_HallOfFame_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_HallOfFame_EventScript_EnterHallOfFame
	.2byte 0

EverGrandeCity_HallOfFame_EventScript_EnterHallOfFame::
	lockall
	applymovement LOCALID_HALL_OF_FAME_WALLACE, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame1
	applymovement LOCALID_PLAYER, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame1
	waitmovement 0
	applymovement LOCALID_HALL_OF_FAME_WALLACE, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call EverGrandeCity_HallOfFame_Speech1
	closemessage
	applymovement LOCALID_HALL_OF_FAME_WALLACE, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame2
	applymovement LOCALID_PLAYER, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame2
	waitmovement 0
	delay 20
	applymovement LOCALID_HALL_OF_FAME_WALLACE, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call EverGrandeCity_HallOfFame_Speech2
	closemessage
	applymovement LOCALID_HALL_OF_FAME_WALLACE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD
	delay 40
	setvar VAR_TEMP_1, 1
	call EverGrandeCity_HallOfFame_EventScript_SetGameClearFlags
	setflag FLAG_IS_HOENN_CHAMPION
	call EverGrandeCity_HallOfFame_EventScript_ChampionTickets
	call EverGrandeCity_HallOfFame_EventScript_Epilogue
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, EverGrandeCity_HallOfFame_EventScript_GameClearMale
	goto_if_eq VAR_RESULT, FEMALE, EverGrandeCity_HallOfFame_EventScript_GameClearFemale
	end

EverGrandeCity_HallOfFame_EventScript_GameClearMale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	waitstate
	releaseall
	end

EverGrandeCity_HallOfFame_EventScript_GameClearFemale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	waitstate
	releaseall
	end

EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame1:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame2:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EverGrandeCity_HallOfFame_Text_HereWeHonorLeagueChampions:
	.string "WALLACE: This room…\p"
	.string "This is where we keep records of\n"
	.string "POKéMON that prevailed through\l"
	.string "harsh battles.\p"
	.string "It is here that the LEAGUE CHAMPIONS\n"
	.string "are honored.$"

EverGrandeCity_HallOfFame_Text_LetsRecordYouAndYourPartnersNames:
	.string "WALLACE: Come on, let's record your\n"
	.string "name as a TRAINER who triumphed over\l"
	.string "the POKéMON LEAGUE, and the names of\l"
	.string "the partners who battled with you.$"


@ HOENN champion reward: the remaining event tickets, so every event POKeMON is reachable.
EverGrandeCity_HallOfFame_EventScript_ChampionTickets::
	@ Only speak up when a ticket is actually missing (repeat runs under a visiting champion skip this).
	checkitem ITEM_EON_TICKET
	goto_if_eq VAR_RESULT, FALSE, EverGrandeCity_HallOfFame_EventScript_TicketsSpeak
	checkitem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, EverGrandeCity_HallOfFame_EventScript_TicketsSpeak
	return

EverGrandeCity_HallOfFame_EventScript_TicketsSpeak::
	call EverGrandeCity_HallOfFame_WhoIsHere
	goto_if_eq VAR_RESULT, 1, EverGrandeCity_HallOfFame_TicketsSteven
	goto_if_eq VAR_RESULT, 2, EverGrandeCity_HallOfFame_TicketsPartner
	goto_if_eq VAR_RESULT, 3, EverGrandeCity_HallOfFame_TicketsExRival
	msgbox EverGrandeCity_HallOfFame_Text_ChampionTickets, MSGBOX_DEFAULT
	goto EverGrandeCity_HallOfFame_EventScript_TicketsGive

EverGrandeCity_HallOfFame_TicketsSteven::
	msgbox EverGrandeCity_HallOfFame_Text_TicketsSteven, MSGBOX_DEFAULT
	goto EverGrandeCity_HallOfFame_EventScript_TicketsGive

EverGrandeCity_HallOfFame_TicketsPartner::
	msgbox EverGrandeCity_HallOfFame_Text_TicketsPartner, MSGBOX_DEFAULT
	goto EverGrandeCity_HallOfFame_EventScript_TicketsGive

EverGrandeCity_HallOfFame_TicketsExRival::
	msgbox EverGrandeCity_HallOfFame_Text_TicketsExRival, MSGBOX_DEFAULT

EverGrandeCity_HallOfFame_EventScript_TicketsGive::
	checkitem ITEM_EON_TICKET
	goto_if_eq VAR_RESULT, FALSE, EverGrandeCity_HallOfFame_EventScript_GiveEonTicket
EverGrandeCity_HallOfFame_EventScript_CheckMysticTicket::
	checkitem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, EverGrandeCity_HallOfFame_EventScript_GiveMysticTicket
	closemessage
	return

EverGrandeCity_HallOfFame_EventScript_GiveEonTicket::
	giveitem ITEM_EON_TICKET
	setflag FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
	goto EverGrandeCity_HallOfFame_EventScript_CheckMysticTicket

EverGrandeCity_HallOfFame_EventScript_GiveMysticTicket::
	giveitem ITEM_MYSTIC_TICKET
	setflag FLAG_ENABLE_SHIP_NAVEL_ROCK
	closemessage
	return

EverGrandeCity_HallOfFame_Text_ChampionTickets:
	.string "WALLACE: One more thing, {PLAYER}.\p"
	.string "The world is full of places that\n"
	.string "only a CHAMPION may visit.\p"
	.string "Please take these tickets with my\n"
	.string "thanks.$"

@ A short epilogue before the credits roll. Repeat runs get a shorter line.
EverGrandeCity_HallOfFame_EventScript_Epilogue::
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, EverGrandeCity_HallOfFame_EventScript_EpilogueFull
	return

EverGrandeCity_HallOfFame_EventScript_EpilogueFull::
	msgbox EverGrandeCity_HallOfFame_Text_EpilogueA, MSGBOX_DEFAULT
	goto_if_set FLAG_PARTNER_DECLINED, EverGrandeCity_HallOfFame_EventScript_EpilogueSolo
	msgbox EverGrandeCity_HallOfFame_Text_EpilogueTogether, MSGBOX_DEFAULT
	goto EverGrandeCity_HallOfFame_EventScript_EpilogueEnd

EverGrandeCity_HallOfFame_EventScript_EpilogueSolo::
	msgbox EverGrandeCity_HallOfFame_Text_EpilogueSolo, MSGBOX_DEFAULT

EverGrandeCity_HallOfFame_EventScript_EpilogueEnd::
	msgbox EverGrandeCity_HallOfFame_Text_EpilogueB, MSGBOX_DEFAULT
	closemessage
	return

EverGrandeCity_HallOfFame_Text_EpilogueA:
	.string "A journey that began in a small\n"
	.string "town in JOHTO had carried {PLAYER}\l"
	.string "across three regions.\p"
	.string "Six years, twenty-four badges, and\n"
	.string "more friends than could be counted.$"

EverGrandeCity_HallOfFame_Text_EpilogueTogether:
	.string "Back in LITTLEROOT, a house was\n"
	.string "waiting, and someone special was\l"
	.string "waiting inside it.\p"
	.string "Whatever came next, {PLAYER} would\n"
	.string "not be facing it alone.$"

EverGrandeCity_HallOfFame_Text_EpilogueSolo:
	.string "Back in LITTLEROOT, the house was\n"
	.string "quiet, but the road was full of\l"
	.string "friends and rivals.\p"
	.string "Whatever came next, {PLAYER} had\n"
	.string "a whole world of allies.$"

EverGrandeCity_HallOfFame_Text_EpilogueB:
	.string "But the gyms of JOHTO, KANTO and\n"
	.string "HOENN would soon reopen, and\l"
	.string "every legend was still out there.\p"
	.string "The story of the CHAMPION was far\n"
	.string "from over.$"

@ The object here wears the champion's sprite (VAR_OBJ_GFX_ID_E, set when the Champions Room loaded). The partner and the
@ HOENN rival share the MAY/BRENDAN sprites: the partner is the opposite gender of the player, the rival the same.
@ VAR_RESULT: 0 WALLACE, 1 STEVEN, 2 the partner, 3 the HOENN rival.
EverGrandeCity_HallOfFame_WhoIsHere::
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_STEVEN_HNS, EverGrandeCity_HallOfFame_WhoSteven
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, EverGrandeCity_HallOfFame_WhoMalePlayer
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BRENDAN_NORMAL, EverGrandeCity_HallOfFame_WhoPartner
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_MAY_NORMAL, EverGrandeCity_HallOfFame_WhoExRival
	setvar VAR_RESULT, 0
	return

EverGrandeCity_HallOfFame_WhoMalePlayer::
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_MAY_NORMAL, EverGrandeCity_HallOfFame_WhoPartner
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BRENDAN_NORMAL, EverGrandeCity_HallOfFame_WhoExRival
	setvar VAR_RESULT, 0
	return

EverGrandeCity_HallOfFame_WhoSteven::
	setvar VAR_RESULT, 1
	return

EverGrandeCity_HallOfFame_WhoPartner::
	setvar VAR_RESULT, 2
	return

EverGrandeCity_HallOfFame_WhoExRival::
	setvar VAR_RESULT, 3
	return

EverGrandeCity_HallOfFame_Speech1::
	call EverGrandeCity_HallOfFame_WhoIsHere
	goto_if_eq VAR_RESULT, 1, EverGrandeCity_HallOfFame_Speech1Steven
	goto_if_eq VAR_RESULT, 2, EverGrandeCity_HallOfFame_Speech1Partner
	goto_if_eq VAR_RESULT, 3, EverGrandeCity_HallOfFame_Speech1ExRival
	msgbox EverGrandeCity_HallOfFame_Text_HereWeHonorLeagueChampions, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Speech1Steven::
	msgbox EverGrandeCity_HallOfFame_Text_Speech1Steven, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Speech1Partner::
	msgbox EverGrandeCity_HallOfFame_Text_Speech1Partner, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Speech1ExRival::
	msgbox EverGrandeCity_HallOfFame_Text_Speech1ExRival, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Speech2::
	call EverGrandeCity_HallOfFame_WhoIsHere
	goto_if_eq VAR_RESULT, 1, EverGrandeCity_HallOfFame_Speech2Steven
	goto_if_eq VAR_RESULT, 2, EverGrandeCity_HallOfFame_Speech2Partner
	goto_if_eq VAR_RESULT, 3, EverGrandeCity_HallOfFame_Speech2ExRival
	msgbox EverGrandeCity_HallOfFame_Text_LetsRecordYouAndYourPartnersNames, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Speech2Steven::
	msgbox EverGrandeCity_HallOfFame_Text_Speech2Steven, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Speech2Partner::
	msgbox EverGrandeCity_HallOfFame_Text_Speech2Partner, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Speech2ExRival::
	msgbox EverGrandeCity_HallOfFame_Text_Speech2ExRival, MSGBOX_DEFAULT
	return

EverGrandeCity_HallOfFame_Text_Speech1Steven:
	.string "STEVEN: This room…\p"
	.string "I have collected stones as old as\n"
	.string "the world itself, but the records\l"
	.string "kept here are younger and brighter.\p"
	.string "Every POKéMON that prevailed is\n"
	.string "remembered in this hall.$"

EverGrandeCity_HallOfFame_Text_Speech2Steven:
	.string "STEVEN: Come, {PLAYER}. Let us record\n"
	.string "your name, and the names of the\l"
	.string "partners who battled with you.\p"
	.string "Of every treasure I have gathered,\n"
	.string "this record is the one I would most\l"
	.string "like to keep.$"

EverGrandeCity_HallOfFame_Text_Speech1Partner:
	.string "{PARTNER}: So this is the HALL OF FAME.\p"
	.string "I held the seat for a season, and I\n"
	.string "still get chills in here.\p"
	.string "All the POKéMON that prevailed\n"
	.string "through harsh battles…and you're\l"
	.string "about to join them.$"

EverGrandeCity_HallOfFame_Text_Speech2Partner:
	.string "{PARTNER}: Come on, {PLAYER}. Let's record\n"
	.string "your name, and the names of the\l"
	.string "partners who battled with you.\p"
	.string "I'm proud of you. Really.$"

EverGrandeCity_HallOfFame_Text_Speech1ExRival:
	.string "{EXRIVAL}: Huh. So this is the HALL OF\n"
	.string "FAME. I only ever saw it on TV.\l"
	.string "It's bigger than I thought.\p"
	.string "This is where the real CHAMPIONS are\n"
	.string "honored…and you keep ending up in\l"
	.string "it. Annoying.$"

EverGrandeCity_HallOfFame_Text_Speech2ExRival:
	.string "{EXRIVAL}: Fine. Let's record your name,\n"
	.string "{PLAYER}, and your partners' names too.\p"
	.string "Don't get used to me being nice.\n"
	.string "Next time, MY name goes on that\l"
	.string "wall first!$"

EverGrandeCity_HallOfFame_Text_TicketsSteven:
	.string "STEVEN: One more thing, {PLAYER}.\p"
	.string "Some places in this world only a\n"
	.string "CHAMPION may visit. Please take these\l"
	.string "tickets, with my compliments.$"

EverGrandeCity_HallOfFame_Text_TicketsPartner:
	.string "{PARTNER}: One more thing, {PLAYER}.\p"
	.string "Champions get access to a couple of\n"
	.string "special places. Take these. Then you\l"
	.string "can show me around.$"

EverGrandeCity_HallOfFame_Text_TicketsExRival:
	.string "{EXRIVAL}: Here. The LEAGUE told me to\n"
	.string "give you these tickets. Don't make a\l"
	.string "big deal out of it.$"
