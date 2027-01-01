SkyPillar_Top_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SkyPillar_Top_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_Top_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SkyPillar_Top_OnWarp
	.byte 0

SkyPillar_Top_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SkyPillar_Top_EventScript_TryRemoveRayquaza
	end

SkyPillar_Top_EventScript_TryRemoveRayquaza::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

SkyPillar_Top_OnTransition:
	call SkyPillar_Top_EventScript_UpdateMew
	call_if_lt VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_SetCleanLayout
	call_if_ge VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_TryShowRayquaza
	end

@ MEW hovers here after RAYQUAZA is beaten or caught, until it has handed over the OLD SEA MAP.
SkyPillar_Top_EventScript_UpdateMew::
	setflag FLAG_HIDE_SKY_PILLAR_TOP_MEW
	goto_if_unset FLAG_DEFEATED_RAYQUAZA, Common_EventScript_NopReturn
	goto_if_set FLAG_RECEIVED_OLD_SEA_MAP, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_MEW
	return

SkyPillar_Top_EventScript_SetCleanLayout::
	setmaplayoutindex LAYOUT_SKY_PILLAR_TOP_CLEAN
	setobjectmovementtype LOCALID_RAYQUAZA_SLEEPING, MOVEMENT_TYPE_FACE_DOWN
	return

SkyPillar_Top_EventScript_TryShowRayquaza::
	call_if_unset FLAG_DEFEATED_RAYQUAZA, SkyPillar_Top_EventScript_ShowRayquaza
	return

SkyPillar_Top_EventScript_ShowRayquaza::
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	return

SkyPillar_Top_OnWarp:
	map_script_2 VAR_SKY_PILLAR_STATE, 0, SkyPillar_Top_EventScript_RayquazaFaceDown
	.2byte 0

SkyPillar_Top_EventScript_RayquazaFaceDown::
	turnobject LOCALID_RAYQUAZA_SLEEPING, DIR_SOUTH
	end

SkyPillar_Top_EventScript_Rayquaza::
	lockall
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_RAYQUAZA, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SkyPillar_Top_EventScript_DefeatedRayquaza
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SkyPillar_Top_EventScript_RanFromRayquaza
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SkyPillar_Top_EventScript_RanFromRayquaza
	setflag FLAG_DEFEATED_RAYQUAZA
	call SkyPillar_Top_EventScript_MewMapScene
	releaseall
	end

SkyPillar_Top_EventScript_DefeatedRayquaza::
	setflag FLAG_DEFEATED_RAYQUAZA
	goto SkyPillar_Top_EventScript_DefeatedRayquaza2
	end

SkyPillar_Top_EventScript_RanFromRayquaza::
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	goto SkyPillar_Top_EventScript_RanFromRayquaza2
	end

SkyPillar_Top_EventScript_DefeatedRayquaza2::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	call SkyPillar_Top_EventScript_MewMapScene
	releaseall
	end

SkyPillar_Top_EventScript_RanFromRayquaza2::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox gText_LegendaryFlewAway, MSGBOX_DEFAULT
	releaseall
	end

SkyPillar_Top_EventScript_MewMapScene::
	setvar VAR_SKY_PILLAR_STATE, 3 @ RAYQUAZA is dealt with: GIOVANNI's stand at SOOTOPOLIS is next
	goto_if_set FLAG_RECEIVED_OLD_SEA_MAP, Common_EventScript_NopReturn
	delay 40
	playse SE_PIN
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_MEW
	addobject LOCALID_SKY_PILLAR_TOP_MEW
	applymovement LOCALID_SKY_PILLAR_TOP_MEW, Common_Movement_FaceUp
	waitmovement 0
	delay 20
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	waitmoncry
	msgbox SkyPillar_Top_Text_MewAppears, MSGBOX_DEFAULT
	closemessage
	goto SkyPillar_Top_EventScript_MewGiveMap

SkyPillar_Top_EventScript_MewTalk::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_OLD_SEA_MAP, SkyPillar_Top_EventScript_MewLeaves
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	waitmoncry
	msgbox SkyPillar_Top_Text_MewAgain, MSGBOX_DEFAULT
	closemessage
	call SkyPillar_Top_EventScript_MewGiveMap
	release
	end

