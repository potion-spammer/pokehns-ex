@ ---- FARAWAY ISLAND ("the Tree House") ----
@ The OLD SEA MAP (bag, outdoors in a town or city; see ItemUseOutOfBattle_OldSeaMap) opens OldSeaMap_EventScript_Use.
@ It remembers where the player left from (SeaMapSaveReturn) and the island's harbor sailor sails them back there.

OldSeaMap_EventScript_Use::
	lockall
	msgbox OldSeaMap_Text_Unfold, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldSeaMap_EventScript_Cancel
	special SeaMapSaveReturn
	warp MAP_FARAWAY_ISLE_HNS, 24, 32
	waitstate
	releaseall
	end

OldSeaMap_EventScript_Cancel::
	releaseall
	end

OldSeaMap_Text_Unfold:
	.string "You unfold the OLD SEA MAP.\n"
	.string "The route to FARAWAY ISLAND is marked.\p"
	.string "Sail there now?$"

FarawayHarbor_EventScript_Sailor::
	lock
	faceplayer
	msgbox FarawayHarbor_Text_SailBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FarawayHarbor_EventScript_Stay
	msgbox FarawayHarbor_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	special SeaMapReturnWarp
	waitstate
	release
	end

FarawayHarbor_EventScript_Stay::
	msgbox FarawayHarbor_Text_TakeYourTime, MSGBOX_DEFAULT
	release
	end

FarawayHarbor_Text_SailBack:
	.string "Heading home already?\n"
	.string "I can sail you right back to where\l"
	.string "you set out from.$"

FarawayHarbor_Text_AllAboard:
	.string "All aboard!$"

FarawayHarbor_Text_TakeYourTime:
	.string "Take your time. I'm not going\n"
	.string "anywhere.$"

@ ---- the lab assistants (before the finale) and the INTERPOL officers they really are (after it) ----

FarawayIsle_SetStaffGfx::
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayIsle_SetStaffGfx_Cops
	setvar VAR_OBJ_GFX_ID_8, OBJ_EVENT_GFX_SCIENTIST_1
	setvar VAR_OBJ_GFX_ID_9, OBJ_EVENT_GFX_SCIENTIST_2
	return

FarawayIsle_SetStaffGfx_Cops::
	setvar VAR_OBJ_GFX_ID_8, OBJ_EVENT_GFX_POLICEMAN
	setvar VAR_OBJ_GFX_ID_9, OBJ_EVENT_GFX_POLICEMAN
	return

FarawayIsle_EventScript_Guard::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayIsle_EventScript_GuardAfter
	msgbox FarawayIsle_Text_GuardBefore, MSGBOX_DEFAULT
	release
	end

FarawayIsle_EventScript_GuardAfter::
	msgbox FarawayIsle_Text_GuardAfter, MSGBOX_DEFAULT
	release
	end

@ Stepping up to the stairs: the guard steps in and sends you back down.
FarawayIsle_EventScript_GuardStop::
	lockall
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayIsle_EventScript_GuardStopAfter
	msgbox FarawayIsle_Text_GuardBefore, MSGBOX_DEFAULT
	goto FarawayIsle_EventScript_GuardPush

FarawayIsle_EventScript_GuardStopAfter::
	msgbox FarawayIsle_Text_GuardAfter, MSGBOX_DEFAULT

FarawayIsle_EventScript_GuardPush::
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, FarawayIsle_Movement_StepBack
	waitmovement 0
	releaseall
	end

FarawayIsle_Movement_StepBack:
	walk_down
	step_end

FarawayIsle_EventScript_Patrol::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayIsle_EventScript_PatrolAfter
	msgbox FarawayIsle_Text_PatrolBefore, MSGBOX_DEFAULT
	release
	end

FarawayIsle_EventScript_PatrolAfter::
	msgbox FarawayIsle_Text_PatrolAfter, MSGBOX_DEFAULT
	release
	end

FarawayIsle_Text_GuardBefore:
	.string "Sorry, you can't go up there.\p"
	.string "The lab is running some very\n"
	.string "delicate experiments. It's a\l"
	.string "restricted area.$"

FarawayIsle_Text_GuardAfter:
	.string "Can't go in there.\p"
	.string "Our officers are undergoing\n"
	.string "classified training.$"

FarawayIsle_Text_PatrolBefore:
	.string "I'm recording how the POKéMON move\n"
	.string "around the island. Nothing to worry\l"
	.string "about.$"

FarawayIsle_Text_PatrolAfter:
	.string "Quiet island, calm POKéMON.\n"
	.string "Exactly how I like my shifts.$"

@ ---- GREEN over the harbor speakers: plays once, the first time you step onto the island ----
@ Armed in FarawayIsle_hns_OnTransition (VAR_TEMP_1 = 0 means "not yet played"); the frame table fires it.

FarawayIsle_EventScript_ArmGreeting::
	setvar VAR_TEMP_1, 0
	return

FarawayIsle_EventScript_HarborGreeting::
	lockall
	setflag FLAG_FARAWAY_GREETED
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayIsle_EventScript_HarborGreetingAfter
	msgbox FarawayHarbor_Text_GreetingBefore, MSGBOX_DEFAULT
	releaseall
	end

FarawayIsle_EventScript_HarborGreetingAfter::
	msgbox FarawayHarbor_Text_GreetingAfter, MSGBOX_DEFAULT
	releaseall
	end

FarawayHarbor_Text_GreetingBefore:
	.string "The harbor speakers crackle.\p"
	.string "GREEN: Welcome to FARAWAY ISLAND.\n"
	.string "The TREE HOUSE and my office are\l"
	.string "up the road.\p"
	.string "Please keep to the marked paths and\n"
	.string "stay out of the restricted areas.\l"
	.string "Thank you.$"

FarawayHarbor_Text_GreetingAfter:
	.string "The harbor speakers crackle.\p"
	.string "GREEN: Oh, it's you. Welcome to\n"
	.string "FARAWAY ISLAND, {PLAYER}.\p"
	.string "Yes, I'm using the harbor speakers\n"
	.string "to say hello. No, I'm not sorry.\p"
	.string "Come by my house when you're ready\n"
	.string "for the replay.$"

@ ---- LANETTE in the island POKéMON CENTER: she sorts the boxes the roamers come from ----

FarawayCenter_EventScript_Lanette::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayCenter_EventScript_LanetteAfter
	msgbox FarawayCenter_Text_LanetteBefore, MSGBOX_DEFAULT
	release
	end

FarawayCenter_EventScript_LanetteAfter::
	msgbox FarawayCenter_Text_LanetteAfter, MSGBOX_DEFAULT
	release
	end

FarawayCenter_Text_LanetteBefore:
	.string "LANETTE: Oh, hello! I'm sorting\n"
	.string "boxes. The island borrows a few\l"
	.string "POKéMON from ArceOS to stretch\l"
	.string "their legs outside.\p"
	.string "Six at a time, never your party.\n"
	.string "They always go home tidy.$"

FarawayCenter_Text_LanetteAfter:
	.string "LANETTE: I'm at the island on my\n"
	.string "days off, sorting boxes. Old habit.\p"
	.string "My two assistants mind the lab at\n"
	.string "HOENN, so I can take my time.\p"
	.string "Have you seen the roamers out\n"
	.string "there? Some of those are yours.\l"
	.string "They look so happy.$"
