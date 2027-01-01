FarawayIsle_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FarawayIsle_hns_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FarawayIsle_hns_OnFrame
	.byte 0

FarawayIsle_hns_OnTransition:
	call FarawayIsle_SetStaffGfx
	special FarawayRoamersSetup
	setvar VAR_TEMP_1, 1
	call_if_unset FLAG_FARAWAY_GREETED, FarawayIsle_EventScript_ArmGreeting
	end

FarawayIsle_hns_OnFrame:
	map_script_2 VAR_TEMP_1, 0, FarawayIsle_EventScript_HarborGreeting
	.2byte 0

FarawayRoamer_EventScript_Talk::
	lock
	faceplayer
	special FarawayRoamerTalk
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end
