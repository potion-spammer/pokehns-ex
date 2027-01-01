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

@ STR_VAR_2 = the other hero's name (ETHAN for a female player, LYRA for a male player).
HeroCameo_BufferName::
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_BufferNameEthan
	bufferstring STR_VAR_2, HeroCameo_Text_NameLyra
	return

HeroCameo_BufferNameEthan::
	bufferstring STR_VAR_2, HeroCameo_Text_NameEthan
	return

HeroCameo_Text_NameEthan:
	.string "ETHAN$"

HeroCameo_Text_NameLyra:
	.string "LYRA$"

@ ---- NEW BARK TOWN: the neighbor stands at the west exit until the journey is under way ----
HeroCameo_UpdateNewBark::
	call HeroCameo_SetGfx
	goto_if_ge VAR_NEWBARK_TOWN_STATE, 5, HeroCameo_HideNewBark
	clearflag FLAG_HIDE_HERO_NEWBARK
	return

HeroCameo_HideNewBark::
	setflag FLAG_HIDE_HERO_NEWBARK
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
	call PokeGear_RegisterHero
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

@ ---- Battle dispatch: VAR_0x8004 = scene (1..3). One trainer per scene, hero and ace. ----
@ The ace is the next JOHTO starter in the cycle after the player's own: Chikorita -> Typhlosion,
@ Cyndaquil -> Feraligatr, Totodile -> Meganium.
HeroCameo_Battle::
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_BattleEthan
	goto HeroCameo_BattleLyra

HeroCameo_BattleEthan::
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, HeroCameo_BattleEthanFeraligatr
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, HeroCameo_BattleEthanMeganium
	goto HeroCameo_BattleEthanTyphlosion

HeroCameo_BattleEthanTyphlosion::
	goto_if_eq VAR_0x8004, 2, HeroCameo_BattleEthanTyphlosion2
	goto_if_eq VAR_0x8004, 3, HeroCameo_BattleEthanTyphlosion3
	trainerbattle_no_intro TRAINER_HERO_S1_ETHAN_TYPHLOSION, HeroCameo_Text_Win1Ethan
	return

HeroCameo_BattleEthanTyphlosion2::
	trainerbattle_no_intro TRAINER_HERO_S2_ETHAN_TYPHLOSION, HeroCameo_Text_Win2Ethan
	return

HeroCameo_BattleEthanTyphlosion3::
	trainerbattle_no_intro TRAINER_HERO_S3_ETHAN_TYPHLOSION, HeroCameo_Text_Win3Ethan
	return

HeroCameo_BattleEthanFeraligatr::
	goto_if_eq VAR_0x8004, 2, HeroCameo_BattleEthanFeraligatr2
	goto_if_eq VAR_0x8004, 3, HeroCameo_BattleEthanFeraligatr3
	trainerbattle_no_intro TRAINER_HERO_S1_ETHAN_FERALIGATR, HeroCameo_Text_Win1Ethan
	return

HeroCameo_BattleEthanFeraligatr2::
	trainerbattle_no_intro TRAINER_HERO_S2_ETHAN_FERALIGATR, HeroCameo_Text_Win2Ethan
	return

HeroCameo_BattleEthanFeraligatr3::
	trainerbattle_no_intro TRAINER_HERO_S3_ETHAN_FERALIGATR, HeroCameo_Text_Win3Ethan
	return

HeroCameo_BattleEthanMeganium::
	goto_if_eq VAR_0x8004, 2, HeroCameo_BattleEthanMeganium2
	goto_if_eq VAR_0x8004, 3, HeroCameo_BattleEthanMeganium3
	trainerbattle_no_intro TRAINER_HERO_S1_ETHAN_MEGANIUM, HeroCameo_Text_Win1Ethan
	return

HeroCameo_BattleEthanMeganium2::
	trainerbattle_no_intro TRAINER_HERO_S2_ETHAN_MEGANIUM, HeroCameo_Text_Win2Ethan
	return

HeroCameo_BattleEthanMeganium3::
	trainerbattle_no_intro TRAINER_HERO_S3_ETHAN_MEGANIUM, HeroCameo_Text_Win3Ethan
	return

HeroCameo_BattleLyra::
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, HeroCameo_BattleLyraFeraligatr
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, HeroCameo_BattleLyraMeganium
	goto HeroCameo_BattleLyraTyphlosion

HeroCameo_BattleLyraTyphlosion::
	goto_if_eq VAR_0x8004, 2, HeroCameo_BattleLyraTyphlosion2
	goto_if_eq VAR_0x8004, 3, HeroCameo_BattleLyraTyphlosion3
	trainerbattle_no_intro TRAINER_HERO_S1_LYRA_TYPHLOSION, HeroCameo_Text_Win1Lyra
	return

HeroCameo_BattleLyraTyphlosion2::
	trainerbattle_no_intro TRAINER_HERO_S2_LYRA_TYPHLOSION, HeroCameo_Text_Win2Lyra
	return

HeroCameo_BattleLyraTyphlosion3::
	trainerbattle_no_intro TRAINER_HERO_S3_LYRA_TYPHLOSION, HeroCameo_Text_Win3Lyra
	return

HeroCameo_BattleLyraFeraligatr::
	goto_if_eq VAR_0x8004, 2, HeroCameo_BattleLyraFeraligatr2
	goto_if_eq VAR_0x8004, 3, HeroCameo_BattleLyraFeraligatr3
	trainerbattle_no_intro TRAINER_HERO_S1_LYRA_FERALIGATR, HeroCameo_Text_Win1Lyra
	return

HeroCameo_BattleLyraFeraligatr2::
	trainerbattle_no_intro TRAINER_HERO_S2_LYRA_FERALIGATR, HeroCameo_Text_Win2Lyra
	return

