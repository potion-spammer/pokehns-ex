@ The other New Bark hero: ETHAN (female player) or LYRA (male player). A friendly rival and ally who shows up
@ around JOHTO and KANTO. All text is written for both so the pronouns are right.

@ VAR_RESULT = TRUE when the other hero is ETHAN (the player is female), FALSE when it is LYRA.
HeroCameo_IsEthan::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, HeroCameo_IsEthanYes
	setvar VAR_RESULT, FALSE
	return

HeroCameo_IsEthanYes::
	setvar VAR_RESULT, TRUE
	return

@ ---- ELM's aide in the lab: the neighbor left on a journey too ----
HeroCameo_ElmAideLine::
	goto_if_set FLAG_HERO_ELM_AIDE_SAID, HeroCameo_Return
	goto_if_unset FLAG_BADGE01_GET, HeroCameo_Return
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_ElmAideEthan
	msgbox HeroCameo_Text_ElmAideLyra, MSGBOX_DEFAULT
	setflag FLAG_HERO_ELM_AIDE_SAID
	return

HeroCameo_ElmAideEthan::
	msgbox HeroCameo_Text_ElmAideEthan, MSGBOX_DEFAULT
	setflag FLAG_HERO_ELM_AIDE_SAID
	return

HeroCameo_Return::
	return

@ ---- The DAY-CARE clerk ----
HeroCameo_DayCareLine::
	goto_if_set FLAG_HERO_DAYCARE_SAID, HeroCameo_Return
	goto_if_unset FLAG_BADGE01_GET, HeroCameo_Return
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_DayCareEthan
	msgbox HeroCameo_Text_DayCareLyra, MSGBOX_DEFAULT
	setflag FLAG_HERO_DAYCARE_SAID
	return

HeroCameo_DayCareEthan::
	msgbox HeroCameo_Text_DayCareEthan, MSGBOX_DEFAULT
	setflag FLAG_HERO_DAYCARE_SAID
	return

HeroCameo_Text_ElmAideLyra:
	.string "Oh, {PLAYER}! Do you know LYRA from\n"
	.string "next door?\p"
	.string "After you left, PROF. ELM gave her\n"
	.string "one of the POKéMON you didn't pick.\p"
	.string "She set off on her own journey the\n"
	.string "very next day!\p"
	.string "She sends a postcard every time she\n"
	.string "catches something new. It's a lot of\l"
	.string "postcards!$"

HeroCameo_Text_ElmAideEthan:
	.string "Oh, {PLAYER}! Do you know ETHAN from\n"
	.string "next door?\p"
	.string "After you left, PROF. ELM gave him\n"
	.string "one of the POKéMON you didn't pick.\p"
	.string "He set off on his own journey the\n"
	.string "very next day!\p"
	.string "He sends us a joke on a postcard\n"
	.string "every time he reaches a new town.$"

HeroCameo_Text_DayCareLyra:
	.string "A girl from NEW BARK TOWN came by\n"
	.string "here, a girl named LYRA.\p"
	.string "She asked about every single baby\n"
	.string "POKéMON in the house, and she had a\l"
	.string "better eye for them than I do!\p"
	.string "She said she was off to catch them\n"
	.string "all. I hope she's looking after\l"
	.string "herself.$"

HeroCameo_Text_DayCareEthan:
	.string "Oh, you know my son ETHAN? I'm his\n"
	.string "father!\p"
	.string "He grew up in this house, surrounded\n"
	.string "by baby POKéMON.\p"
	.string "He left with a POKéMON from PROF.\n"
	.string "ELM, and he calls us whenever\l"
	.string "there's a new egg to talk about.$"

@ The other hero's sprite: VAR_OBJ_GFX_ID_D. ETHAN (GOLD sprite) for a female player, LYRA (KRIS sprite) for a male player.
HeroCameo_SetGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, HeroCameo_SetGfxEthan
	setvar VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_KRIS_NORMAL_HNS
	return

HeroCameo_SetGfxEthan::
	setvar VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_GOLD_NORMAL_HNS
	return

@ ---- GOLDENROD CITY: a short chat in front of the RADIO TOWER, no battle (after the third badge) ----
HeroCameo_UpdateGoldenrod::
	call HeroCameo_SetGfx
	goto_if_set FLAG_HERO_GOLDENROD_DONE, HeroCameo_HideGoldenrod
	goto_if_unset FLAG_BADGE03_GET, HeroCameo_HideGoldenrod
	clearflag FLAG_HIDE_HERO_GOLDENROD
	return

HeroCameo_HideGoldenrod::
	setflag FLAG_HIDE_HERO_GOLDENROD
	return

HeroCameo_EventScript_Goldenrod::
	lock
	faceplayer
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_GoldenrodEthan
	msgbox HeroCameo_Text_GoldenrodLyra, MSGBOX_DEFAULT
	goto HeroCameo_GoldenrodEnd

HeroCameo_GoldenrodEthan::
	msgbox HeroCameo_Text_GoldenrodEthan, MSGBOX_DEFAULT
	goto HeroCameo_GoldenrodEnd

HeroCameo_GoldenrodEnd::
	closemessage
	setflag FLAG_HERO_GOLDENROD_DONE
	setflag FLAG_HIDE_HERO_GOLDENROD
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HERO_GOLDENROD
	fadescreen FADE_FROM_BLACK
	release
	end

HeroCameo_Text_GoldenrodLyra:
	.string "LYRA: {PLAYER}! It really is you!\p"
	.string "Remember I showed you how to catch\n"
	.string "POKéMON back on ROUTE 29? I think\l"
	.string "you've gotten the hang of it.\p"
	.string "I'm just passing through. I can't\n"
	.string "sit still when there's a POKéMON\l"
	.string "I haven't caught yet!\p"
	.string "You're a few steps ahead of me, but\n"
	.string "I'll catch up. Keep going!$"

HeroCameo_Text_GoldenrodEthan:
	.string "ETHAN: Hey, {PLAYER}! Look who it\n"
	.string "is!\p"
	.string "Remember when I showed you how to\n"
	.string "catch POKéMON on ROUTE 29? You\l"
	.string "owe me one!\p"
	.string "I'm just passing through. Dad says\n"
	.string "I should call home more, so don't\l"
	.string "tell him you saw me, okay?\p"
	.string "You're a few steps ahead of me, but\n"
	.string "not for long. See you around!$"
