FarawayIsle_Lodge_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FarawayIsle_Lodge_hns_OnTransition
	.byte 0

FarawayIsle_Lodge_hns_OnTransition:
	call FarawayIsle_SetStaffGfx
	end

FarawayLodge_EventScript_A::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayLodge_EventScript_AAfter
	msgbox FarawayLodge_Text_ABefore, MSGBOX_DEFAULT
	release
	end

FarawayLodge_EventScript_AAfter::
	msgbox FarawayLodge_Text_AAfter, MSGBOX_DEFAULT
	release
	end

FarawayLodge_Text_ABefore:
	.string "This is the staff dorm. Long shifts,\n"
	.string "so the beds are very welcome.\l"
	.string "The coffee, though...$"

FarawayLodge_Text_AAfter:
	.string "Barracks, officially. The coffee\n"
	.string "is still terrible.$"