HeroCameo_BattleLyraFeraligatr3::
	trainerbattle_no_intro TRAINER_HERO_S3_LYRA_FERALIGATR, HeroCameo_Text_Win3Lyra
	return

HeroCameo_BattleLyraMeganium::
	goto_if_eq VAR_0x8004, 2, HeroCameo_BattleLyraMeganium2
	goto_if_eq VAR_0x8004, 3, HeroCameo_BattleLyraMeganium3
	trainerbattle_no_intro TRAINER_HERO_S1_LYRA_MEGANIUM, HeroCameo_Text_Win1Lyra
	return

HeroCameo_BattleLyraMeganium2::
	trainerbattle_no_intro TRAINER_HERO_S2_LYRA_MEGANIUM, HeroCameo_Text_Win2Lyra
	return

HeroCameo_BattleLyraMeganium3::
	trainerbattle_no_intro TRAINER_HERO_S3_LYRA_MEGANIUM, HeroCameo_Text_Win3Lyra
	return


@ ---- Scene 1: VERMILION CITY, on arrival in KANTO. A friendly first battle. ----
HeroCameo_UpdateVermilion::
	call HeroCameo_SetGfx
	goto_if_set FLAG_HERO_S1_DONE, HeroCameo_HideVermilion
	goto_if_unset FLAG_BADGE08_GET, HeroCameo_HideVermilion
	clearflag FLAG_HIDE_HERO_VERMILION
	return

HeroCameo_HideVermilion::
	setflag FLAG_HIDE_HERO_VERMILION
	return

HeroCameo_EventScript_Vermilion::
	lock
	faceplayer
	goto_if_set FLAG_HERO_S1_BATTLED, HeroCameo_Scene1Gift
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_Scene1IntroEthan
	msgbox HeroCameo_Text_Intro1Lyra, MSGBOX_DEFAULT
	goto HeroCameo_Scene1Fight

HeroCameo_Scene1IntroEthan::
	msgbox HeroCameo_Text_Intro1Ethan, MSGBOX_DEFAULT
	goto HeroCameo_Scene1Fight

HeroCameo_Scene1Fight::
	setvar VAR_0x8004, 1
	call HeroCameo_Battle
	setflag FLAG_HERO_S1_BATTLED
	goto HeroCameo_Scene1Gift

HeroCameo_Scene1Gift::
	giveitem ITEM_ULTRA_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_Scene1AfterEthan
	msgbox HeroCameo_Text_After1Lyra, MSGBOX_DEFAULT
	goto HeroCameo_Scene1End

HeroCameo_Scene1AfterEthan::
	msgbox HeroCameo_Text_After1Ethan, MSGBOX_DEFAULT
	goto HeroCameo_Scene1End

HeroCameo_Scene1End::
	closemessage
	setflag FLAG_HERO_S1_DONE
	setflag FLAG_HIDE_HERO_VERMILION
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HERO_VERMILION
	fadescreen FADE_FROM_BLACK
	release
	end

HeroCameo_Text_Intro1Ethan:
	.string "ETHAN: {PLAYER}! Over here!\p"
	.string "You made it all the way to KANTO!\n"
	.string "I was starting to think I'd have to\l"
	.string "teach you how to catch POKéMON all\l"
	.string "over again.\p"
	.string "PROF. ELM gave me one of the\n"
	.string "POKéMON you left behind, and my\l"
	.string "whole team has been raised with\l"
	.string "lots of love.\p"
	.string "Let's see how yours stacks up!$"

HeroCameo_Text_Win1Ethan:
	.string "ETHAN: Whoa! …That was a fluke. I'm\n"
	.string "saying it was a fluke.\p"
	.string "Okay, fine, you're strong, {PLAYER}.\n"
	.string "I'll still want a rematch. Obviously.$"

HeroCameo_Text_After1Ethan:
	.string "ETHAN: A breeder always shares.\n"
	.string "Those BALLS are for you!\p"
	.string "I won't be behind for long, so keep\n"
	.string "moving. See you down the road!$"

HeroCameo_Text_Intro1Lyra:
	.string "LYRA: {PLAYER}! You're in KANTO\n"
	.string "already!\p"
	.string "I've caught more POKéMON on the way\n"
	.string "here than I can count, and every one\l"
	.string "is a friend.\p"
	.string "PROF. ELM gave me one of the\n"
	.string "POKéMON you didn't pick. We've been\l"
	.string "inseparable ever since.\p"
	.string "Show me what you've learned since\n"
	.string "ROUTE 29!$"

HeroCameo_Text_Win1Lyra:
	.string "LYRA: Wow! You didn't flinch once,\n"
	.string "{PLAYER}. I love that.\p"
	.string "That was a great battle.$"

HeroCameo_Text_After1Lyra:
	.string "LYRA: A catcher always keeps spares.\n"
	.string "Use those on something rare!\p"
	.string "I'll see you again soon!$"

@ ---- Scene 2: CELADON CITY, around the 12th badge. A tip and a present. ----
HeroCameo_UpdateCeladon::
	call HeroCameo_SetGfx
	goto_if_set FLAG_HERO_S2_DONE, HeroCameo_HideCeladon
	goto_if_unset FLAG_BADGE12_GET, HeroCameo_HideCeladon
	clearflag FLAG_HIDE_HERO_CELADON
	return

HeroCameo_HideCeladon::
	setflag FLAG_HIDE_HERO_CELADON
	return

HeroCameo_EventScript_Celadon::
	lock
	faceplayer
	goto_if_set FLAG_HERO_S2_BATTLED, HeroCameo_Scene2Gift
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_Scene2IntroEthan
	msgbox HeroCameo_Text_Intro2Lyra, MSGBOX_DEFAULT
	goto HeroCameo_Scene2Fight

HeroCameo_Scene2IntroEthan::
	msgbox HeroCameo_Text_Intro2Ethan, MSGBOX_DEFAULT
	goto HeroCameo_Scene2Fight

