@ ---- THE FINAL BATTLE vs GIOVANNI: two double battles, with an ally of the player's choosing ----
@ Call FinalBattle_Run. On return VAR_TEMP_F is 1 if both phases were won, 0 if the player backed out.
@ (A loss whites out as usual.) VAR_TEMP_E holds the chosen ally's PARTNER_*_FINAL_HNS id, or 0 for solo.

	.macro final_multi trainer:req, lose:req, after:req
	goto_if_eq VAR_TEMP_E, PARTNER_STEVEN_FINAL_HNS, FinalMulti_Steven_\@
	goto_if_eq VAR_TEMP_E, PARTNER_GREEN_FINAL_HNS, FinalMulti_Green_\@
	goto_if_eq VAR_TEMP_E, PARTNER_MAY_FIRE_FINAL_HNS, FinalMulti_MayFire_\@
	goto_if_eq VAR_TEMP_E, PARTNER_MAY_WATER_FINAL_HNS, FinalMulti_MayWater_\@
	goto_if_eq VAR_TEMP_E, PARTNER_MAY_GRASS_FINAL_HNS, FinalMulti_MayGrass_\@
	goto_if_eq VAR_TEMP_E, PARTNER_BRENDAN_FIRE_FINAL_HNS, FinalMulti_BrendanFire_\@
	goto_if_eq VAR_TEMP_E, PARTNER_BRENDAN_WATER_FINAL_HNS, FinalMulti_BrendanWater_\@
	multi_2_vs_1 \trainer, \lose, PARTNER_BRENDAN_GRASS_FINAL_HNS
	goto \after
FinalMulti_Steven_\@:
	multi_2_vs_1 \trainer, \lose, PARTNER_STEVEN_FINAL_HNS
	goto \after
FinalMulti_Green_\@:
	multi_2_vs_1 \trainer, \lose, PARTNER_GREEN_FINAL_HNS
	goto \after
FinalMulti_MayFire_\@:
	multi_2_vs_1 \trainer, \lose, PARTNER_MAY_FIRE_FINAL_HNS
	goto \after
FinalMulti_MayWater_\@:
	multi_2_vs_1 \trainer, \lose, PARTNER_MAY_WATER_FINAL_HNS
	goto \after
FinalMulti_MayGrass_\@:
	multi_2_vs_1 \trainer, \lose, PARTNER_MAY_GRASS_FINAL_HNS
	goto \after
FinalMulti_BrendanFire_\@:
	multi_2_vs_1 \trainer, \lose, PARTNER_BRENDAN_FIRE_FINAL_HNS
	goto \after
FinalMulti_BrendanWater_\@:
	multi_2_vs_1 \trainer, \lose, PARTNER_BRENDAN_WATER_FINAL_HNS
	goto \after
	.endm

FinalBattle_Run::
	setvar VAR_TEMP_F, 0
	msgbox FinalBattle_Text_WhoComes, MSGBOX_DEFAULT
	dynmultipush FinalBattle_Text_Solo, 0
	goto_if_unset FLAG_PARTNER_MOVED_IN, FinalBattle_SkipPartnerOption
	dynmultipush FinalBattle_Text_Partner, 1
FinalBattle_SkipPartnerOption::
	dynmultipush FinalBattle_Text_Steven, 2
	dynmultipush FinalBattle_Text_Green, 3
	dynmultipush FinalBattle_Text_NotYet, 5
	dynmultistack 0, 0, FALSE, 5, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, FinalBattle_ChooseSolo
	case 1, FinalBattle_ChoosePartner
	case 2, FinalBattle_ChooseSteven
	case 3, FinalBattle_ChooseGreen
	case 5, FinalBattle_NotYet
	goto FinalBattle_NotYet

FinalBattle_NotYet::
	msgbox FinalBattle_Text_NotYetReply, MSGBOX_DEFAULT
	setvar VAR_TEMP_F, 0
	return

FinalBattle_ChooseSolo::
	setvar VAR_TEMP_E, 0
	msgbox FinalBattle_Text_GoSolo, MSGBOX_DEFAULT
	goto FinalBattle_Phase1

FinalBattle_ChooseSteven::
	setvar VAR_TEMP_E, PARTNER_STEVEN_FINAL_HNS
	msgbox FinalBattle_Text_StevenJoins, MSGBOX_DEFAULT
	goto FinalBattle_Phase1

