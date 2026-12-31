MtMoon_Cave_hns_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtMoon_Cave_MapScript_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, MtMoon_Cave_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

MtMoon_Cave_OnTransition: 
	call Green_UpdateMtMoon
	call MtMoon_Cave_SilverUpdate
	callnative SetTimeBasedEncounters
	end


MtMoon_Cave_MapScript_OnFrame::
	map_script_2 VAR_PEWTER_CITY_STATE, 0, MtMoon_Cave_EventScript_Silver
	map_script_2 VAR_PEWTER_CITY_STATE, 1, MtMoon_Cave_EventScript_Silver
	.2byte 0

MtMoon_Cave_EventScript_Sign::
	msgbox MtMoon_Cave_Text_Sign, MSGBOX_SIGN
	end

@ Silver's Mt. Moon fight is optional. If the player left KANTO without it (VAR_PEWTER_CITY_STATE < 2) he is hidden
@ until the Hoenn finale is over, then waits here after calling the player (FLAG_SILVER_MOON_INVITE).
MtMoon_Cave_SilverUpdate::
	goto_if_ge VAR_PEWTER_CITY_STATE, 2, MtMoon_Cave_SilverUpdateDone
	goto_if_unset FLAG_IS_KANTO_CHAMPION, MtMoon_Cave_SilverUpdateDone
	goto_if_set FLAG_SILVER_MOON_INVITE, MtMoon_Cave_SilverUpdateShow
	setflag FLAG_HIDE_MTMOON_SILVER
MtMoon_Cave_SilverUpdateDone::
	return

MtMoon_Cave_SilverUpdateShow::
	clearflag FLAG_HIDE_MTMOON_SILVER
	return

MtMoon_Cave_EventScript_Silver::
	goto_if_set FLAG_IS_KANTO_CHAMPION, MtMoon_Cave_EventScript_SilverLate
	lock
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	playse SE_PIN
	applymovement2 LOCALID_MTMOON_SILVER, Common_Movement_ExclamationMark
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	delay 60
	applymovement2 LOCALID_MTMOON_SILVER MtMoon_Cave_Movement_WalkToPlayer
	applymovement2 OBJ_EVENT_ID_PLAYER Common_Movement_WalkRight1
	waitmovement LOCALID_MTMOON_SILVER
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox MtMoon_Cave_Text_Rival_Before, MSGBOX_DEFAULT
	goto_if_eq VAR_STARTER_MON, 0, MtMoon_Cave_EventScript_Silver_Battle_Cyndaquil
	goto_if_eq VAR_STARTER_MON, 1, MtMoon_Cave_EventScript_Silver_Battle_Totodile
	goto_if_eq VAR_STARTER_MON, 2, MtMoon_Cave_EventScript_Silver_Battle_Chikorita
	release
	end

MtMoon_Cave_EventScript_Silver_Battle_Cyndaquil::
	trainerbattle_no_intro TRAINER_RIVAL_CYNDAQUIL_6_HNS, MtMoon_Cave_Text_Rival_Win
	goto MtMoon_Cave_EventScript_SilverAfterBattle

MtMoon_Cave_EventScript_Silver_Battle_Totodile::
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_6_HNS, MtMoon_Cave_Text_Rival_Win
	goto MtMoon_Cave_EventScript_SilverAfterBattle

MtMoon_Cave_EventScript_Silver_Battle_Chikorita::
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_6_HNS, MtMoon_Cave_Text_Rival_Win
	goto MtMoon_Cave_EventScript_SilverAfterBattle

MtMoon_Cave_EventScript_SilverAfterBattle::
	playbgm MUS_HG_RIVAL_EXIT, FALSE
	msgbox MtMoon_Cave_Text_Rival_After, MSGBOX_DEFAULT
	closemessage
	applymovement2 LOCALID_MTMOON_SILVER, MtMoon_Cave_Movement_SilverLeave
	waitmovement 0
	removeobject LOCALID_MTMOON_SILVER
	setflag FLAG_HIDE_MTMOON_SILVER
	clearflag FLAG_HIDE_INDIGO_PLATEAU_SILVER
	setvar VAR_PEWTER_CITY_STATE, 2
	fadedefaultbgm
	release
	end

MtMoon_Cave_EventScript_SilverLate::
	goto_if_unset FLAG_SILVER_MOON_INVITE, MtMoon_Cave_EventScript_SilverLateNone
	goto_if_set FLAG_HIDE_MTMOON_SILVER, MtMoon_Cave_EventScript_SilverLateNone
	lock
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement2 LOCALID_MTMOON_SILVER MtMoon_Cave_Movement_WalkToPlayer
	applymovement2 OBJ_EVENT_ID_PLAYER Common_Movement_WalkRight1
	waitmovement LOCALID_MTMOON_SILVER
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox MtMoon_Cave_Text_Rival_Late, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_HG_RIVAL_EXIT, FALSE
	applymovement2 LOCALID_MTMOON_SILVER, MtMoon_Cave_Movement_SilverLeave
	waitmovement 0
	removeobject LOCALID_MTMOON_SILVER
	setflag FLAG_HIDE_MTMOON_SILVER
	clearflag FLAG_HIDE_INDIGO_PLATEAU_SILVER
	setvar VAR_PEWTER_CITY_STATE, 2
	fadedefaultbgm
	release
	end

MtMoon_Cave_EventScript_SilverLateNone::
	end

MtMoon_Cave_Movement_WalkToPlayer:
	walk_left
	walk_left
	walk_left
	step_end

MtMoon_Cave_Movement_SilverLeave:
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	step_end

MtMoon_Cave_Text_Rival_Before:
	.string "..................................\p"
	.string "It's been a while, {PLAYER}.\p"
	.string "…Since I lost to you, I thought about\n"
	.string "what I was lacking with my POKéMON…\p"
	.string "And we came up with an answer.\p"
	.string "{PLAYER}, now we'll show you!$"

MtMoon_Cave_Text_Rival_Win:
	.string "..................................\p"
	.string "I thought I raised my POKéMON to be the\n"
	.string "best they could be…\p"
	.string "…But it still wasn't enough…$"

MtMoon_Cave_Text_Rival_After:
	.string "..................................\p"
	.string "…You won. Fine.\p"
	.string "These guys will get me there.\n"
	.string "I'll beat you yet, {PLAYER}.$"

MtMoon_Cave_Text_Rival_Late:
	.string "..................................\p"
	.string "…{PLAYER}. You came.\p"
	.string "I took him away from SOOTOPOLIS.\n"
	.string "He's my father.\p"
	.string "He'll answer for it. To me first,\n"
	.string "and then to everyone else.\p"
	.string "I won't say where he is. Not because\n"
	.string "I don't trust you. Because it's mine\l"
	.string "to carry.\p"
	.string "I just wanted you to hear that from\n"
	.string "me. I'm not running from it.\p"
	.string "…And I haven't forgotten who stood\n"
	.string "in front of him.\p"
	.string "When I can fight you for the fun of\n"
	.string "it, I'll find you.$"

MtMoon_Cave_Text_Rival_Loss:
	.string "..................................\p"
	.string "I've repaid my debt to you.\p"
	.string "With my POKéMON, I'm going to beat the\n"
	.string "CHAMPION and become the world's greatest\n"
	.string "trainer.$"

MtMoon_Cave_Text_Sign:
	.string "MT MOON SQUARE ->$"
