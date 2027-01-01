FarawayIsle_Security_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FarawayIsle_Security_hns_OnTransition
	.byte 0

FarawayIsle_Security_hns_OnTransition:
	call FarawayIsle_SetStaffGfx
	end

FarawaySecurity_EventScript_Chief::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawaySecurity_EventScript_ChiefAfter
	msgbox FarawaySecurity_Text_ChiefBefore, MSGBOX_DEFAULT
	release
	end

FarawaySecurity_EventScript_ChiefAfter::
	msgbox FarawaySecurity_Text_ChiefAfter, MSGBOX_DEFAULT
	release
	end

FarawaySecurity_Text_ChiefBefore:
	.string "POKéMON RESEARCH SECURITY.\n"
	.string "Nothing to see here. Just a lot of\l"
	.string "very serious research.$"

FarawaySecurity_Text_ChiefAfter:
	.string "INTERPOL field office. Officially.\n"
	.string "GREEN runs a tight ship.$"