SkyPillar_Top_EventScript_MewGiveMap::
	checkitemspace ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, FALSE, SkyPillar_Top_EventScript_MewBagFull
	playfanfare MUS_OBTAIN_ITEM
	giveitem ITEM_OLD_SEA_MAP
	setflag FLAG_RECEIVED_OLD_SEA_MAP
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	msgbox SkyPillar_Top_Text_MewGaveMap, MSGBOX_DEFAULT
	closemessage
	goto SkyPillar_Top_EventScript_MewLeaves

SkyPillar_Top_EventScript_MewBagFull::
	msgbox SkyPillar_Top_Text_MewBagFull, MSGBOX_DEFAULT
	closemessage
	return

SkyPillar_Top_EventScript_MewLeaves::
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_SKY_PILLAR_TOP_MEW, Common_Movement_WalkInPlaceFasterUp
	waitmoncry
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_SKY_PILLAR_TOP_MEW
	setflag FLAG_HIDE_SKY_PILLAR_TOP_MEW
	fadescreenswapbuffers FADE_FROM_WHITE
	return

SkyPillar_Top_Text_MewAppears:
	.string "A small pink shape drifts down out of\n"
	.string "the clouds and circles you, curious.\p"
	.string "It's MEW.\p"
	.string "It looks at RAYQUAZA's empty perch,\n"
	.string "then at you, and giggles.$"

SkyPillar_Top_Text_MewAgain:
	.string "MEW floats in front of you, holding\n"
	.string "something old and creased.$"

SkyPillar_Top_Text_MewGaveMap:
	.string "MEW pressed an OLD SEA MAP into your\n"
	.string "hands!\p"
	.string "A route is drawn across it in faded\n"
	.string "ink, leading to a tiny island far out\l"
	.string "at sea.\p"
	.string "MEW's home? It giggles, as if that is\n"
	.string "exactly right.\p"
	.string "Show the map to a sailor at a port\n"
	.string "to sail to FARAWAY ISLAND.$"

SkyPillar_Top_Text_MewBagFull:
	.string "MEW holds out an OLD SEA MAP, but your\n"
	.string "BAG is full.\p"
	.string "It waits patiently. Make some room\n"
	.string "and talk to it again.$"

SkyPillar_Top_EventScript_AwakenRayquaza::
	lockall
	fadeoutbgm 1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanUp
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_RAYQUAZA_SLEEPING, SkyPillar_Top_Movement_RayquazaStir
	waitmovement 0
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	applymovement LOCALID_RAYQUAZA_SLEEPING, SkyPillar_Top_Movement_RayquazaFlyOff
	waitmovement 0
	removeobject LOCALID_RAYQUAZA_SLEEPING
	msgbox SkyPillar_Top_Text_RayquazaFlewOff, MSGBOX_DEFAULT
	closemessage
	msgbox SkyPillar_Top_Text_RayquazaReturns, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	addobject LOCALID_SKY_PILLAR_TOP_RAYQUAZA_STILL
	delay 20
	fadeinbgm 1
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanDown
	waitmovement 0
	special RemoveCameraObject
	setvar VAR_SKY_PILLAR_STATE, 2
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	releaseall
	end

@ Rayquaza has unusual movement frames
@ See comments, or sAnimTable_Rayquaza
SkyPillar_Top_Movement_RayquazaStir:
	delay_16
	walk_in_place_fast_left  @ Coiled, awake
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_left  @ Coiled, mouth open
	delay_16
	walk_in_place_right  @ Normal, awake
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

SkyPillar_Top_Movement_RayquazaFlyOff:
	delay_16
	walk_in_place_down  @ Coiled, asleep
	delay_8
	walk_in_place_right  @ Normal, awake
	delay_8
	walk_faster_up  @ Fly up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	step_end

SkyPillar_Top_Movement_CameraPanUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

SkyPillar_Top_Movement_CameraPanDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

SkyPillar_Top_Text_RayquazaFlewOff:
	.string "The awakened RAYQUAZA flew off…$"

SkyPillar_Top_Text_RayquazaReturns:
	.string "But not far.\p"
	.string "Wounded by the clash at SOOTOPOLIS,\n"
	.string "RAYQUAZA wheels back and settles on\l"
	.string "the pillar, glaring down at you.$"

