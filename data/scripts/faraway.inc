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