HeroCameo_Scene2Fight::
	setvar VAR_0x8004, 2
	call HeroCameo_Battle
	setflag FLAG_HERO_S2_BATTLED
	goto HeroCameo_Scene2Gift

HeroCameo_Scene2Gift::
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_Scene2GiftEthan
	giveitem ITEM_QUICK_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox HeroCameo_Text_After2Lyra, MSGBOX_DEFAULT
	goto HeroCameo_Scene2End

HeroCameo_Scene2GiftEthan::
	giveitem ITEM_LUCKY_EGG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox HeroCameo_Text_After2Ethan, MSGBOX_DEFAULT
	goto HeroCameo_Scene2End

HeroCameo_Scene2End::
	closemessage
	setflag FLAG_HERO_S2_DONE
	setflag FLAG_HIDE_HERO_CELADON
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HERO_CELADON
	fadescreen FADE_FROM_BLACK
	release
	end

HeroCameo_Text_Intro2Ethan:
	.string "ETHAN: {PLAYER}! Of all places!\p"
	.string "I only came to CELADON for the GAME\n"
	.string "CORNER. Also ERIKA's gym. For the\l"
	.string "flowers. Purely for the flowers.\p"
	.string "A breeder has principles, and I'm\n"
	.string "leaving with nothing but a good\l"
	.string "rematch.\p"
	.string "I've been raising a new batch since\n"
	.string "VERMILION. Let's see who's ahead!$"

HeroCameo_Text_Win2Ethan:
	.string "ETHAN: Hah! …Hah. Still a step behind\n"
	.string "you. But only one step!\p"
	.string "That's what I get for gambling on\n"
	.string "VOLTORB FLIP. I blame the Voltorb.$"

HeroCameo_Text_After2Ethan:
	.string "ETHAN: Here, a LUCKY EGG! One of my\n"
	.string "baby POKéMON's favorites.\p"
	.string "A breeder's tip: moves pass down\n"
	.string "from parents to their EGGS at the\l"
	.string "DAY-CARE. Pick the parents wisely!\p"
	.string "Take care, {PLAYER}. I'll see you\n"
	.string "at the top!$"

HeroCameo_Text_Intro2Lyra:
	.string "LYRA: {PLAYER}! Over here!\p"
	.string "I just caught the rarest thing in\n"
	.string "CELADON: a decent haircut.\p"
	.string "Okay, not really. But I'm in the\n"
	.string "mood for a battle. My team's ready\l"
	.string "for yours!$"

HeroCameo_Text_Win2Lyra:
	.string "LYRA: Ooh! Charging in like that takes\n"
	.string "guts. You've gotten really good at\l"
	.string "this!$"

HeroCameo_Text_After2Lyra:
	.string "LYRA: Here, take these QUICK BALLS!\p"
	.string "A catcher's tip: throw a QUICK BALL\n"
	.string "first thing in battle, and weaken\l"
	.string "them to just a sliver of HP before\l"
	.string "any other BALL!\p"
	.string "Every POKéMON has a weak spot, and\n"
	.string "so does every BALL. Good luck,\l"
	.string "{PLAYER}!$"

@ ---- Scene 3: INDIGO PLATEAU, before the KANTO LEAGUE. The send-off, and the partner calls. ----
HeroCameo_UpdatePlateau::
	call HeroCameo_SetGfx
	goto_if_set FLAG_HERO_S3_DONE, HeroCameo_HidePlateau
	goto_if_set FLAG_IS_KANTO_CHAMPION, HeroCameo_HidePlateau
	goto_if_unset FLAG_BADGE16_GET, HeroCameo_HidePlateau
	clearflag FLAG_HIDE_HERO_PLATEAU
	return

HeroCameo_HidePlateau::
	setflag FLAG_HIDE_HERO_PLATEAU
	return

HeroCameo_EventScript_Plateau::
	lock
	faceplayer
	goto_if_set FLAG_HERO_S3_BATTLED, HeroCameo_Scene3Gift
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_Scene3IntroEthan
	msgbox HeroCameo_Text_Intro3Lyra, MSGBOX_DEFAULT
	goto HeroCameo_Scene3Fight

HeroCameo_Scene3IntroEthan::
	msgbox HeroCameo_Text_Intro3Ethan, MSGBOX_DEFAULT
	goto HeroCameo_Scene3Fight

HeroCameo_Scene3Fight::
	setvar VAR_0x8004, 3
	call HeroCameo_Battle
	setflag FLAG_HERO_S3_BATTLED
	goto HeroCameo_Scene3Gift

HeroCameo_Scene3Gift::
	giveitem ITEM_RARE_CANDY, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_Scene3AfterEthan
	msgbox HeroCameo_Text_After3Lyra, MSGBOX_DEFAULT
	goto HeroCameo_Scene3Call

HeroCameo_Scene3AfterEthan::
	msgbox HeroCameo_Text_After3Ethan, MSGBOX_DEFAULT
	goto HeroCameo_Scene3Call

HeroCameo_Scene3Call::
	goto_if_unset FLAG_PARTNER_MET, HeroCameo_Scene3End
	closemessage
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_Scene3CallEthan
	pokenavcall HeroCameo_Text_Call3Lyra
	waitmessage
	delay 30
	msgbox HeroCameo_Text_Reply3Lyra, MSGBOX_DEFAULT
	goto HeroCameo_Scene3End

HeroCameo_Scene3CallEthan::
	pokenavcall HeroCameo_Text_Call3Ethan
	waitmessage
	delay 30
	msgbox HeroCameo_Text_Reply3Ethan, MSGBOX_DEFAULT
	goto HeroCameo_Scene3End

HeroCameo_Scene3End::
	closemessage
	setflag FLAG_HERO_S3_DONE
	setflag FLAG_HIDE_HERO_PLATEAU
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HERO_PLATEAU
	fadescreen FADE_FROM_BLACK
	release
	end

