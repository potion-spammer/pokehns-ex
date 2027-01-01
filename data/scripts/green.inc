@ GREEN: the FRLG girl. Her arc across the game: the older sister who looks after SILVER (JOHTO), then the one who tracks
@ "figures in black" (KANTO; never named as ROCKET), then a composed leader in law enforcement (HOENN; what she is doing
@ stays vague until GIOVANNI falls). A former prankster who has mellowed by the time she reaches MT. SILVER. She is also part of the Johto/Kanto champion rotation (see PokemonLeague_ChampionsRoom_hns).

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
	call PokeGear_RegisterGreen
	giveitem ITEM_SMOKE_BALL
	goto_if_eq VAR_RESULT, FALSE, Green_NoRoom
	setflag FLAG_GREEN_GIFT_PALLET
	msgbox Green_Text_PalletGift, MSGBOX_DEFAULT
	call Green_PalletMoonHint
	release
	end

Green_Pallet_Again::
	msgbox Green_Text_PalletAgain, MSGBOX_DEFAULT
	call Green_PalletMoonHint
	release
	end

Green_PalletMoonHint::
	goto_if_ge VAR_PEWTER_CITY_STATE, 2, Green_UpdateDone
	msgbox Green_Text_MoonHint, MSGBOX_DEFAULT
	return

Green_EventScript_Lavender::
	lock
	faceplayer
	goto_if_set FLAG_GREEN_GIFT_LAVENDER, Green_Lavender_Again
	msgbox Green_Text_LavenderIntro, MSGBOX_DEFAULT
	call PokeGear_RegisterGreen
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

@ GREEN only runs through CHERRYGROVE once, as a cutscene right after SILVER leaves (see CherrygroveCity_hns),
@ so she is always hidden here.
Green_UpdateCherrygrove::
	setflag FLAG_HIDE_GREEN_CHERRYGROVE
Green_UpdateDone::
	return

Green_UpdateGoldenrod::
	setflag FLAG_HIDE_GREEN_GOLDENROD
	goto_if_lt VAR_GOLDENROD_CITY_STATE, 11, Green_UpdateDone
	goto_if_set FLAG_IS_CHAMPION, Green_UpdateDone
	clearflag FLAG_HIDE_GREEN_GOLDENROD
	return

Green_UpdateMtMoon::
	setflag FLAG_HIDE_GREEN_MTMOON
	goto_if_unset FLAG_HIDE_MTMOON_SILVER, Green_UpdateDone
	goto_if_set FLAG_GREEN_MTMOON_DONE, Green_UpdateDone
	clearflag FLAG_HIDE_GREEN_MTMOON
	return

Green_EventScript_Cherrygrove::
	lock
	faceplayer
	msgbox Green_Text_Cherrygrove, MSGBOX_DEFAULT
	call PokeGear_RegisterGreen
	release
	end

Green_EventScript_Goldenrod::
	lock
	faceplayer
	goto_if_set FLAG_GREEN_GIFT_GOLDENROD, Green_Goldenrod_Again
	msgbox Green_Text_Goldenrod, MSGBOX_DEFAULT
	call PokeGear_RegisterGreen
	giveitem ITEM_REVIVE, 3
	goto_if_eq VAR_RESULT, FALSE, Green_NoRoom
	setflag FLAG_GREEN_GIFT_GOLDENROD
	msgbox Green_Text_GoldenrodGift, MSGBOX_DEFAULT
	release
	end

Green_Goldenrod_Again::
	msgbox Green_Text_GoldenrodAgain, MSGBOX_DEFAULT
	release
	end

Green_EventScript_MtMoon::
	lock
	faceplayer
	msgbox Green_Text_MtMoon, MSGBOX_DEFAULT
	call PokeGear_RegisterGreen
	giveitem ITEM_RAZOR_CLAW
	goto_if_eq VAR_RESULT, FALSE, Green_NoRoom
	msgbox Green_Text_MtMoonGift, MSGBOX_DEFAULT
	call PokeGear_RegisterGreen
	closemessage
	setflag FLAG_GREEN_MTMOON_DONE
	setflag FLAG_HIDE_GREEN_MTMOON
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

