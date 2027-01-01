FarawayIsle_TreeHouse_hns_MapScripts::
	.byte 0

FarawayTreeHouse_EventScript_Oak::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayTreeHouse_EventScript_OakAfter
	msgbox FarawayTreeHouse_Text_Oak, MSGBOX_DEFAULT
	release
	end

FarawayTreeHouse_EventScript_OakAfter::
	msgbox FarawayTreeHouse_Text_OakAfter, MSGBOX_DEFAULT
	release
	end

FarawayTreeHouse_EventScript_Elm::
	lock
	faceplayer
	msgbox FarawayTreeHouse_Text_Elm, MSGBOX_DEFAULT
	release
	end

FarawayTreeHouse_EventScript_Birch::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayTreeHouse_EventScript_BirchAfter
	msgbox FarawayTreeHouse_Text_Birch, MSGBOX_DEFAULT
	release
	end

FarawayTreeHouse_EventScript_BirchAfter::
	msgbox FarawayTreeHouse_Text_BirchAfter, MSGBOX_DEFAULT
	release
	end

FarawayTreeHouse_EventScript_Bill::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayTreeHouse_EventScript_BillAfter
	msgbox FarawayTreeHouse_Text_Bill, MSGBOX_DEFAULT
	release
	end

FarawayTreeHouse_EventScript_BillAfter::
	msgbox FarawayTreeHouse_Text_BillAfter, MSGBOX_DEFAULT
	release
	end

FarawayTreeHouse_Text_Oak:
	.string "OAK: Ah, {PLAYER}! Welcome to the\n"
	.string "TREE HOUSE.\p"
	.string "ELM, BIRCH and I needed a quiet\n"
	.string "corner of the world to compare notes.\p"
	.string "GREEN and her team run the island\n"
	.string "smoothly, and BILL keeps us fed with\l"
	.string "coffee and clever machines.$"

FarawayTreeHouse_Text_OakAfter:
	.string "OAK: I hear the trouble in HOENN is\n"
	.string "settled. Splendid work, {PLAYER}.\p"
	.string "Even old professors like a place to\n"
	.string "rest. Make yourself at home.$"

FarawayTreeHouse_Text_Elm:
	.string "ELM: OAK insists on calling this the\n"
	.string "TREE HOUSE.\p"
	.string "Because of the three of us. ELM,\n"
	.string "OAK, BIRCH... Trees. Get it?\p"
	.string "I said it was a little silly.\n"
	.string "I've grown rather fond of it, though.$"

FarawayTreeHouse_Text_Birch:
	.string "BIRCH: Hello! I'm PROF. BIRCH, from\n"
	.string "the HOENN region.\p"
	.string "I study how POKéMON from different\n"
	.string "regions behave when they share one\l"
	.string "place. It's fascinating!\p"
	.string "If only BILL would stop rearranging\n"
	.string "my field notes.$"

FarawayTreeHouse_Text_BirchAfter:
	.string "BIRCH: So that's how it ended.\n"
	.string "My own region, and I was stuck on\l"
	.string "an island with my notes!\p"
	.string "Thank you, {PLAYER}. Truly.$"

FarawayTreeHouse_Text_Bill:
	.string "BILL: Hey, {PLAYER}! I'm BILL.\p"
	.string "The POKéMON in your boxes are stored\n"
	.string "safe and sound by ArceOS, my\l"
	.string "storage system.\p"
	.string "This island is my testing ground.\n"
	.string "The professors keep me around\l"
	.string "because I fix the coffee machine.$"

FarawayTreeHouse_Text_BillAfter:
	.string "BILL: GREEN and the cops moved in\n"
	.string "with the professors' blessing.\p"
	.string "It's the safest place for a POKéMON\n"
	.string "to stretch its legs. Nobody finds\l"
	.string "this island unless you know the way.$"
