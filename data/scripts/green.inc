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
	.string "Hey! You're {PLAYER}, right? PROF.\n"
	.string "OAK mentioned you.\p"
	.string "I'm GREEN. Back in the day I stole his\n"
	.string "SQUIRTLE and sold fake items to\l"
	.string "anyone who'd listen. RED can tell you\l"
	.string "all about it.\p"
	.string "I told PROF. OAK the truth, and he\n"
	.string "forgave me. Now I try to look after\l"
	.string "trainers who are just starting out.\p"
	.string "Here, take this. It's a keepsake from\n"
	.string "my running-away days.$"

Green_Text_PalletGift:
	.string "GREEN: That's a SMOKE BALL. It got me\n"
	.string "out of a lot of trouble.\p"
	.string "Use it to escape a wild battle.\n"
	.string "Or a trouble you can't talk your way\l"
	.string "out of. Not that I'd know. Anymore.$"

Green_Text_PalletAgain:
	.string "GREEN: PROF. OAK still gives me a look\n"
	.string "whenever I carry a POKé BALL out of the\l"
	.string "lab. I can't blame him.$"

Green_Text_LavenderIntro:
	.string "Ooooooh! I am the ghost of\n"
	.string "LAVENDER TOWN!\p"
	.string "…Aw, you weren't scared at all? I asked\n"
	.string "the caretaker for this sheet first.\l"
	.string "Honest!\p"
	.string "Everyone here has been so quiet since\n"
	.string "the TOWER. I figured a little laughter\l"
	.string "couldn't hurt.\p"
	.string "Here. A real ghost-hunter needs one of\n"
	.string "these.$"

Green_Text_LavenderGift:
	.string "GREEN: A SPELL TAG. GHOST-type moves hit\n"
	.string "harder when a POKéMON holds it.\p"
	.string "Go easy on the old ghost-hunter, okay?\n"
	.string "I'm still learning.$"

Green_Text_LavenderAgain:
	.string "GREEN: Boo! …Okay, that was weak.\n"
	.string "The kids laughed, though. That counts.$"

Green_Text_NoRoom:
	.string "GREEN: Your BAG is full! Come back when\n"
	.string "you've got room. I'll be here.$"

Green_Text_MtSilver:
	.string "GREEN: Hey, {PLAYER}.\p"
	.string "Even I get quiet up here. RED doesn't\n"
	.string "say much, so I talk enough for both of\l"
	.string "us.\p"
	.string "I used to run from everything: my past,\n"
	.string "my mistakes, the people I'd hurt. Up\l"
	.string "here you just have to stand still.\p"
	.string "RED, BLUE and I started out the same\n"
	.string "week. Funny how far we all got.\p"
	.string "Come find me at the POKéMON LEAGUE. I\n"
	.string "might be sitting in the champion's\l"
	.string "chair. No tricks, I promise.$"
