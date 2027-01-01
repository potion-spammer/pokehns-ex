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
	.string "professors use it as a retreat, and\l"
	.string "BILL's work lets visiting POKéMON\l"
	.string "stretch their legs.\p"
	.string "I'm GREEN. I run the research team\n"
	.string "here and look after the island's\l"
	.string "security.\p"
	.string "Everything is in good hands. Feel\n"
	.string "free to look around, just stay out\l"
	.string "of the restricted areas.$"

FarawayGreenHouse_Text_GreenAgain:
	.string "GREEN: The POKéMON here are in\n"
	.string "good hands. Enjoy the island,\l"
	.string "{PLAYER}.$"

FarawayGreenHouse_Text_GreenAfter:
	.string "GREEN: It's over. Thanks to you,\n"
	.string "{PLAYER}.\p"
	.string "No more pretending on this island.\n"
	.string "Those lab coats were a costume.\p"
	.string "Do you remember that last battle\n"
	.string "against GIOVANNI? I still have the\l"
	.string "recording.$"