HeroCameo_Text_Intro3Ethan:
	.string "ETHAN: {PLAYER}! You made it to the\n"
	.string "KANTO LEAGUE!\p"
	.string "Win or lose, I just love watching\n"
	.string "you battle. You always look like\l"
	.string "you're having the time of your life.\p"
	.string "One last warm-up before the big one.\n"
	.string "Don't hold back!$"

HeroCameo_Text_Win3Ethan:
	.string "ETHAN: …Fine. I lost. I'm calling it a\n"
	.string "draw in my head, but I lost.\p"
	.string "That's my friend, though! Now go win\n"
	.string "this thing!$"

HeroCameo_Text_After3Ethan:
	.string "ETHAN: Take these RARE CANDIES. A\n"
	.string "little something for the finish\l"
	.string "line.\p"
	.string "I'll be cheering from the stands,\n"
	.string "and probably lost in the hallway.$"

HeroCameo_Text_Call3Ethan:
	.string "{PARTNER}: {PLAYER}, I'm cheering for\n"
	.string "you at the KANTO LEAGUE!\p"
	.string "Is that ETHAN with you? Tell him hi,\n"
	.string "and don't let him distract you!$"

HeroCameo_Text_Reply3Ethan:
	.string "ETHAN: Is that {PARTNER}? Hi! I'm\n"
	.string "distracting no one, I swear!\p"
	.string "You've got great friends, {PLAYER}.\n"
	.string "Now go show them how it's done!$"

HeroCameo_Text_Intro3Lyra:
	.string "LYRA: {PLAYER}! You made it to the\n"
	.string "KANTO LEAGUE!\p"
	.string "Win or lose, I love watching you\n"
	.string "battle. You always look like you're\l"
	.string "having the time of your life.\p"
	.string "One last warm-up before the big one.\n"
	.string "Don't hold back!$"

HeroCameo_Text_Win3Lyra:
	.string "LYRA: That was brave. Really brave.\n"
	.string "That's my friend!\p"
	.string "Now go win this thing!$"

HeroCameo_Text_After3Lyra:
	.string "LYRA: Take these RARE CANDIES. A\n"
	.string "little something for the finish\l"
	.string "line.\p"
	.string "I'll be cheering from the stands!$"

HeroCameo_Text_Call3Lyra:
	.string "{PARTNER}: {PLAYER}, I'm cheering for\n"
	.string "you at the KANTO LEAGUE!\p"
	.string "Is that LYRA with you? Tell her hi,\n"
	.string "and don't let her distract you!$"

HeroCameo_Text_Reply3Lyra:
	.string "LYRA: Is that {PARTNER}? Hi! I'm\n"
	.string "not distracting anyone, I promise!\p"
	.string "You've got great friends, {PLAYER}.\n"
	.string "Now go show them how it's done!$"

@ ---- Rumors (VIOLET / GOLDENROD / ECRUTEAK) and PokeGear calls about the other New Bark hero ----
@ The young man in VIOLET CITY wanders, spots the player and walks up to talk (no battle). After that first talk he
@ is swapped for an identical copy (second object) that only says the "I wish I could go on an adventure" line.
HeroCameo_EventScript_RumorViolet::
	lock
	faceplayer
	call HeroCameo_BufferName
	msgbox HeroCameo_Text_RumorViolet, MSGBOX_DEFAULT
	closemessage
	getobjectxy LOCALID_VIOLET_RUMOR_A, CURRENT_POSITION, VAR_0x8004, VAR_0x8005
	setobjectxyperm LOCALID_VIOLET_RUMOR_B, VAR_0x8004, VAR_0x8005
	setflag FLAG_VIOLET_RUMOR_TALKED
	clearflag FLAG_HIDE_VIOLET_RUMOR_B
	removeobject LOCALID_VIOLET_RUMOR_A
	addobject LOCALID_VIOLET_RUMOR_B
	release
	end

HeroCameo_EventScript_RumorVioletAgain::
	lock
	faceplayer
	msgbox HeroCameo_Text_RumorVioletAgain, MSGBOX_DEFAULT
	release
	end

HeroCameo_EventScript_RumorGoldenrod::
	lock
	faceplayer
	call HeroCameo_BufferName
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_RumorGoldenrodEthan
	msgbox HeroCameo_Text_RumorGoldenrodLyra, MSGBOX_DEFAULT
	release
	end

HeroCameo_RumorGoldenrodEthan::
	msgbox HeroCameo_Text_RumorGoldenrodEthan, MSGBOX_DEFAULT
	release
	end

HeroCameo_EventScript_RumorEcruteak::
	lock
	faceplayer
	call HeroCameo_BufferName
	msgbox HeroCameo_Text_RumorEcruteak, MSGBOX_DEFAULT
	release
	end

HeroCameo_Text_RumorViolet:
	.string "Are you from NEW BARK TOWN?\p"
	.string "Another trainer from your town just\n"
	.string "passed by here.\p"
	.string "I believe the name was {STR_VAR_2}.$"

HeroCameo_Text_RumorVioletAgain:
	.string "I wish I could go on an adventure\n"
	.string "like yours someday.\p"
	.string "I'd start by seeing every town\n"
	.string "in JOHTO!$"

HeroCameo_Text_RumorGoldenrodEthan:
	.string "I saw ETHAN at the DAY-CARE! He is\n"
	.string "always fussing over the eggs.\p"
	.string "He says every POKéMON deserves a\n"
	.string "good start in life.$"

HeroCameo_Text_RumorGoldenrodLyra:
	.string "Have you met LYRA? She has a net\n"
	.string "full of POKéMON and a notebook.\p"
	.string "She says she wants to meet every\n"
	.string "single species there is!$"

