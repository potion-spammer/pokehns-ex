MagmaHideout_3F_2R_MapScripts::
	.byte 0

MagmaHideout_3F_2R_EventScript_Grunt10::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_10, MagmaHideout_3F_2R_Text_Grunt10Intro, MagmaHideout_3F_2R_Text_Grunt10Defeat
	msgbox MagmaHideout_3F_2R_Text_Grunt10PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_2R_Text_Grunt10Intro:
	.string "What? A trainer?\n"
	.string "You can't be here!"

MagmaHideout_3F_2R_Text_Grunt10Defeat:
	.string "No!"

MagmaHideout_3F_2R_Text_Grunt10PostBattle:
	.string "PROTON is right up ahead. You'll\n"
	.string "regret coming this far."