FinalBattle_ChooseGreen::
	setvar VAR_TEMP_E, PARTNER_GREEN_FINAL_HNS
	msgbox FinalBattle_Text_GreenJoins, MSGBOX_DEFAULT
	goto FinalBattle_Phase1

FinalBattle_ChoosePartner::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, FinalBattle_PartnerJoinsMay
	msgbox FinalBattle_Text_PartnerJoinsBrendan, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, FinalBattle_PartnerMay
	setvar VAR_TEMP_E, PARTNER_BRENDAN_GRASS_FINAL_HNS
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, FinalBattle_PartnerBrendanFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, FinalBattle_PartnerBrendanWater
	goto FinalBattle_Phase1

FinalBattle_PartnerBrendanFire::
	setvar VAR_TEMP_E, PARTNER_BRENDAN_FIRE_FINAL_HNS
	goto FinalBattle_Phase1

FinalBattle_PartnerBrendanWater::
	setvar VAR_TEMP_E, PARTNER_BRENDAN_WATER_FINAL_HNS
	goto FinalBattle_Phase1

FinalBattle_PartnerMay::
	setvar VAR_TEMP_E, PARTNER_MAY_GRASS_FINAL_HNS
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, FinalBattle_PartnerMayFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, FinalBattle_PartnerMayWater
	goto FinalBattle_Phase1

FinalBattle_PartnerMayFire::
	setvar VAR_TEMP_E, PARTNER_MAY_FIRE_FINAL_HNS
	goto FinalBattle_Phase1

FinalBattle_PartnerMayWater::
	setvar VAR_TEMP_E, PARTNER_MAY_WATER_FINAL_HNS
	goto FinalBattle_Phase1

@ ---- phase 1: GIOVANNI and his VIRIDIAN GYM team ----
FinalBattle_Phase1::
	goto_if_eq VAR_TEMP_E, 0, FinalBattle_Phase1Solo
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_eq VAR_RESULT, 0, FinalBattle_Phase1
	final_multi TRAINER_GIOVANNI_FINAL_1, FinalBattle_Text_Phase1Defeat, FinalBattle_Phase1Done

FinalBattle_Phase1Solo::
	cleartrainerflag TRAINER_GIOVANNI_FINAL_1
	trainerbattle_double TRAINER_GIOVANNI_FINAL_1, FinalBattle_Text_Phase1Intro, FinalBattle_Text_Phase1Defeat, FinalBattle_Text_NeedTwo
	goto_if_defeated TRAINER_GIOVANNI_FINAL_1, FinalBattle_Between
	goto FinalBattle_ReplayLostSolo

FinalBattle_Phase1Done::
	switch VAR_RESULT
	case 1, FinalBattle_Phase1Won
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

FinalBattle_Phase1Won::
	special LoadPlayerParty
	goto FinalBattle_Between

FinalBattle_Between::
	special HealPlayerParty
	msgbox FinalBattle_Text_Between, MSGBOX_DEFAULT
	closemessage
	goto FinalBattle_Phase2

@ ---- phase 2: the legendaries answer ----
FinalBattle_Phase2::
	goto_if_eq VAR_TEMP_E, 0, FinalBattle_Phase2Solo
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_eq VAR_RESULT, 0, FinalBattle_Phase2
	final_multi TRAINER_GIOVANNI_FINAL_2, FinalBattle_Text_Phase2Defeat, FinalBattle_Phase2Done

FinalBattle_Phase2Solo::
	cleartrainerflag TRAINER_GIOVANNI_FINAL_2
	trainerbattle_double TRAINER_GIOVANNI_FINAL_2, FinalBattle_Text_Phase2Intro, FinalBattle_Text_Phase2Defeat, FinalBattle_Text_NeedTwo
	goto_if_defeated TRAINER_GIOVANNI_FINAL_2, FinalBattle_AllWon
	goto FinalBattle_ReplayLostSolo

FinalBattle_Phase2Done::
	switch VAR_RESULT
	case 1, FinalBattle_Phase2Won
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

FinalBattle_Phase2Won::
	special LoadPlayerParty
	goto FinalBattle_AllWon

FinalBattle_AllWon::
	setvar VAR_TEMP_F, 1
	return

