MagmaHideout_2F_1R_MapScripts::
	.byte 0

MagmaHideout_2F_1R_EventScript_Grunt14::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_14, MagmaHideout_2F_1R_Text_Grunt14Intro, MagmaHideout_2F_1R_Text_Grunt14Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt14PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_3, MagmaHideout_2F_1R_Text_Grunt3Intro, MagmaHideout_2F_1R_Text_Grunt3Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_4, MagmaHideout_2F_1R_Text_Grunt4Intro, MagmaHideout_2F_1R_Text_Grunt4Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_5, MagmaHideout_2F_1R_Text_Grunt5Intro, MagmaHideout_2F_1R_Text_Grunt5Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_Text_Grunt14Intro:
	.string "You shouldn't be here!\n"
	.string "This is a secret TEAM ROCKET base!"

MagmaHideout_2F_1R_Text_Grunt14Defeat:
	.string "You're nosy!"

MagmaHideout_2F_1R_Text_Grunt14PostBattle:
	.string "Our BOSS told us not to talk to\n"
	.string "anyone. Not even to brag."

MagmaHideout_2F_1R_Text_Grunt3Intro:
	.string "We took the MAGMA HIDEOUT without\n"
	.string "even fighting. They were out."

MagmaHideout_2F_1R_Text_Grunt3Defeat:
	.string "Hey, that hurt!"

MagmaHideout_2F_1R_Text_Grunt3PostBattle:
	.string "They thought we were new recruits.\n"
	.string "So we let them think so."

MagmaHideout_2F_1R_Text_Grunt4Intro:
	.string "I hear MAXIE is locked out of his\n"
	.string "own base. Ha!"

MagmaHideout_2F_1R_Text_Grunt4Defeat:
	.string "Aw, man…"

MagmaHideout_2F_1R_Text_Grunt4PostBattle:
	.string "I wonder where he ended up.\n"
	.string "Not our problem."

MagmaHideout_2F_1R_Text_Grunt5Intro:
	.string "Our orders are to watch for trainers\n"
	.string "with strong POKéMON.\p"
	.string "That's you!"

MagmaHideout_2F_1R_Text_Grunt5Defeat:
	.string "Why do I have to be on lookout?"

MagmaHideout_2F_1R_Text_Grunt5PostBattle:
	.string "The BOSS knows a certain kid from\n"
	.string "before. He'll want to hear about you."

