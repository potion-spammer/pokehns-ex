MagmaHideout_3F_1R_MapScripts::
	.byte 0

MagmaHideout_3F_1R_EventScript_Grunt9::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_9, MagmaHideout_3F_1R_Text_Grunt9Intro, MagmaHideout_3F_1R_Text_Grunt9Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt9PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_EventScript_Grunt16::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_16, MagmaHideout_3F_1R_Text_Grunt16Intro, MagmaHideout_3F_1R_Text_Grunt16Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt16PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_Text_Grunt9Intro:
	.string "You don't look like a MAGMA grunt.\p"
	.string "Good! I'd hate to share the credit."

MagmaHideout_3F_1R_Text_Grunt9Defeat:
	.string "I lost to a trainer again…"

MagmaHideout_3F_1R_Text_Grunt9PostBattle:
	.string "Go ahead. PROTON will wipe that\n"
	.string "smile off your face."

MagmaHideout_3F_1R_Text_Grunt16Intro:
	.string "You just keep coming!\n"
	.string "What does it take to stop you?"

MagmaHideout_3F_1R_Text_Grunt16Defeat:
	.string "You're going to cost me my pay!"

MagmaHideout_3F_1R_Text_Grunt16PostBattle:
	.string "At least MAXIE paid on time.\n"
	.string "The BOSS just yells."

