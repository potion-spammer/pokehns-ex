MagmaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_1F_OnTransition
	.byte 0

MagmaHideout_1F_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	end

MagmaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_1, MagmaHideout_1F_Text_Grunt1Intro, MagmaHideout_1F_Text_Grunt1Defeat
	msgbox MagmaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_2, MagmaHideout_1F_Text_Grunt2Intro, MagmaHideout_1F_Text_Grunt2Defeat
	msgbox MagmaHideout_1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_Text_Grunt1Intro:
	.string "Wait… what are YOU doing here?!\p"
	.string "Intruder! This is a TEAM ROCKET\n"
	.string "property now!"

MagmaHideout_1F_Text_Grunt1Defeat:
	.string "Ugh! I just got this job!"

MagmaHideout_1F_Text_Grunt1PostBattle:
	.string "Don't tell the BOSS, okay?"

MagmaHideout_1F_Text_Grunt2Intro:
	.string "Hey, you! Beat it!\p"
	.string "We moved in when the MAGMA guys went\n"
	.string "out to play with their meteorite."

MagmaHideout_1F_Text_Grunt2Defeat:
	.string "Fine! You win!"

MagmaHideout_1F_Text_Grunt2PostBattle:
	.string "The MAGMA guys wanted the volcano.\n"
	.string "We just wanted the rock."

