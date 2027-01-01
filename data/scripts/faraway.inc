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
	.string "delicate experiments. Restricted\l"
	.string "area. Totally routine.$"

FarawayIsle_Text_GuardAfter:
	.string "Can't go in there.\p"
	.string "Our officers are undergoing\n"
	.string "classified training.$"

FarawayIsle_Text_PatrolBefore:
	.string "I'm taking notes on POKéMON\n"
	.string "movement patterns. That's all.\p"
	.string "The radio on my belt? Weather.$"

FarawayIsle_Text_PatrolAfter:
	.string "Quiet island, calm POKéMON.\n"
	.string "Exactly how I like my shifts.$"