HeroCameo_Text_RumorEcruteak:
	.string "Somebody called {STR_VAR_2} was asking\n"
	.string "about the way to KANTO.\p"
	.string "Said there are so many POKéMON out\n"
	.string "there to see, one life isn't\l"
	.string "enough.$"

@ PokeGear calls (src/tiers.c: HeroCall_TryTrigger). VAR_0x8004 = 1 when match calls are disabled.
HeroCall_EventScript_1::
	lockall
	call HeroCameo_BufferName
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCall_1_Ethan
	goto_if_eq VAR_0x8004, 1, HeroCall_1_LyraDirect
	pokenavcall HeroCall_Text_1Lyra
	waitmessage
	delay 30
	goto HeroCall_End

HeroCall_1_LyraDirect::
	msgbox HeroCall_Text_1Lyra, MSGBOX_DEFAULT
	goto HeroCall_End

HeroCall_1_Ethan::
	goto_if_eq VAR_0x8004, 1, HeroCall_1_EthanDirect
	pokenavcall HeroCall_Text_1Ethan
	waitmessage
	delay 30
	goto HeroCall_End

HeroCall_1_EthanDirect::
	msgbox HeroCall_Text_1Ethan, MSGBOX_DEFAULT
	goto HeroCall_End

HeroCall_EventScript_2::
	lockall
	call HeroCameo_BufferName
	goto_if_eq VAR_0x8004, 1, HeroCall_2_Direct
	pokenavcall HeroCall_Text_2
	waitmessage
	delay 30
	goto HeroCall_End

HeroCall_2_Direct::
	msgbox HeroCall_Text_2, MSGBOX_DEFAULT
	goto HeroCall_End

HeroCall_EventScript_3::
	lockall
	call HeroCameo_BufferName
	goto_if_eq VAR_0x8004, 1, HeroCall_3_Direct
	pokenavcall HeroCall_Text_3
	waitmessage
	delay 30
	goto HeroCall_End

HeroCall_3_Direct::
	msgbox HeroCall_Text_3, MSGBOX_DEFAULT
	goto HeroCall_End

HeroCall_End::
	closemessage
	releaseall
	end

HeroCall_Text_1Ethan:
	.string "ETHAN: Hey, {PLAYER}! It's ETHAN!\p"
	.string "I heard you got the CERULEAN\n"
	.string "BADGE. Nice work!\p"
	.string "I found a lonely egg on the road\n"
	.string "yesterday. Nobody has claimed it,\l"
	.string "so I'm looking after it.\p"
	.string "Keep going. I'll see you around!$"

HeroCall_Text_1Lyra:
	.string "LYRA: Hi, {PLAYER}! It's LYRA!\p"
	.string "I heard you got the CERULEAN\n"
	.string "BADGE. Nice work!\p"
	.string "I'm doing fieldwork for PROF. OAK.\n"
	.string "Did you know there are POKéMON on\l"
	.string "these routes I've never even seen?\p"
	.string "Keep going. I'll see you around!$"

HeroCall_Text_2:
	.string "{STR_VAR_2}: {PLAYER}, it's me!\p"
	.string "People keep telling me about a\n"
	.string "trainer who's beating gym after\l"
	.string "gym. I told them I know you.\p"
	.string "Don't think I'm giving up on a\n"
	.string "rematch. I'm training hard!$"

HeroCall_Text_3:
	.string "{STR_VAR_2}: {PLAYER}! You're about to\n"
	.string "challenge the POKéMON LEAGUE!\p"
	.string "I can't tell you how proud I am.\n"
	.string "From the same little town, too!\p"
	.string "Go get 'em. I'll be cheering for\n"
	.string "you the whole way!$"

@ ---- PALLET TOWN LAB: the other hero drops by once the INDIGO PLATEAU scene is over ----
HeroCameo_SetGfxF::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, HeroCameo_SetGfxFEthan
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_KRIS_NORMAL_HNS
	return

HeroCameo_SetGfxFEthan::
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_GOLD_NORMAL_HNS
	return

PalletTown_Lab_OnTransition::
	call HeroCameo_SetGfxF
	goto_if_set FLAG_HERO_S3_DONE, HeroCameo_ShowLab
	setflag FLAG_HIDE_HERO_LAB
	end

HeroCameo_ShowLab::
	clearflag FLAG_HIDE_HERO_LAB
	end

HeroCameo_EventScript_Lab::
	lock
	faceplayer
	call HeroCameo_BufferName
	goto_if_set FLAG_IS_HOENN_CHAMPION, HeroCameo_LabKeeper
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_LabEthan
	goto_if_set FLAG_HERO_LAB_GIFT, HeroCameo_LabLyraAgain
	msgbox HeroCameo_Text_LabLyra, MSGBOX_DEFAULT
	goto HeroCameo_LabGift

HeroCameo_LabLyraAgain::
	goto_if_set FLAG_TRAIL_CALL3, HeroCameo_LabTrail
	msgbox HeroCameo_Text_LabLyraAgain, MSGBOX_DEFAULT
	release
	end

HeroCameo_LabEthan::
	goto_if_set FLAG_HERO_LAB_GIFT, HeroCameo_LabEthanAgain
	msgbox HeroCameo_Text_LabEthan, MSGBOX_DEFAULT
	goto HeroCameo_LabGift

HeroCameo_LabEthanAgain::
	goto_if_set FLAG_TRAIL_CALL3, HeroCameo_LabTrail
	msgbox HeroCameo_Text_LabEthanAgain, MSGBOX_DEFAULT
	release
	end

HeroCameo_LabGift::
	checkitemspace ITEM_PP_UP, 3
	goto_if_eq VAR_RESULT, FALSE, HeroCameo_LabNoRoom
	giveitem ITEM_PP_UP, 3
	setflag FLAG_HERO_LAB_GIFT
	release
	end

HeroCameo_LabNoRoom::
	msgbox HeroCameo_Text_LabNoRoom, MSGBOX_DEFAULT
	release
	end