Green_EventScript_MtSilver::
	lock
	faceplayer
	msgbox Green_Text_MtSilver, MSGBOX_DEFAULT
	call PokeGear_RegisterGreen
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
	.string "whenever I carry a POKé BALL out of\l"
	.string "the lab. I can't blame him.\p"
	.string "…Have you seen {RIVAL} lately? I keep\n"
	.string "looking for a boy with red hair.\p"
	.string "And if you notice people in black near\n"
	.string "the docks, tell me. I'm asking\l"
	.string "everyone.$"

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
	.string "GREEN: A SPELL TAG. GHOST-type moves\n"
	.string "hit harder when a POKéMON holds it.\p"
	.string "Go easy on the old ghost-hunter, okay?\n"
	.string "I'm still learning.$"

Green_Text_LavenderAgain:
	.string "GREEN: Boo! …Okay, that was weak. The\n"
	.string "kids laughed, though. That counts.\p"
	.string "I laugh because it helps. {RIVAL} never\n"
	.string "learned that. I keep hoping he will.\p"
	.string "Some people in black came through\n"
	.string "here last week. They didn't buy\l"
	.string "anything. Nobody here likes that.$"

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

Green_Text_Cherrygrove:
	.string "GREEN: Whoa! Did a boy with long red\n"
	.string "hair just run past? Sharp eyes, worse\l"
	.string "attitude?\p"
	.string "…That was him, wasn't it? I won't\n"
	.string "ask what he took. I've done my share\l"
	.string "of that. I just wish somebody had\l"
	.string "caught me before I got used to it.\p"
	.string "If you see him again, be kind. He'll\n"
	.string "bite. They always do.\p"
	.string "Oh, and I was never here. I'm just\n"
	.string "buying POTIONS.$"

Green_Text_Goldenrod:
	.string "GREEN: {PLAYER}! I saw what happened\n"
	.string "at the RADIO TOWER.\p"
	.string "{RIVAL} was there, wasn't he? He walked\n"
	.string "out like nothing was wrong, didn't he?\p"
	.string "That's how he copes. I know, because I\n"
	.string "used to do the same thing.\p"
	.string "Thank you for not giving up on him.\n"
	.string "Here. A little help for the road.$"

Green_Text_GoldenrodGift:
	.string "GREEN: Those are REVIVES. Silly gift,\n"
	.string "but you can't have too many.\p"
	.string "If you see him before I do, tell him\n"
	.string "his big sister says to eat something.$"

Green_Text_GoldenrodAgain:
	.string "GREEN: Don't tell {RIVAL} I called him\n"
	.string "my little brother. He'd never speak to\l"
	.string "me again.$"

Green_Text_MtMoon:
	.string "GREEN: {PLAYER}! Wait, please.\p"
	.string "I saw the end of that battle from the\n"
	.string "tunnel. He's getting stronger. But he's\l"
	.string "also carrying more than he lets on.\p"
	.string "{RIVAL} and I got out of a bad place\n"
	.string "together a long time ago. He doesn't\l"
	.string "like to be reminded.\p"
	.string "Thank you for fighting him fair. Here.\n"
	.string "It's one of his favorites. If you meet\l"
	.string "him again, I hope it helps.$"

Green_Text_MtMoonGift:
	.string "GREEN: A RAZOR CLAW. He'd never admit\n"
	.string "he likes it.\p"
	.string "I'm going to go find him before he\n"
	.string "does something he regrets. Wish me\l"
	.string "luck.$"

Green_Text_MoonHint:
	.string "GREEN: Oh! Before I forget. {RIVAL} told\n"
	.string "me he was heading to MT. MOON to train.\p"
	.string "If you pass through there, would you\n"
	.string "check on him? He pretends he doesn't\l"
	.string "need anyone. He does.$"