@ ---- GREEN's replay (ArceOS recording): your current team against the same Giovanni teams, solo, his levels shifted
@ up to yours (ReplayGetLevelDelta). Nothing counts: no EXP (FLAG_DISABLE_EXP_GAIN), no prize money and no whiteout
@ (FLAG_FINAL_REPLAY, see Cmd_getmoneyreward and B_FLAG_NO_WHITEOUT). VAR_TEMP_F is 1 when both phases were won. ----
FinalBattle_Replay::
	setflag FLAG_FINAL_REPLAY
	setflag FLAG_DISABLE_EXP_GAIN
	setvar VAR_TEMP_E, 0
	setvar VAR_TEMP_F, 0
	call FinalBattle_Phase1
	clearflag FLAG_FINAL_REPLAY
	clearflag FLAG_DISABLE_EXP_GAIN
	special HealPlayerParty
	return

FinalBattle_ReplayLostSolo::
	special HealPlayerParty
	setvar VAR_TEMP_F, 0
	return

FinalBattle_Text_WhoComes:
	.string "Who will stand beside you?$"

FinalBattle_Text_Solo:
	.string "Go alone$"

FinalBattle_Text_Partner:
	.string "Your partner$"

FinalBattle_Text_Steven:
	.string "STEVEN$"

FinalBattle_Text_Green:
	.string "GREEN$"

FinalBattle_Text_NotYet:
	.string "Not yet$"

FinalBattle_Text_NotYetReply:
	.string "GIOVANNI: Take your time.\n"
	.string "The world will still be mine\l"
	.string "afterward.$"

FinalBattle_Text_GoSolo:
	.string "You step forward alone. The water\n"
	.string "and the sky hold their breath.$"

FinalBattle_PartnerJoinsMay::
	msgbox FinalBattle_Text_PartnerJoinsMay, MSGBOX_DEFAULT
	goto FinalBattle_PartnerMay

FinalBattle_Text_PartnerJoins:
	.string "{PARTNER}: I'm here, {PLAYER}.\n"
	.string "Did you really think I'd let you\l"
	.string "do this alone?$"

FinalBattle_Text_PartnerJoinsMay:
	.string "MAY: I'm here, {PLAYER}. My hair is a\n"
	.string "disaster and I do not care.\p"
	.string "Did you really think I'd let you do\n"
	.string "this alone?$"

FinalBattle_Text_PartnerJoinsBrendan:
	.string "BRENDAN: I'm here, {PLAYER}. I ran the\n"
	.string "whole ridge road to get here.\p"
	.string "Did you really think I'd let you do\n"
	.string "this alone?$"

FinalBattle_Text_StevenJoins:
	.string "STEVEN: I'll stand with you,\n"
	.string "{PLAYER}. Someone has to keep the\l"
	.string "rest of HOENN out of this.$"

FinalBattle_Text_GreenJoins:
	.string "GREEN: Hold on. Don't you dare\n"
	.string "start without me.\p"
	.string "I've been chasing this man for\n"
	.string "longer than you have.$"

FinalBattle_Text_NeedTwo:
	.string "You need at least two POKéMON\n"
	.string "able to battle.$"

FinalBattle_Text_Phase1Intro:
	.string "GIOVANNI: The VIRIDIAN GYM was only\n"
	.string "ever a warm-up.\p"
	.string "Show me what the champion of three\n"
	.string "regions is made of.$"

FinalBattle_Text_Phase1Defeat:
	.string "GIOVANNI: …Hm.\n"
	.string "So the gym was not enough.$"

FinalBattle_Text_Between:
	.string "GIOVANNI: Enough games.\p"
	.string "The water darkens. MEWTWO and\n"
	.string "DEOXYS step forward, and behind\l"
	.string "them, GROUDON and KYOGRE rise out\l"
	.string "of the sea, answering his signal.\p"
	.string "GIOVANNI: This is the end you\n"
	.string "chose. Let me show you what\l"
	.string "power really is.$"

FinalBattle_Text_Phase2Intro:
	.string "GIOVANNI: Let me show you what\n"
	.string "power really is.$"

FinalBattle_Text_Phase2Defeat:
	.string "GIOVANNI: …Impossible.\n"
	.string "My signal… broke.$"
