SeafloorCavern_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SeafloorCavern_Entrance_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SeafloorCavern_Entrance_OnResume
	.byte 0

SeafloorCavern_Entrance_OnTransition:
	setflag FLAG_TEMP_1
	end

SeafloorCavern_Entrance_OnResume:
	setdivewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, 6, 5
	setescapewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, 6, 5
	end

SeafloorCavern_Entrance_EventScript_FakeArchieTalk::
	lockall
	goto SeafloorCavern_Entrance_EventScript_FakeArchieScene
	end

@ The "ARCHIE" at the door is PETREL in disguise (same trick as the Slateport harbor).
SeafloorCavern_Entrance_EventScript_FakeArchieScene::
	lockall
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SeafloorCavern_Entrance_Text_FakeArchie, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_QuestionMark
	waitmovement 0
	delay 30
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, SeafloorCavern_Entrance_Movement_Spin
	waitmovement 0
	removeobject LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT
	clearflag FLAG_TEMP_1
	addobject LOCALID_SEAFLOOR_CAVERN_ENTRANCE_PETREL
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_PETREL, SeafloorCavern_Entrance_Movement_Spin2
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox SeafloorCavern_Entrance_Text_PetrelReveal, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_PETREL_SEAFLOOR, SeafloorCavern_Entrance_Text_PetrelDefeat
	msgbox SeafloorCavern_Entrance_Text_PetrelAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_PETREL, SeafloorCavern_Entrance_Movement_PetrelLeave
	waitmovement 0
	removeobject LOCALID_SEAFLOOR_CAVERN_ENTRANCE_PETREL
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ENTRANCE_AQUA_GRUNT
	setvar VAR_HAS_TALKED_TO_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, 1
	fadedefaultbgm
	releaseall
	end

SeafloorCavern_Entrance_Movement_Spin:
	face_right
	delay_8
	face_up
	delay_8
	face_left
	delay_8
	face_down
	delay_8
	face_right
	delay_4
	face_up
	delay_4
	face_left
	delay_4
	face_down
	step_end

SeafloorCavern_Entrance_Movement_Spin2:
	face_right
	delay_2
	face_up
	delay_2
	face_left
	delay_2
	face_down
	step_end

SeafloorCavern_Entrance_Movement_PetrelLeave:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

SeafloorCavern_Entrance_Text_FakeArchie:
	.string "ARCHIE: Fwahahaha…\n"
	.string "There you are, trainer.\p"
	.string "The truce with MAGMA is only for\n"
	.string "show. KYOGRE is mine alone.\p"
	.string "And a nosy trainer is a problem\n"
	.string "I will handle personally!$"

SeafloorCavern_Entrance_Text_PetrelReveal:
	.string "… … …\p"
	.string "Heh. Heh heh heh.\p"
	.string "Did you really think ARCHIE would\n"
	.string "wait by the door?\p"
	.string "PETREL: Surprise! It's me, PETREL!\n"
	.string "The harbor was me, too.\p"
	.string "The beard itches like you wouldn't\n"
	.string "believe.\p"
	.string "I borrowed the uniforms, the sub\n"
	.string "and the speech. The real ARCHIE is\l"
	.string "deeper in. The BOSS wants him busy\n"
	.string "while our signal finds KYOGRE.\p"
	.string "You spoiled my day in LILYCOVE.\n"
	.string "Let me spoil yours!$"

SeafloorCavern_Entrance_Text_PetrelDefeat:
	.string "Hmph. Fine.\n"
	.string "You earned that one.$"

SeafloorCavern_Entrance_Text_PetrelAfter:
	.string "PETREL: The signal will find KYOGRE\n"
	.string "with or without me.\p"
	.string "Go on in. The real ARCHIE waits.\n"
	.string "His temper is worse than mine.$"