HeroCameo_Text_LabLyra:
	.string "LYRA: {PLAYER}! I work here now,\n"
	.string "helping PROF. OAK with his research.\p"
	.string "Remember how I said I wanted to\n"
	.string "meet every POKéMON? Well, he has\l"
	.string "let me get a lot closer.\p"
	.string "Here, take these. They turn up\n"
	.string "in my fieldwork all the time.$"

HeroCameo_Text_LabLyraAgain:
	.string "LYRA: The notes are piling up, but\n"
	.string "I love every minute of it!$"

HeroCameo_Text_LabEthan:
	.string "ETHAN: {PLAYER}! I'm just here to\n"
	.string "compare notes with PROF. OAK on how\l"
	.string "POKéMON hatch and grow.\p"
	.string "He knows a lot more than I do.\n"
	.string "Here, take these. I found a few\l"
	.string "more than I could use.$"

HeroCameo_Text_LabEthanAgain:
	.string "ETHAN: PROF. OAK has so many\n"
	.string "stories. I could listen all day.$"

HeroCameo_Text_LabNoRoom:
	.string "Your BAG is full. Come back when you\n"
	.string "have room!$"

@ Post-finale PokeGear call: the ex-rival finally thaws, mirroring Wally's family.
ExRivalCall_EventScript::
	lockall
	goto_if_eq VAR_0x8004, 1, ExRivalCall_Direct
	pokenavcall ExRivalCall_Text
	waitmessage
	delay 30
	goto HeroCall_End

ExRivalCall_Direct::
	msgbox ExRivalCall_Text, MSGBOX_DEFAULT
	goto HeroCall_End

@ Earlier, right after the WEATHER INSTITUTE tag battle: the ex-rival cannot quite hide that they still care.
ExRivalCall0_EventScript::
	lockall
	goto_if_eq VAR_0x8004, 1, ExRivalCall0_Direct
	pokenavcall ExRivalCall0_Text
	waitmessage
	delay 30
	goto HeroCall_End

ExRivalCall0_Direct::
	msgbox ExRivalCall0_Text, MSGBOX_DEFAULT
	goto HeroCall_End

ExRivalCall0_Text:
	.string "{EXRIVAL}: Hey, {PLAYER}. Listen.\p"
	.string "Dad told me about the WEATHER\n"
	.string "INSTITUTE. TEAM AQUA and TEAM MAGMA,\l"
	.string "both at once.\p"
	.string "Is {PARTNER} okay? Dad keeps asking. So do I, a\n"
	.string "little. One summer counts.\p"
	.string "…Don't tell them I called.$"

ExRivalCall_Text:
	.string "{EXRIVAL}: Hey, it's me.\p"
	.string "I watched what you did at the SPACE\n"
	.string "CENTER on the news. All of it.\p"
	.string "I was a little snippy at first, wasn't\n"
	.string "I? It was one summer, and you two look\l"
	.string "great together. Or like great friends.\p"
	.string "I'm still going to beat you someday.\n"
	.string "But as a friend. Deal?$"

@ GREEN's PokeGear calls during the HOENN story (she looks after SILVER, Pokemon Adventures): H1 early, H2 after the truce,
@ and a final one after SILVER leaves with GIOVANNI.
@ KANTO trail calls (src/tiers.c): GREEN, then the other hero, then GREEN again. The "figures in black" have left KANTO
@ (GREEN never names them here; she is the older sister turning into the one who tracks them).
TrailCall_EventScript_1::
	lockall
	goto_if_eq VAR_0x8004, 1, TrailCall_1_Direct
	pokenavcall TrailCall_Text_1
	waitmessage
	delay 30
	goto HeroCall_End

TrailCall_1_Direct::
	msgbox TrailCall_Text_1, MSGBOX_DEFAULT
	goto HeroCall_End

TrailCall_EventScript_2::
	lockall
	call HeroCameo_BufferName
	goto_if_eq VAR_0x8004, 1, TrailCall_2_Direct
	pokenavcall TrailCall_Text_2
	waitmessage
	delay 30
	goto HeroCall_End

TrailCall_2_Direct::
	msgbox TrailCall_Text_2, MSGBOX_DEFAULT
	goto HeroCall_End

TrailCall_EventScript_3::
	lockall
	goto_if_eq VAR_0x8004, 1, TrailCall_3_Direct
	pokenavcall TrailCall_Text_3
	waitmessage
	delay 30
	goto HeroCall_End

TrailCall_3_Direct::
	msgbox TrailCall_Text_3, MSGBOX_DEFAULT
	goto HeroCall_End

TrailCall_Text_1:
	.string "GREEN: {PLAYER}, it's GREEN. The\n"
	.string "MAGNET TRAIN is running again. Good\l"
	.string "work.\p"
	.string "I rode it to SAFFRON, then walked to\n"
	.string "CELADON. Some figures in black were\l"
	.string "hauling crates out from under the old\l"
	.string "GAME CORNER, in a hurry.\p"
	.string "They dropped a shipping slip. Crates\n"
	.string "for the port, no destination.\p"
	.string "I'm following it. Still no sign of {RIVAL}. I\n"
	.string "hope he's thinking.$"

TrailCall_Text_2:
	.string "{STR_VAR_2}: {PLAYER}! It's {STR_VAR_2}!\p"
	.string "You woke the SNORLAX? I just heard.\n"
	.string "The harbormaster in VERMILION finally\l"
	.string "talks to people now.\p"
	.string "He says a ship left in the middle of\n"
	.string "the night last week. No lights, no\l"
	.string "manifest. It was heading out to sea.\p"
	.string "I told GREEN. She said, and I quote,\n"
	.string "“That's him.” Be careful, okay?$"

