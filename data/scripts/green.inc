@ GREEN: the FRLG girl. A prankster who brings some humor to KANTO (PALLET and LAVENDER) and has mellowed by the time she
@ reaches MT. SILVER. She is also part of the Johto/Kanto champion rotation (see PokemonLeague_ChampionsRoom_hns).

Green_UpdatePallet::
	goto_if_set FLAG_BADGE12_GET, Green_HidePallet
	clearflag FLAG_HIDE_GREEN_PALLET
	return

Green_HidePallet::
	setflag FLAG_HIDE_GREEN_PALLET
	return

Green_UpdateLavender::
	goto_if_unset FLAG_BADGE12_GET, Green_HideLavender
	goto_if_set FLAG_IS_KANTO_CHAMPION, Green_HideLavender
	clearflag FLAG_HIDE_GREEN_LAVENDER
	return

Green_HideLavender::
	setflag FLAG_HIDE_GREEN_LAVENDER
	return

Green_UpdateMtSilver::
	goto_if_unset FLAG_IS_KANTO_CHAMPION, Green_HideMtSilver
	clearflag FLAG_HIDE_GREEN_MTSILVER
	return

Green_HideMtSilver::
	setflag FLAG_HIDE_GREEN_MTSILVER
	return

Green_EventScript_Pallet::
	lock
	faceplayer
	goto_if_set FLAG_GREEN_GIFT_PALLET, Green_Pallet_Again
	msgbox Green_Text_PalletIntro, MSGBOX_DEFAULT
	giveitem ITEM_SMOKE_BALL
	goto_if_eq VAR_RESULT, FALSE, Green_NoRoom
	setflag FLAG_GREEN_GIFT_PALLET
	msgbox Green_Text_PalletGift, MSGBOX_DEFAULT
	release
	end

Green_Pallet_Again::
	msgbox Green_Text_PalletAgain, MSGBOX_DEFAULT
	release
	end

Green_EventScript_Lavender::
	lock
	faceplayer
	goto_if_set FLAG_GREEN_GIFT_LAVENDER, Green_Lavender_Again
	msgbox Green_Text_LavenderIntro, MSGBOX_DEFAULT
	giveitem ITEM_SPELL_TAG
	goto_if_eq VAR_RESULT, FALSE, Green_NoRoom
	setflag FLAG_GREEN_GIFT_LAVENDER
	msgbox Green_Text_LavenderGift, MSGBOX_DEFAULT
	release
	end

Green_Lavender_Again::
	msgbox Green_Text_LavenderAgain, MSGBOX_DEFAULT
	release
	end

Green_NoRoom::
	msgbox Green_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

Green_EventScript_MtSilver::
	lock
	faceplayer
	msgbox Green_Text_MtSilver, MSGBOX_DEFAULT
	release
	end

Green_Text_PalletIntro:
	.string "Psst! You're {PLAYER}, right?\n"
	.string "I'm GREEN. I grew up around here.\p"
	.string "See that mailbox over there? I\n"
	.string "painted a VOLTORB on it. PROF. OAK\l"
	.string "hasn't noticed yet.\p"
	.string "BLUE did, and now he's furious at\n"
	.string "somebody else entirely. Perfect.\p"
	.string "You look like someone who could\n"
	.string "use a clean getaway.$"

Green_Text_PalletGift:
	.string "GREEN: That's a SMOKE BALL. Great\n"
	.string "for slipping away from a wild battle.\p"
	.string "Or a prank gone wrong. Not that I\n"
	.string "would know.$"

Green_Text_PalletAgain:
	.string "GREEN: Shh. Don't tell BLUE where\n"
	.string "the paint went.$"

Green_Text_LavenderIntro:
	.string "Ooooooh! I am the ghost of\n"
	.string "LAVENDER TOWN!\p"
	.string "…Aw, you weren't scared at all?\n"
	.string "It took me an hour to find a bedsheet.\p"
	.string "Everybody here is so gloomy since\n"
	.string "the TOWER. Somebody has to make\l"
	.string "them laugh, so it might as well be\l"
	.string "me.\p"
	.string "Here. A real ghost-hunter needs\n"
	.string "one of these.$"

Green_Text_LavenderGift:
	.string "GREEN: A SPELL TAG. GHOST-type\n"
	.string "moves hit harder when a POKéMON\l"
	.string "holds it.\p"
	.string "Don't tell the caretaker I borrowed\n"
	.string "his bedsheet. I'll give it back.\l"
	.string "Probably.$"

Green_Text_LavenderAgain:
	.string "GREEN: Boo! …Okay, that was weak.\n"
	.string "I'll work on it.$"

Green_Text_NoRoom:
	.string "GREEN: Your BAG is full! Come back\n"
	.string "when you've got room. I'm not going\l"
	.string "anywhere. Probably.$"

Green_Text_MtSilver:
	.string "GREEN: Hey, {PLAYER}.\p"
	.string "Even I get quiet up here. RED doesn't\n"
	.string "say much, so I talk enough for both\l"
	.string "of us.\p"
	.string "I went back and apologized to\n"
	.string "everyone I ever pranked. Okay,\l"
	.string "everyone except BLUE. He still has\l"
	.string "it coming.\p"
	.string "RED, BLUE and I started out the same\n"
	.string "week. Funny how far we all got.\p"
	.string "Come find me at the POKéMON LEAGUE.\n"
	.string "I might be sitting in the champion's\l"
	.string "chair. No tricks, I promise.$"
