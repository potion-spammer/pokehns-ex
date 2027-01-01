FarawayIsle_CopHouse_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FarawayIsle_CopHouse_hns_OnTransition
	.byte 0

FarawayIsle_CopHouse_hns_OnTransition:
	call FarawayIsle_SetStaffGfx
	end

FarawayCopHouse_EventScript_A::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayCopHouse_EventScript_AAfter
	msgbox FarawayCopHouse_Text_ABefore, MSGBOX_DEFAULT
	release
	end

FarawayCopHouse_EventScript_AAfter::
	msgbox FarawayCopHouse_Text_AAfter, MSGBOX_DEFAULT
	release
	end

FarawayCopHouse_EventScript_B::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayCopHouse_EventScript_BAfter
	msgbox FarawayCopHouse_Text_BBefore, MSGBOX_DEFAULT
	release
	end

FarawayCopHouse_EventScript_BAfter::
	msgbox FarawayCopHouse_Text_BAfter, MSGBOX_DEFAULT
	release
	end

FarawayCopHouse_Text_ABefore:
	.string "I'm just a lab assistant.\n"
	.string "Please ignore the badge.$"

FarawayCopHouse_Text_AAfter:
	.string "GIOVANNI's network is in pieces.\n"
	.string "We're staying to keep it that way.$"

FarawayCopHouse_Text_BBefore:
	.string "I observe POKéMON behavior.\n"
	.string "Closely. From a distance. With\l"
	.string "binoculars. It's research.$"

FarawayCopHouse_Text_BAfter:
	.string "GREEN says this is the safest place\n"
	.string "in the world for your POKéMON.\l"
	.string "I plan to keep it that way.$"

