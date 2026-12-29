IndigoPlateau_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IndigoPlateau_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, IndigoPlateau_OnFrame
	.byte 0

@ Before the player's first run at the JOHTO LEAGUE, the partner (met in OLIVINE) calls on the POKeGEAR to cheer them on.
IndigoPlateau_OnTransition::
	call HeroCameo_UpdatePlateau
	goto_if_set FLAG_IS_CHAMPION, IndigoPlateau_OnTransition_End
	goto_if_unset FLAG_PARTNER_MET, IndigoPlateau_OnTransition_End
	goto_if_set FLAG_PARTNER_PLATEAU_CALL_DONE, IndigoPlateau_OnTransition_End
	setvar VAR_TEMP_1, 1
IndigoPlateau_OnTransition_End::
	end

IndigoPlateau_OnFrame::
	map_script_2 VAR_TEMP_1, 1, PartnerJohto_EventScript_PlateauCall
	.2byte 0

IndigoPlateau_Sign::
	msgbox IndigoPlateau_Text_Sign, MSGBOX_SIGN
	end

IndigoPlateau_Text_Sign:
	.string "INDIGO PLATEAU\p"
	.string "The Ultimate Goal for Trainers!\p"
	.string "POKéMON LEAGUE HQ$"