TrailCall_Text_3:
	.string "GREEN: {PLAYER}, it's GREEN again.\p"
	.string "BLAINE told me some figures in black\n"
	.string "bought a tanker of fuel before the\l"
	.string "eruption. Nobody knew why. Now I\l"
	.string "think I do.\p"
	.string "They're gone from KANTO. Whoever\n"
	.string "gives their orders took everyone\l"
	.string "overseas, somewhere nobody is\l"
	.string "watching.\p"
	.string "Those AQUA and MAGMA scouts in the\n"
	.string "cities are chasing the same rumor.\l"
	.string "Funny, isn't it? Whatever happens,\l"
	.string "stay sharp.$"

@ ---- In-person Kanto trail scenes: the other hero at the fixed MAGNET TRAIN station (SAFFRON) and at VERMILION once the SNORLAX is gone ----
HeroCameo_UpdateMagnet::
	call HeroCameo_SetGfx
	goto_if_set FLAG_HERO_MAGNET_DONE, HeroCameo_HideMagnet
	goto_if_unset FLAG_RETURNED_MACHINE_PART, HeroCameo_HideMagnet
	clearflag FLAG_HIDE_HERO_MAGNET
	return

HeroCameo_HideMagnet::
	setflag FLAG_HIDE_HERO_MAGNET
	return

HeroCameo_EventScript_Magnet::
	lock
	faceplayer
	call HeroCameo_BufferName
	msgbox HeroCameo_Text_Magnet, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HERO_MAGNET_DONE
	setflag FLAG_HIDE_HERO_MAGNET
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HERO_MAGNET
	fadescreen FADE_FROM_BLACK
	release
	end

HeroCameo_Text_Magnet:
	.string "{STR_VAR_2}: {PLAYER}! The MAGNET TRAIN is\n"
	.string "running again. I was one of the first\l"
	.string "aboard, right after a kid who only\l"
	.string "wanted the driver's seat.\p"
	.string "GREEN told me about the crates in\n"
	.string "CELADON. I'm riding the line end to\l"
	.string "end, in case anyone left more behind.\p"
	.string "Thanks for fixing it. Seriously. See\n"
	.string "you on the tracks!$"

HeroCameo_UpdateSnorlax::
	call HeroCameo_SetGfx
	goto_if_set FLAG_TRAIL_CALL2, HeroCameo_HideSnorlaxHero
	goto_if_unset FLAG_HIDE_VERMILION_SNORLAX, HeroCameo_HideSnorlaxHero
	goto_if_unset FLAG_TRAIL_CALL1, HeroCameo_HideSnorlaxHero
	clearflag FLAG_HIDE_HERO_SNORLAX
	return

HeroCameo_HideSnorlaxHero::
	setflag FLAG_HIDE_HERO_SNORLAX
	return

HeroCameo_EventScript_Snorlax::
	lock
	faceplayer
	call HeroCameo_BufferName
	msgbox HeroCameo_Text_Snorlax, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_TRAIL_CALL2
	setflag FLAG_HIDE_HERO_SNORLAX
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HERO_SNORLAX
	fadescreen FADE_FROM_BLACK
	release
	end

HeroCameo_Text_Snorlax:
	.string "{STR_VAR_2}: {PLAYER}! You woke the SNORLAX?\n"
	.string "Nice. It's been snoring on that road\l"
	.string "for years.\p"
	.string "The harbormaster here finally talks\n"
	.string "to people now. He says a ship left in\l"
	.string "the middle of the night last week. No\l"
	.string "lights, no manifest, heading out to\l"
	.string "sea.\p"
	.string "I told GREEN. She said, and I quote,\n"
	.string "“That's them.” Be careful, okay?$"

@ ---- HOENN: after the Giovanni finale the other hero works with LANETTE at her lab (ROUTE 114), cataloguing starters for the Starter Zone ----
HeroCameo_UpdateLanette::
	call HeroCameo_SetGfx
	goto_if_unset FLAG_GIOVANNI_FINAL_DONE, HeroCameo_HideLanette
	clearflag FLAG_TEMP_2
	return

HeroCameo_HideLanette::
	setflag FLAG_TEMP_2
	return

HeroCameo_EventScript_Lanette::
	lock
	faceplayer
	call HeroCameo_BufferName
	call HeroCameo_IsEthan
	goto_if_set FLAG_HERO_LANETTE_GIFT, HeroCameo_LanetteAgain
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_LanetteEthan
	msgbox HeroCameo_Text_LanetteLyra, MSGBOX_DEFAULT
	goto HeroCameo_LanetteGift

HeroCameo_LanetteEthan::
	msgbox HeroCameo_Text_LanetteEthan, MSGBOX_DEFAULT
	goto HeroCameo_LanetteGift

HeroCameo_LanetteGift::
	checkitemspace ITEM_PP_MAX, 2
	goto_if_eq VAR_RESULT, FALSE, HeroCameo_LabNoRoom
	giveitem ITEM_PP_MAX, 2
	setflag FLAG_HERO_LANETTE_GIFT
	release
	end

HeroCameo_LanetteAgain::
	goto_if_eq VAR_RESULT, TRUE, HeroCameo_LanetteAgainEthan
	msgbox HeroCameo_Text_LanetteAgainLyra, MSGBOX_DEFAULT
	release
	end

HeroCameo_LanetteAgainEthan::
	msgbox HeroCameo_Text_LanetteAgainEthan, MSGBOX_DEFAULT
	release
	end

HeroCameo_Text_LanetteEthan:
	.string "ETHAN: {PLAYER}! You found my secret\n"
	.string "hideout. Okay, it's LANETTE's lab. I\l"
	.string "just hang around.\p"
	.string "She built the whole PC system, you\n"
	.string "know. Brilliant. Kind. And, uh, very\l"
	.string "good at explaining things slowly.\p"
	.string "I'm here for the research! Every\n"
	.string "starter at the STARTER ZONE gets a\l"
	.string "checkup here. Stubbornly. By me.\p"
	.string "Here, take these. LANETTE found them\n"
	.string "in the couch. Don't ask.$"

