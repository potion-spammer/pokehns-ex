MagmaHideout_2F_2R_MapScripts::
	.byte 0

MagmaHideout_2F_2R_EventScript_Grunt15::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_15, MagmaHideout_2F_2R_Text_Grunt15Intro, MagmaHideout_2F_2R_Text_Grunt15Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt15PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_6, MagmaHideout_2F_2R_Text_Grunt6Intro, MagmaHideout_2F_2R_Text_Grunt6Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt7::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_7, MagmaHideout_2F_2R_Text_Grunt7Intro, MagmaHideout_2F_2R_Text_Grunt7Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt7PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_8, MagmaHideout_2F_2R_Text_Grunt8Intro, MagmaHideout_2F_2R_Text_Grunt8Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_Text_Grunt15Intro:
	.string "Don't think you can sneak around!"

MagmaHideout_2F_2R_Text_Grunt15Defeat:
	.string "I was supposed to be ready for you…"

MagmaHideout_2F_2R_Text_Grunt15PostBattle:
	.string "Sneaky trainers. I can't stand them."

MagmaHideout_2F_2R_Text_Grunt6Intro:
	.string "This volcano is a great hideout.\n"
	.string "Warm. Quiet. No rent!"

MagmaHideout_2F_2R_Text_Grunt6Defeat:
	.string "Burned…"

MagmaHideout_2F_2R_Text_Grunt6PostBattle:
	.string "That was not the plan."

MagmaHideout_2F_2R_Text_Grunt7Intro:
	.string "We're digging for something the\n"
	.string "MAGMA guys left behind.\p"
	.string "Don't disturb the dig!"

MagmaHideout_2F_2R_Text_Grunt7Defeat:
	.string "Huh? How did you find us?"

MagmaHideout_2F_2R_Text_Grunt7PostBattle:
	.string "The BOSS wants the BLUE ORB. We're\n"
	.string "not sure where MAXIE hid it."

MagmaHideout_2F_2R_Text_Grunt8Intro:
	.string "TEAM ROCKET is here for the\n"
	.string "legend under this volcano."

MagmaHideout_2F_2R_Text_Grunt8Defeat:
	.string "Ack!"

MagmaHideout_2F_2R_Text_Grunt8PostBattle:
	.string "If you tell anyone, we'll say you\n"
	.string "never beat me."

