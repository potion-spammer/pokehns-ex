FarawayIsle_GreenHouse_hns_MapScripts::
	.byte 0

FarawayGreenHouse_EventScript_Green::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, FarawayGreenHouse_EventScript_GreenAfter
	goto_if_set FLAG_FARAWAY_GREEN_MET, FarawayGreenHouse_EventScript_GreenAgain
	setflag FLAG_FARAWAY_GREEN_MET
	msgbox FarawayGreenHouse_Text_GreenIntro, MSGBOX_DEFAULT
	release
	end

FarawayGreenHouse_EventScript_GreenAgain::
	msgbox FarawayGreenHouse_Text_GreenAgain, MSGBOX_DEFAULT
	release
	end

FarawayGreenHouse_EventScript_GreenAfter::
	goto_if_set FLAG_GREEN_REPLAY_INTRO, FarawayGreenHouse_EventScript_GreenReplay
	msgbox FarawayGreenHouse_Text_GreenAfter, MSGBOX_DEFAULT
	goto FarawayGreenHouse_EventScript_GreenReplay

FarawayGreenHouse_EventScript_GreenReplay::
	call GreenReplayCall
	release
	end

FarawayGreenHouse_Text_GreenIntro:
	.string "GREEN: Oh! You found the island.\n"
	.string "So that's what the old map was for.\p"
	.string "This is the TREE HOUSE. The\n"
	.string "professors let us set up here. It's\l"
	.string "remote, and BILL's work means your\l"
	.string "POKéMON can stretch their legs.\p"
	.string "Those people in lab coats? Some of\n"
	.string "them are lab assistants. The rest\l"
	.string "work with the INTERNATIONAL POLICE.\p"
	.string "I do too. Please keep it between\n"
	.string "us. GIOVANNI's people are still out\l"
	.string "there.$"

FarawayGreenHouse_Text_GreenAgain:
	.string "GREEN: Keep your eyes open out\n"
	.string "there, {PLAYER}.\p"
	.string "And remember: lab assistants. Just\n"
	.string "lab assistants.$"

FarawayGreenHouse_Text_GreenAfter:
	.string "GREEN: It's over. Thanks to you,\n"
	.string "{PLAYER}.\p"
	.string "No more pretending on this island.\n"
	.string "Those lab coats were a costume.\p"
	.string "Do you remember that last battle\n"
	.string "against GIOVANNI? I still have the\l"
	.string "recording.$"

