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