HeroCameo_Text_LanetteLyra:
	.string "LYRA: {PLAYER}! I'm cataloguing the\n"
	.string "STARTER ZONE with LANETTE. Every\l"
	.string "starter gets a BOX slot and a\l"
	.string "temperament note.\p"
	.string "She says I'm the only one brave\n"
	.string "enough to read her handwriting.\p"
	.string "I heard about SOOTOPOLIS, too. You\n"
	.string "stood up to GIOVANNI with legends at\l"
	.string "his side. I admire that. Truly.\p"
	.string "Take these. A good catcher rewards\n"
	.string "courage.$"

HeroCameo_Text_LanetteAgainEthan:
	.string "ETHAN: LANETTE says my notes are\n"
	.string "“enthusiastic”. I think that's a\l"
	.string "compliment. It's a compliment, right?$"

HeroCameo_Text_LanetteAgainLyra:
	.string "LYRA: LANETTE's boxes are nearly\n"
	.string "organized. Mine are organized by who\l"
	.string "I'd trust in a fight. Don't tell her.$"

@ Oak's lab, once the player is HOENN champion: the other hero looks after OAK's private reserve.
HeroCameo_LabKeeper::
	msgbox HeroCameo_Text_LabKeeper, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HeroCameo_LabKeeperNo
	msgbox HeroCameo_Text_LabKeeperGo, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	warp MAP_SAFARI_ZONE_CENTER, 26, 29
	waitstate
	release
	end

HeroCameo_LabKeeperNo::
	msgbox HeroCameo_Text_LabKeeperNo, MSGBOX_DEFAULT
	release
	end

HeroCameo_LabTrail::
	msgbox HeroCameo_Text_LabTrail, MSGBOX_DEFAULT
	release
	end

HeroCameo_Text_LabKeeper:
	.string "{STR_VAR_2}: {PLAYER}! PROF. OAK put me\n"
	.string "in charge of his private reserve.\p"
	.string "Starters from every region live there.\n"
	.string "I feed them, watch for strays and take\l"
	.string "notes. It is the best job I could ask\l"
	.string "for.\p"
	.string "Want me to take you in?$"

HeroCameo_Text_LabKeeperGo:
	.string "{STR_VAR_2}: Come on. Mind where you step.\n"
	.string "The little ones are shy.$"

HeroCameo_Text_LabKeeperNo:
	.string "{STR_VAR_2}: No problem. I'll be here,\n"
	.string "same as always.$"

HeroCameo_Text_LabTrail:
	.string "{STR_VAR_2}: GREEN and I pinned every clue\n"
	.string "on OAK's wall map. Every line leads\l"
	.string "off the edge, out to sea.\p"
	.string "OAK says whoever is out there must be\n"
	.string "planning something large.\p"
	.string "I'll keep working here. Call me if you\n"
	.string "need anything.$"

GreenCall_EventScript_H1::
	lockall
	goto_if_eq VAR_0x8004, 1, GreenCall_H1_Direct
	pokenavcall GreenCall_Text_H1
	waitmessage
	delay 30
	goto HeroCall_End

GreenCall_H1_Direct::
	msgbox GreenCall_Text_H1, MSGBOX_DEFAULT
	goto HeroCall_End

GreenCall_EventScript_H2::
	lockall
	goto_if_eq VAR_0x8004, 1, GreenCall_H2_Direct
	pokenavcall GreenCall_Text_H2
	waitmessage
	delay 30
	goto HeroCall_End

GreenCall_H2_Direct::
	msgbox GreenCall_Text_H2, MSGBOX_DEFAULT
	goto HeroCall_End

GreenCall_EventScript_Hoenn::
	lockall
	goto_if_eq VAR_0x8004, 1, GreenCall_Hoenn_Direct
	pokenavcall GreenCall_Text_Hoenn
	waitmessage
	delay 30
	goto HeroCall_End

GreenCall_Hoenn_Direct::
	msgbox GreenCall_Text_Hoenn, MSGBOX_DEFAULT
	goto HeroCall_End

GreenCall_Text_H1:
	.string "GREEN: {PLAYER}, it's GREEN. I'll keep\n"
	.string "this short.\p"
	.string "The people in black have turned up in\n"
	.string "HOENN. I'm not surprised.\p"
	.string "I can't say what I'm doing about it\n"
	.string "yet. But people of mine are watching,\l"
	.string "and I'd rather you stayed behind\l"
	.string "them.\p"
	.string "If you run into {RIVAL}, keep an eye on him.\n"
	.string "He doesn't know how to ask for help.\p"
	.string "And {PLAYER}? You look good on TV.\n"
	.string "Tell nobody I said that.$"

GreenCall_Text_H2:
	.string "GREEN: {PLAYER}. I heard about the\n"
	.string "truce. Smart. Two storms are easier\l"
	.string "to handle when they point the same\l"
	.string "way.\p"
	.string "My people are in position. I'll explain\n"
	.string "when I'm able to.\p"
	.string "Still no word from {RIVAL}. I keep telling\n"
	.string "myself that's a good sign.\p"
	.string "Take care of yourself. I mean it.$"

GreenCall_Text_Hoenn:
	.string "GREEN: {PLAYER}… I just heard.\p"
	.string "{RIVAL} left with GIOVANNI. His own father.\n"
	.string "After everything.\p"
	.string "I'm not angry. I'm scared for him. I\n"
	.string "know what it's like to want to run\l"
	.string "toward the one person who hurt you.\p"
	.string "I'm going to find him, {PLAYER}. My\n"
	.string "team is already moving, and I'm done\l"
	.string "waiting. Maybe I can't change his\l"
	.string "mind, but I can be there when he's\l"
	.string "ready.\p"
	.string "Thank you for being kind to him. It\n"
	.string "mattered more than you know.$"
