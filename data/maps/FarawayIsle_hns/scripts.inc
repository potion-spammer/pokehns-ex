FarawayIsle_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FarawayIsle_hns_OnTransition
	.byte 0

FarawayIsle_hns_OnTransition:
	call FarawayIsle_SetStaffGfx
	special FarawayRoamersSetup
	end

FarawayRoamer_EventScript_Talk::
	lock
	faceplayer
	special FarawayRoamerTalk
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end
