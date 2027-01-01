AquaHideout_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B2F_OnTransition
	.byte 0

AquaHideout_B2F_OnTransition:
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_PreventMattNoticing
	end

AquaHideout_B2F_EventScript_PreventMattNoticing::
	setvar VAR_TEMP_1, 1
	return

AquaHideout_B2F_EventScript_MattNoticePlayer::
	lockall
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	playse SE_PIN
	applymovement VAR_0x8008, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_TEMP_1, 1
	releaseall
	end

AquaHideout_B2F_EventScript_Matt::
	trainerbattle_single TRAINER_MATT, AquaHideout_B2F_Text_MattIntro, AquaHideout_B2F_Text_MattDefeat, AquaHideout_B2F_EventScript_SubmarineEscape
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_SubmarineEscape::
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	setvar VAR_0x8009, LOCALID_AQUA_HIDEOUT_SUBMARINE
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_OurBossGotThroughHisPreparations, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	applymovement VAR_0x8009, AquaHideout_B2F_Movement_SumbarineDepartLeft
	waitmovement 0
	removeobject VAR_0x8009
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	setflag FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS
	release
	end

AquaHideout_B2F_Movement_SumbarineDepartLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ Unused
AquaHideout_B2F_Movement_SumbarineDepartRight:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AquaHideout_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_4, AquaHideout_B2F_Text_Grunt4Intro, AquaHideout_B2F_Text_Grunt4Defeat, AquaHideout_B2F_EventScript_Grunt4Defeated
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt4Defeated::
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_6, AquaHideout_B2F_Text_Grunt6Intro, AquaHideout_B2F_Text_Grunt6Defeat
	msgbox AquaHideout_B2F_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_8, AquaHideout_B2F_Text_Grunt8Intro, AquaHideout_B2F_Text_Grunt8Defeat
	msgbox AquaHideout_B2F_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_Text_MattIntro:
	.string "I am PETREL of TEAM ROCKET.\p"
	.string "This base is a fine hideout. And\n"
	.string "you're a nosy little visitor.\p"
	.string "I'll deal with you myself!$"

AquaHideout_B2F_Text_MattDefeat:
	.string "Hmph. That was a mistake…$"

AquaHideout_B2F_Text_OurBossGotThroughHisPreparations:
	.string "PETREL: Heh heh heh…\p"
	.string "Our BOSS's preparations are done.\n"
	.string "He's got what he needed.\p"
	.string "The submarine was the last piece.\p"
	.string "And you followed it all the way\n"
	.string "here to watch it leave. Thoughtful!$"

AquaHideout_B2F_Text_MattPostBattle:
	.string "PETREL: You can't catch up to us.\p"
	.string "TEAM ROCKET has an appointment to\n"
	.string "keep, and you're not invited!$"

AquaHideout_B2F_Text_Grunt4Intro:
	.string "Hey! No visitors allowed!\p"
	.string "This is a TEAM ROCKET operation now!$"

AquaHideout_B2F_Text_Grunt4Defeat:
	.string "But the BOSS said you'd be easy!$"

AquaHideout_B2F_Text_Grunt4PostBattle:
	.string "Fine. Go ahead. PETREL will teach\n"
	.string "you some manners.$"

AquaHideout_B2F_Text_Grunt6Intro:
	.string "You're in the way of the BOSS's\n"
	.string "grand plan!$"

AquaHideout_B2F_Text_Grunt6Defeat:
	.string "Not grand. Not at all.$"

AquaHideout_B2F_Text_Grunt6PostBattle:
	.string "I just clean the submarine dock.\n"
	.string "I'm not even paid for this.$"

AquaHideout_B2F_Text_Grunt8Intro:
	.string "The BOSS gave us this job.\n"
	.string "I won't let a meddler ruin it!$"

AquaHideout_B2F_Text_Grunt8Defeat:
	.string "I'm going to need a better job.$"

AquaHideout_B2F_Text_Grunt8PostBattle:
	.string "You're strong. Are you with TEAM\n"
	.string "AQUA? No? Then why are you here?$"
