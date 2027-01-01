@ The player's partner is NORMAN's child, the "new kid in town" of the original HOENN story ({PARTNER}: MAY for a male
@ player, BRENDAN for a female player). They arrive by ferry in OLIVINE CITY, the only way into JOHTO until the
@ MAGNET TRAIN is repaired, and are met there after the lighthouse AMPHAROS is healed. Later one-time scenes follow
@ in Cianwood, Mahogany and Blackthorn. The partner never appears in KANTO: they stay in JOHTO for a journey of their own. The partner's sprite is VAR_OBJ_GFX_ID_C (the same one the
@ Littleroot home uses after the time skip).
@
@ Visibility (object flag = FLAG_HIDE_PARTNER_x): shown while the town's requirement is met and its scene is not done.
@ Every scene after OLIVINE also requires FLAG_PARTNER_MET.

PartnerJohto_SetGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, PartnerJohto_SetGfxMale
	setvar VAR_OBJ_GFX_ID_C, OBJ_EVENT_GFX_BRENDAN_NORMAL
	return

PartnerJohto_SetGfxMale::
	setvar VAR_OBJ_GFX_ID_C, OBJ_EVENT_GFX_MAY_NORMAL
	return

@ ---- Name-aware voice: MAY is neat and stylish (Ruby-like), BRENDAN is blunt and outdoorsy (Sapphire-like). The partner is MAY for a
@ male player, BRENDAN for a female player. VAR_0x8004 = which short aside (1 OLIVINE, 2 CIANWOOD, 3 MAHOGANY, 4 BLACKTHORN, 5 HOME, 6 MOVE-IN). ----
PartnerVoice_Aside::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, PartnerVoice_May
	goto_if_eq VAR_0x8004, 1, PartnerVoice_Brendan1
	goto_if_eq VAR_0x8004, 2, PartnerVoice_Brendan2
	goto_if_eq VAR_0x8004, 3, PartnerVoice_Brendan3
	goto_if_eq VAR_0x8004, 4, PartnerVoice_Brendan4
	goto_if_eq VAR_0x8004, 5, PartnerVoice_Brendan5
	goto_if_eq VAR_0x8004, 6, PartnerVoice_Brendan6
	return

PartnerVoice_May::
	goto_if_eq VAR_0x8004, 1, PartnerVoice_May1
	goto_if_eq VAR_0x8004, 2, PartnerVoice_May2
	goto_if_eq VAR_0x8004, 3, PartnerVoice_May3
	goto_if_eq VAR_0x8004, 4, PartnerVoice_May4
	goto_if_eq VAR_0x8004, 5, PartnerVoice_May5
	goto_if_eq VAR_0x8004, 6, PartnerVoice_May6
	return

PartnerVoice_May1::
	msgbox PartnerVoice_TextMay1, MSGBOX_DEFAULT
	return

PartnerVoice_Brendan1::
	msgbox PartnerVoice_TextBrendan1, MSGBOX_DEFAULT
	return

PartnerVoice_May2::
	msgbox PartnerVoice_TextMay2, MSGBOX_DEFAULT
	return

PartnerVoice_Brendan2::
	msgbox PartnerVoice_TextBrendan2, MSGBOX_DEFAULT
	return

PartnerVoice_May3::
	msgbox PartnerVoice_TextMay3, MSGBOX_DEFAULT
	return

PartnerVoice_Brendan3::
	msgbox PartnerVoice_TextBrendan3, MSGBOX_DEFAULT
	return

PartnerVoice_May4::
	msgbox PartnerVoice_TextMay4, MSGBOX_DEFAULT
	return

PartnerVoice_Brendan4::
	msgbox PartnerVoice_TextBrendan4, MSGBOX_DEFAULT
	return

PartnerVoice_May5::
	msgbox PartnerVoice_TextMay5, MSGBOX_DEFAULT
	return

PartnerVoice_Brendan5::
	msgbox PartnerVoice_TextBrendan5, MSGBOX_DEFAULT
	return

PartnerVoice_May6::
	msgbox PartnerVoice_TextMay6, MSGBOX_DEFAULT
	return

PartnerVoice_Brendan6::
	msgbox PartnerVoice_TextBrendan6, MSGBOX_DEFAULT
	return

PartnerVoice_TextMay1:
	.string "{PARTNER}: Sorry about my hair. Ferry\n"
	.string "wind. I packed a comb and a spare\l"
	.string "ribbon and neither survived.$"

PartnerVoice_TextBrendan1:
	.string "{PARTNER}: I slept on the ferry deck.\n"
	.string "Best night since HOENN. The crew was\l"
	.string "less thrilled.$"

PartnerVoice_TextMay2:
	.string "{PARTNER}: Lovely sea air. Shame about\n"
	.string "the salt on my outfit. I packed three\l"
	.string "spares. Don't laugh.$"

PartnerVoice_TextBrendan2:
	.string "{PARTNER}: Salt air, open water, maybe\n"
	.string "a swim later. This is my kind of town.$"

PartnerVoice_TextMay3:
	.string "{PARTNER}: Rough place. I refuse to\n"
	.string "walk through that mud in these shoes.\l"
	.string "…I'll hold my own, but I'm not happy\n"
	.string "about the mud.$"

PartnerVoice_TextBrendan3:
	.string "{PARTNER}: I would have marched right\n"
	.string "in. Tell me next time. I hate sitting\l"
	.string "things out.$"

PartnerVoice_TextMay4:
	.string "{PARTNER}: I wrapped it myself.\n"
	.string "Ribbon, tissue paper, the works.\l"
	.string "Beautiful, right?$"

PartnerVoice_TextBrendan4:
	.string "{PARTNER}: I wrapped it in oilcloth\n"
	.string "from my pack. Don't look at me like\l"
	.string "that. It's waterproof.$"

PartnerVoice_TextMay5:
	.string "{PARTNER}: Your room is coming\n"
	.string "together. I may have moved a few\l"
	.string "things. The lamp needed to face the\n"
	.string "window. Obviously.$"

PartnerVoice_TextBrendan5:
	.string "{PARTNER}: Your room is great. I may\n"
	.string "have hung a hammock in the corner.\l"
	.string "Just in case.$"

PartnerVoice_TextMay6:
	.string "{PARTNER}: I've already planned the\n"
	.string "curtains. Don't panic. They're\l"
	.string "beautiful.$"

PartnerVoice_TextBrendan6:
	.string "{PARTNER}: I've already picked the\n"
	.string "best spot in the yard for a fire pit.\l"
	.string "For emergencies.$"

PartnerJohto_UpdateOlivine::
	call PartnerJohto_SetGfx
	setflag FLAG_HIDE_PARTNER_OLIVINE_GATE
	goto_if_set FLAG_PARTNER_SCENE_OLIVINE_DONE, PartnerJohto_HideOlivine
	goto_if_unset FLAG_AMPHAROS_HEALED, PartnerJohto_HideOlivine
	clearflag FLAG_HIDE_PARTNER_OLIVINE
	return

PartnerJohto_HideOlivine::
	setflag FLAG_HIDE_PARTNER_OLIVINE
	return

PartnerJohto_UpdateCianwood::
	call PartnerJohto_SetGfx
	goto_if_set FLAG_PARTNER_SCENE_CIANWOOD_DONE, PartnerJohto_HideCianwood
	goto_if_unset FLAG_PARTNER_MET, PartnerJohto_HideCianwood
	goto_if_unset FLAG_DEFEATED_CIANWOOD_GYM, PartnerJohto_HideCianwood
	clearflag FLAG_HIDE_PARTNER_CIANWOOD
	return

PartnerJohto_HideCianwood::
	setflag FLAG_HIDE_PARTNER_CIANWOOD
	return

PartnerJohto_UpdateMahogany::
	call PartnerJohto_SetGfx
	goto_if_set FLAG_PARTNER_SCENE_MAHOGANY_DONE, PartnerJohto_HideMahogany
	goto_if_unset FLAG_PARTNER_MET, PartnerJohto_HideMahogany
	goto_if_unset FLAG_DEFEATED_MAHOGANY_TOWN_GYM, PartnerJohto_HideMahogany
	clearflag FLAG_HIDE_PARTNER_MAHOGANY
	return

PartnerJohto_HideMahogany::
	setflag FLAG_HIDE_PARTNER_MAHOGANY
	return

PartnerJohto_UpdateBlackthorn::
	call PartnerJohto_SetGfx
	goto_if_set FLAG_PARTNER_SCENE_BLACKTHORN_DONE, PartnerJohto_HideBlackthorn
	goto_if_unset FLAG_PARTNER_MET, PartnerJohto_HideBlackthorn
	goto_if_unset FLAG_DEFEATED_BLACKTHORN_GYM, PartnerJohto_HideBlackthorn
	clearflag FLAG_HIDE_PARTNER_BLACKTHORN
	return

PartnerJohto_HideBlackthorn::
	setflag FLAG_HIDE_PARTNER_BLACKTHORN
	return

@ The partner's starter matches the type of the player's JOHTO starter: Cyndaquil -> Torchic, Totodile -> Mudkip,
@ Chikorita -> Treecko. STR_VAR_1 gets that starter's final evolution (the partner's long-time partner POKeMON).
PartnerJohto_BufferStarter::
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, PartnerJohto_BufferStarterFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, PartnerJohto_BufferStarterWater
	bufferspeciesname STR_VAR_1, SPECIES_SCEPTILE
	return

PartnerJohto_BufferStarterFire::
	bufferspeciesname STR_VAR_1, SPECIES_BLAZIKEN
	return

PartnerJohto_BufferStarterWater::
	bufferspeciesname STR_VAR_1, SPECIES_SWAMPERT
	return

@ ---- OLIVINE CITY: the first meeting. Registers the POKeGEAR contact. ----
PartnerJohto_EventScript_Olivine::
	lock
	faceplayer
	goto_if_set FLAG_PARTNER_MET, PartnerJohto_Olivine_AlreadyMet
	@ Fallback (saves that already passed the GYM-door meeting): the original full first meeting.
	msgbox PartnerJohto_Text_FirstMeet, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox PartnerJohto_Text_Registered, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	setflag FLAG_PARTNER_MET
	setflag FLAG_ENABLE_MOM_MATCH_CALL
	goto PartnerJohto_Olivine_Sea

PartnerJohto_Olivine_AlreadyMet::
	msgbox PartnerJohto_Text_OlivineThanks, MSGBOX_DEFAULT
PartnerJohto_Olivine_Sea::
	msgbox PartnerJohto_Text_Olivine, MSGBOX_DEFAULT
	setvar VAR_0x8004, 1
	call PartnerVoice_Aside
	closemessage
	setflag FLAG_PARTNER_SCENE_OLIVINE_DONE
	setflag FLAG_HIDE_PARTNER_OLIVINE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_OLIVINE
	fadescreen FADE_FROM_BLACK
	release
	end

@ ---- CIANWOOD CITY (after the Cianwood GYM): a rest by the sea heals the party ----
PartnerJohto_EventScript_Cianwood::
	lock
	faceplayer
	call PartnerJohto_BufferStarter
	msgbox PartnerJohto_Text_Cianwood, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PartnerJohto_CianwoodDecline
	msgbox PartnerJohto_Text_CianwoodYes, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox PartnerJohto_Text_CianwoodAfter, MSGBOX_DEFAULT
	setvar VAR_0x8004, 2
	call PartnerVoice_Aside
	closemessage
	setflag FLAG_PARTNER_SCENE_CIANWOOD_DONE
	setflag FLAG_HIDE_PARTNER_CIANWOOD
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_CIANWOOD
	fadescreen FADE_FROM_BLACK
	release
	end

PartnerJohto_CianwoodDecline::
	msgbox PartnerJohto_Text_CianwoodNo, MSGBOX_DEFAULT
	release
	end

@ ---- MAHOGANY TOWN (after the Mahogany GYM): TEAM ROCKET and SILVER ----
PartnerJohto_EventScript_Mahogany::
	lock
	faceplayer
	msgbox PartnerJohto_Text_Mahogany, MSGBOX_DEFAULT
	setvar VAR_0x8004, 3
	call PartnerVoice_Aside
	closemessage
	setflag FLAG_PARTNER_SCENE_MAHOGANY_DONE
	setflag FLAG_HIDE_PARTNER_MAHOGANY
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_MAHOGANY
	fadescreen FADE_FROM_BLACK
	release
	end

@ ---- BLACKTHORN CITY (after the Blackthorn GYM): a small present ----
PartnerJohto_EventScript_Blackthorn::
	lock
	faceplayer
	msgbox PartnerJohto_Text_Blackthorn, MSGBOX_DEFAULT
	setvar VAR_0x8004, 4
	call PartnerVoice_Aside
	giveitem ITEM_SWEET_HEART
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox PartnerJohto_Text_BlackthornAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_PARTNER_SCENE_BLACKTHORN_DONE
	@ The stay-with-Mom call follows once the player leaves (see PartnerJohto_EventScript_StayCall).
	setflag FLAG_HIDE_PARTNER_BLACKTHORN
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_BLACKTHORN
	fadescreen FADE_FROM_BLACK
	release
	end

PartnerJohto_Text_FirstMeet:
	.string "{PARTNER}: Excuse me! Were you the one\n"
	.string "who helped that AMPHAROS in the\l"
	.string "lighthouse?\p"
	.string "I watched from the street. You\n"
	.string "went up there without a second\l"
	.string "thought.\p"
	.string "Sorry, I should introduce myself.\n"
	.string "I'm {PARTNER}, from PETALBURG CITY\l"
	.string "in HOENN.\p"
	.string "My dad is NORMAN, the GYM LEADER\n"
	.string "there. We came to visit old friends.\l"
	.string "OLIVINE's port is the only way in\l"
	.string "until the MAGNET TRAIN is repaired.\p"
	.string "I'll be around JOHTO for a while.\n"
	.string "Let's swap POKéGEAR numbers.$"

PartnerJohto_Text_GateMeet:
	.string "{PARTNER}: Oh! Are you here for the\n"
	.string "GYM? Sorry, you'd be waiting a long\l"
	.string "time. JASMINE isn't here.\p"
	.string "Her AMPHAROS, the one that lights\n"
	.string "the LIGHTHOUSE, is very sick. She's\l"
	.string "been up there with it day and night.\p"
	.string "I'm covering the GYM for her. We've\n"
	.string "been friends online for years, and\l"
	.string "this trip is the first time we've\l"
	.string "met in person. Don't tell her I\l"
	.string "lost to her at least twice.\p"
	.string "I'm {PARTNER}, from PETALBURG CITY\n"
	.string "in HOENN. My dad is NORMAN, the GYM\l"
	.string "LEADER there.\p"
	.string "I'm taking a break from my KANTO\n"
	.string "LEAGUE run, so we came to visit old\l"
	.string "friends. OLIVINE's port is the only\l"
	.string "way in until the MAGNET TRAIN is\l"
	.string "repaired, so we came by ferry.\p"
	.string "Listen, the only medicine that will\n"
	.string "help is made in CIANWOOD CITY,\l"
	.string "across the sea. Could you go there?\p"
	.string "Let's swap POKéGEAR numbers so I\n"
	.string "can reach you.$"

PartnerJohto_Text_GateMeetAfter:
	.string "{PARTNER}: Thank you, {PLAYER}. Truly.\p"
	.string "I'll keep the GYM door warm. Good\n"
	.string "luck out there!$"

PartnerJohto_Text_LighthouseCall:
	.string "{PLAYER}? It's {PARTNER}.\p"
	.string "JASMINE just called me. She could\n"
	.string "barely get the words out.\p"
	.string "I'm right outside the LIGHTHOUSE.\n"
	.string "Don't go anywhere!$"

PartnerJohto_Text_OlivineThanks:
	.string "{PARTNER}: {PLAYER}! You went all the way\n"
	.string "to CIANWOOD for the medicine, just\l"
	.string "because I asked.\p"
	.string "JASMINE called me. The AMPHAROS is\n"
	.string "back on its feet.$"

PartnerJohto_Text_Registered:
	.string "Registered {PARTNER} in the\n"
	.string "POKéGEAR.$"

PartnerJohto_Text_Olivine:
	.string "{PARTNER}: The AMPHAROS is shining\n"
	.string "again. JASMINE was so happy she\l"
	.string "nearly cried.\p"
	.string "So was I, a little.\p"
	.string "Come on. Look at the sea with me\n"
	.string "for a minute.\p"
	.string "…Okay, that's enough of that.\n"
	.string "I need to look less pleased. See you!$"

PartnerJohto_Text_Cianwood:
	.string "{PARTNER}: CIANWOOD smells like salt\n"
	.string "and medicine. I love it here.\p"
	.string "My {STR_VAR_1} has been with me since\n"
	.string "my very first POKéMON. Today we\l"
	.string "tried to surf the shallows and got\l"
	.string "knocked flat by a wave. We're both\l"
	.string "a little soggy.\p"
	.string "You look tired, though. Want to sit\n"
	.string "by the water with me for a bit?$"

PartnerJohto_Text_CianwoodYes:
	.string "{PARTNER}: Come on, there's a quiet\n"
	.string "spot by the rocks.$"

PartnerJohto_Text_CianwoodAfter:
	.string "{PARTNER}: Better? Good.\p"
	.string "Don't push yourself too hard out\n"
	.string "there. I'd worry.\p"
	.string "See you soon, {PLAYER}!$"

PartnerJohto_Text_CianwoodNo:
	.string "{PARTNER}: Okay. Maybe next time.\p"
	.string "Be careful out there, {PLAYER}.$"

PartnerJohto_Text_Mahogany:
	.string "{PARTNER}: {PLAYER}! The PELIPPER dropped\n"
	.string "the morning paper. The RADIO TOWER,\l"
	.string "TEAM ROCKET back… and you.\p"
	.string "LANCE called me, too. We know each\n"
	.string "other from LEAGUE business. He met a\l"
	.string "young trainer at the LAKE OF RAGE,\l"
	.string "and they went down into a ROCKET\l"
	.string "hideout together. I knew exactly who\l"
	.string "he meant.\p"
	.string "And the radio staff can't stop\n"
	.string "talking about who saved the\l"
	.string "broadcast. Everyone says your name.\p"
	.string "I was scared for you. And a little\n"
	.string "in awe.\p"
	.string "I ran into that red-haired boy on\n"
	.string "the road. {RIVAL}. He said he's the\l"
	.string "strongest, then walked off\l"
	.string "muttering your name.\p"
	.string "I told him to say it to your face.\n"
	.string "…Was that okay?\p"
	.string "Be careful, {PLAYER}. I mean it.$"

PartnerJohto_Text_Blackthorn:
	.string "{PARTNER}: Dragons! Dad would love\n"
	.string "it up here. He'd pretend he wasn't\l"
	.string "excited.\p"
	.string "I found something for you in a\n"
	.string "shop. It isn't much, but it made\l"
	.string "me think of you.$"

PartnerJohto_Text_BlackthornAfter:
	.string "{PARTNER}: It's a little embarrassing\n"
	.string "to hand over, so just take it, okay?\p"
	.string "Watching you do this made me want a\n"
	.string "JOHTO journey of my own. I'm going to\l"
	.string "take on the GYMs here while you're at\l"
	.string "the LEAGUE and in KANTO.\p"
	.string "I'll call you about it. Good luck at\n"
	.string "the LEAGUE, {PLAYER}!$"

@ ---- INDIGO PLATEAU (before the first JOHTO LEAGUE run): a supportive POKeGEAR call ----
PartnerJohto_EventScript_PlateauCall::
	lock
	call PartnerJohto_SetGfx
	setspeaker PartnerJohto_Text_PlateauName
	pokenavcall PartnerJohto_Text_PlateauCall
	waitmessage
	delay 30
	setvar VAR_TEMP_1, 2
	setflag FLAG_PARTNER_PLATEAU_CALL_DONE
	release
	end

@ After the DRAGON'S DEN: the partner calls to ask for a place to stay while they run the JOHTO GYMs, and the player
@ patches MOM into the call. Mom agrees, and by the time the player is back in NEW BARK the partner has moved in
@ (FLAG_PARTNER_SCENE_VERMILION_DONE = "has moved into the New Bark spare room").
PartnerJohto_EventScript_StayCall::
	lockall
	call PartnerJohto_SetGfx
	setspeaker PartnerJohto_Text_PlateauName
	goto_if_eq VAR_0x8004, 1, PartnerJohto_StayCall_Direct
	pokenavcall PartnerJohto_Text_StayCallA
	waitmessage
	delay 20
	msgbox PartnerJohto_Text_StayPatch, MSGBOX_DEFAULT
	pokenavcall PartnerJohto_Text_StayCallB
	waitmessage
	delay 30
	goto PartnerJohto_StayCall_End

PartnerJohto_StayCall_Direct::
	msgbox PartnerJohto_Text_StayCallA, MSGBOX_DEFAULT
	msgbox PartnerJohto_Text_StayPatch, MSGBOX_DEFAULT
	msgbox PartnerJohto_Text_StayCallB, MSGBOX_DEFAULT
PartnerJohto_StayCall_End::
	setflag FLAG_PARTNER_SCENE_VERMILION_DONE
	releaseall
	end

PartnerJohto_Text_StayCallA:
	.string "{PARTNER}: {PLAYER}? It's {PARTNER}.\n"
	.string "I heard about the DRAGON'S DEN.\l"
	.string "CLAIR's face must have been a sight.\p"
	.string "Listen, I've been thinking. Watching\n"
	.string "you do all this made me want a JOHTO\l"
	.string "journey of my own. I'd like to take\l"
	.string "on the GYMs here while you're at the\l"
	.string "LEAGUE and in KANTO.\p"
	.string "The trouble is, I need somewhere to\n"
	.string "stay while I do it, and you're the\l"
	.string "only people I know out here.\p"
	.string "…Would it be too much to ask your\n"
	.string "mom? Could you call her?$"

PartnerJohto_Text_StayPatch:
	.string "You patched MOM into the call.$"

PartnerJohto_Text_StayCallB:
	.string "MOM: Hello? Sweetie, is that you? And\n"
	.string "{PARTNER} too! What a lovely surprise.\p"
	.string "{PARTNER}: Hi, ma'am! I'm so sorry to\n"
	.string "bother you. I need a place to stay in\l"
	.string "JOHTO while I run the GYMs, and I\l"
	.string "wondered if…\p"
	.string "MOM: Say no more! The spare room in\n"
	.string "NEW BARK is yours. I'll air it out\l"
	.string "this afternoon.\p"
	.string "{PARTNER}: Really? Thank you! I'll\n"
	.string "pay my share, I promise.\p"
	.string "MOM: You'll pay in meals eaten. Three\n"
	.string "a day, and I won't hear otherwise.\p"
	.string "{PARTNER}: …Yes, ma'am. I'll be there\n"
	.string "before {PLAYER} is back.$"

PartnerJohto_Text_PlateauName:
	.string "{PARTNER}$"

PartnerJohto_Text_PlateauCall:
	.string "{PLAYER}! It's {PARTNER}.\p"
	.string "I saw on the news that you made it to\n"
	.string "the INDIGO PLATEAU. Of course you did.\p"
	.string "I'm back in NEW BARK, training for my\n"
	.string "own JOHTO GYM run. Your mom's cooking\l"
	.string "is dangerous. I've had thirds.\p"
	.string "Don't let the ELITE FOUR rattle you.\n"
	.string "And don't hold anything back for my\l"
	.string "sake. I'd never forgive you.\p"
	.string "Whatever happens in there, call me\n"
	.string "after. Win or lose, I want to hear\l"
	.string "every bit of it.\p"
	.string "Go get them, {PLAYER}!$"


@ Called from the New Bark home's OnTransition: the partner sits at the table with Mom until the scene is done.
PartnerJohto_UpdateHome::
	call PartnerJohto_SetGfx
	setflag FLAG_HIDE_PARTNER_HOME
	goto_if_set FLAG_PARTNER_HOME_SCENE_DONE, PartnerJohto_UpdateHome_End
	goto_if_unset FLAG_PARTNER_SCENE_VERMILION_DONE, PartnerJohto_UpdateHome_End
	goto_if_unset FLAG_IS_CHAMPION, PartnerJohto_UpdateHome_End
	goto_if_set FLAG_IS_KANTO_CHAMPION, PartnerJohto_UpdateHome_End
	clearflag FLAG_HIDE_PARTNER_HOME
	setobjectxyperm LOCALID_MOM, 8, 4
	setobjectmovementtype LOCALID_MOM, MOVEMENT_TYPE_FACE_LEFT
PartnerJohto_UpdateHome_End::
	return

PartnerJohto_EventScript_HomeScene::
	lock
	faceplayer
	goto_if_set FLAG_BADGE14_GET, PartnerJohto_HomeChat3
	goto_if_set FLAG_BADGE12_GET, PartnerJohto_HomeChat2
	call PartnerJohto_BufferStarter
	msgbox PartnerJohto_Text_HomeChat1, MSGBOX_DEFAULT
	setvar VAR_0x8004, 5
	call PartnerVoice_Aside
	release
	end

PartnerJohto_HomeChat2::
	msgbox PartnerJohto_Text_HomeChat2, MSGBOX_DEFAULT
	release
	end

PartnerJohto_HomeChat3::
	msgbox PartnerJohto_Text_HomeChat3, MSGBOX_DEFAULT
	release
	end

PartnerJohto_Text_HomeChat1:
	.string "{PARTNER}: Oh, hi, {PLAYER}! I'm using your\n"
	.string "mom's spare room as a base while I\l"
	.string "take on the JOHTO GYMs myself.\p"
	.string "FALKNER went down this morning. My\n"
	.string "{STR_VAR_1} won't let me forget it.\p"
	.string "Something huge and fast crossed the\n"
	.string "road yesterday. A rumble, a flash of\l"
	.string "gold, and it was gone. The locals\l"
	.string "say it's one of the legendary beasts.\p"
	.string "Dad told me something before I left\n"
	.string "PETALBURG. A trainer is only as strong\l"
	.string "as the people who'll tell them the\l"
	.string "truth. You do that for me.\p"
	.string "Now tell me about KANTO. Don't skip\n"
	.string "the funny parts.$"

PartnerJohto_Text_HomeChat2:
	.string "{PARTNER}: Your mom keeps two tallies\n"
	.string "on the fridge now, yours and mine.\l"
	.string "Hers for you is longer. Don't tell\l"
	.string "her I noticed.\p"
	.string "It's so peaceful here now. Since you\n"
	.string "cleared out ROCKET, I haven't seen a\l"
	.string "single grunt on the road. It's just\l"
	.string "gyms and good food.\p"
	.string "WHITNEY's MILTANK flattened me. Three\n"
	.string "times. I almost packed my bags.\p"
	.string "Then I remembered what you told me:\n"
	.string "everybody loses to that MILTANK, and\l"
	.string "you lost to it twice yourself.\p"
	.string "I won on the fourth try. So thank you\n"
	.string "for being honest about it.$"

PartnerJohto_Text_HomeChat3:
	.string "{PARTNER}: Mom wrote. She says the\n"
	.string "house in LITTLEROOT is far too big\l"
	.string "for one person, and she's thinking\l"
	.string "of moving back in with Dad in\l"
	.string "PETALBURG.\p"
	.string "Once somebody has a place of their\n"
	.string "own, she says. I wonder who she\l"
	.string "means.\p"
	.string "You know, I came to you for help the\n"
	.string "day I left home, and you never once\l"
	.string "made me feel small for asking.\p"
	.string "I keep thinking about that. And about\n"
	.string "what comes after the LEAGUE.\p"
	.string "Almost there, {PLAYER}. One GYM left,\n"
	.string "and then the LEAGUE.\p"
	.string "Oh, and about the ROCKET hideout. You\n"
	.string "told me not to follow you. I was so\l"
	.string "angry I didn't call for two days.\p"
	.string "You were right, I'd have been in the\n"
	.string "way. You were also wrong. Next time,\l"
	.string "I get a say. Deal?$"

@ Solo path (FLAG_PARTNER_DECLINED): with no partner at the Littleroot house, the presents that used to come from them
@ are sent by the player's own Mom. She calls, and a flying POKéMON delivers the package wherever the player is.
@ Partner_TryTriggerSoloGiftCall (mom_savings.c) picks the script, only when the bag has room for the whole set.
PartnerSolo_EventScript_GiftStones1::
	lockall
	pokenavcall PartnerSolo_Text_CallStones1
	waitmessage
	delay 30
	setflag FLAG_PARTNER_GIFT_STONES_1
	playmoncry SPECIES_SWELLOW, CRY_MODE_NORMAL
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_FIRE_STONE
	mom_deliver_more ITEM_WATER_STONE
	mom_deliver_more ITEM_THUNDER_STONE
	mom_deliver_more ITEM_LEAF_STONE
	mom_deliver_more ITEM_MOON_STONE
	releaseall
	end

PartnerSolo_EventScript_GiftStones2::
	lockall
	pokenavcall PartnerSolo_Text_CallStones2
	waitmessage
	delay 30
	setflag FLAG_PARTNER_GIFT_STONES_2
	playmoncry SPECIES_PELIPPER, CRY_MODE_NORMAL
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_SUN_STONE
	mom_deliver_more ITEM_SHINY_STONE
	mom_deliver_more ITEM_DUSK_STONE
	mom_deliver_more ITEM_DAWN_STONE
	mom_deliver_more ITEM_ICE_STONE
	releaseall
	end

PartnerSolo_EventScript_GiftCandy::
	lockall
	pokenavcall PartnerSolo_Text_CallCandy
	waitmessage
	delay 30
	setflag FLAG_PARTNER_GIFT_CANDY
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_RARE_CANDY, 5
	mom_deliver_more ITEM_PP_MAX, 3
	releaseall
	end

PartnerSolo_EventScript_GiftCapsule::
	lockall
	pokenavcall PartnerSolo_Text_CallCapsule
	waitmessage
	delay 30
	setflag FLAG_PARTNER_GIFT_CAPSULE
	playmoncry SPECIES_SKARMORY, CRY_MODE_NORMAL
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_ABILITY_CAPSULE
	mom_deliver_more ITEM_GOLD_BOTTLE_CAP
	releaseall
	end

PartnerSolo_Text_CallStones1:
	.string "MOM: Hi, sweetie!\p"
	.string "I keep hearing wonderful things about\n"
	.string "you in HOENN.\p"
	.string "I put together a little package of\n"
	.string "stones for your POKéMON.\p"
	.string "A flying POKéMON is bringing it to\n"
	.string "you right now. Take care!$"

PartnerSolo_Text_CallStones2:
	.string "MOM: Hi, sweetie!\p"
	.string "You're doing so well! I packed some\n"
	.string "more rare stones for you.\p"
	.string "Look up, it should be there any\n"
	.string "moment. Take care!$"

PartnerSolo_Text_CallCandy:
	.string "MOM: Hi, sweetie!\p"
	.string "Six BADGES in HOENN! I'm so proud.\p"
	.string "I sent something to help your\n"
	.string "POKéMON grow strong.\p"
	.string "It's on its way. Don't push yourself\n"
	.string "too hard, okay?$"

PartnerSolo_Text_CallCapsule:
	.string "MOM: Hi, sweetie!\p"
	.string "All eight BADGES in HOENN… I knew you\n"
	.string "could do it!\p"
	.string "I saved the best present for this\n"
	.string "day. It's on its way to you.\p"
	.string "Come home and see me soon, okay?$"





@ Grudges while the player has turned the partner down (FLAG_PARTNER_DECLINED) and the story has not reached the
@ finale (FLAG_GIOVANNI_FINAL_DONE). Each person says their piece once, then returns to the scene that called.
@ The partner stays a friend and ally; it is the people around them who are cold, and they thaw at the finale.
PartnerGrudge_Norman::
	goto_if_unset FLAG_PARTNER_DECLINED, PartnerGrudge_Return
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, PartnerGrudge_NormanThaw
	goto_if_set FLAG_GRUDGE_NORMAN_SAID, PartnerGrudge_Return
	setflag FLAG_GRUDGE_NORMAN_SAID
	msgbox PartnerGrudge_Text_Norman, MSGBOX_DEFAULT
	return

PartnerGrudge_WallyMauville::
	goto_if_unset FLAG_PARTNER_DECLINED, PartnerGrudge_Return
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, PartnerGrudge_Return
	goto_if_set FLAG_GRUDGE_WALLY_MAUVILLE_SAID, PartnerGrudge_Return
	setflag FLAG_GRUDGE_WALLY_MAUVILLE_SAID
	msgbox PartnerGrudge_Text_WallyMauville, MSGBOX_DEFAULT
	return

PartnerGrudge_WallyVictoryRoad::
	goto_if_unset FLAG_PARTNER_DECLINED, PartnerGrudge_Return
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, PartnerGrudge_Return
	goto_if_set FLAG_GRUDGE_WALLY_VICTORY_ROAD_SAID, PartnerGrudge_Return
	setflag FLAG_GRUDGE_WALLY_VICTORY_ROAD_SAID
	msgbox PartnerGrudge_Text_WallyVictoryRoad, MSGBOX_DEFAULT
	return

PartnerGrudge_NormanThaw::
	goto_if_set FLAG_GRUDGE_NORMAN_THAWED, PartnerGrudge_Return
	setflag FLAG_GRUDGE_NORMAN_THAWED
	msgbox PartnerGrudge_Text_NormanThaw, MSGBOX_DEFAULT
	return

PartnerGrudge_Return::
	return

PartnerGrudge_Text_NormanThaw:
	.string "NORMAN: {PLAYER}.\p"
	.string "I owe you an apology. I was cold to\n"
	.string "you, and my kid told me off for it.\p"
	.string "Whatever happened between you two,\n"
	.string "you stood up when HOENN needed you.\p"
	.string "You're always welcome in PETALBURG.$"

PartnerGrudge_Text_Norman:
	.string "NORMAN: Hm. {PLAYER}.\p"
	.string "My kid told me what happened between\n"
	.string "the two of you.\p"
	.string "I won't let it cloud my judgment as a\n"
	.string "GYM LEADER. A battle is a battle.\p"
	.string "But as a father, I'm not smiling.\n"
	.string "Let's get on with it.$"

PartnerGrudge_Text_WallyMauville:
	.string "WALLY: {PLAYER}…\p"
	.string "I heard about you and {PARTNER}.\p"
	.string "I'm sure you had your reasons. But I\n"
	.string "don't know how to talk to you right\l"
	.string "now.\p"
	.string "…A battle is still a battle, though.$"

PartnerGrudge_Text_WallyVictoryRoad:
	.string "WALLY: {PLAYER}. I've been thinking\n"
	.string "about you and {PARTNER}.\p"
	.string "I still don't understand it. But I'm\n"
	.string "not going to let that get in the way\l"
	.string "of this battle.$"

@ ---- First KANTO Hall of Fame: the move-in conversation (black screen, before the credits) ----
@ Mom, the partner and the player talk about HOENN. YES: the partner moves in. A first NO gets an "are you sure?",
@ a confirmed NO sets FLAG_PARTNER_DECLINED (the partner helps as a friend). Then FLAG_HOENN_MOVE_PENDING makes
@ CONTINUE start in the moving truck (GameClear in src/post_battle_event_funcs.c, scene in InsideOfTruck).
PartnerJohto_EventScript_MoveInScene::
	call PartnerJohto_SetGfx
	fadescreen FADE_TO_BLACK
	delay 30
	msgbox PartnerJohto_Text_MoveIn1, MSGBOX_DEFAULT
PartnerJohto_MoveIn_Ask::
	msgbox PartnerJohto_Text_MoveInAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PartnerJohto_MoveIn_No
	msgbox PartnerJohto_Text_MoveInYes, MSGBOX_DEFAULT
	setvar VAR_0x8004, 6
	call PartnerVoice_Aside
	goto PartnerJohto_MoveIn_Done

PartnerJohto_MoveIn_No::
	msgbox PartnerJohto_Text_MoveInNoFirst, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PartnerJohto_MoveIn_Again
	msgbox PartnerJohto_Text_MoveInNoFinal, MSGBOX_DEFAULT
	setflag FLAG_PARTNER_DECLINED
	goto PartnerJohto_MoveIn_Done

PartnerJohto_MoveIn_Again::
	msgbox PartnerJohto_Text_MoveInAgain, MSGBOX_DEFAULT
	goto PartnerJohto_MoveIn_Ask

PartnerJohto_MoveIn_Done::
	closemessage
	setflag FLAG_HOENN_MOVE_PENDING
	return

PartnerJohto_Text_MoveIn1:
	.string "MOM: So you're going to CONTINUE your\n"
	.string "adventure in HOENN, {PLAYER}?\p"
	.string "{PARTNER}: I'm from there! We have our\n"
	.string "own POKéMON LEAGUE.\p"
	.string "We have POKéMON CONTESTS too. I'm\n"
	.string "actually planning on going back to\l"
	.string "compete in them.\p"
	.string "MOM: That's wonderful. Where will you\n"
	.string "be staying?\p"
	.string "{PARTNER}: Well, my mom and I used to\n"
	.string "live in LITTLEROOT TOWN. But my dad\l"
	.string "is the PETALBURG GYM LEADER, and\l"
	.string "they've been planning to get a place\l"
	.string "there.\p"
	.string "Even with FLY, commuting is a pain.\p"
	.string "MOM: Sounds like an opportunity for\n"
	.string "someone to get their own place…$"

PartnerJohto_Text_MoveInAsk:
	.string "{PARTNER}: …\p"
	.string "{PARTNER}: Hey… do you, um…\n"
	.string "want to live together?$"

PartnerJohto_Text_MoveInYes:
	.string "{PARTNER}: …Really? Okay. Good.\p"
	.string "I was afraid you'd say you needed to\n"
	.string "think about it.\p"
	.string "MOM: I heard that! Congratulations,\n"
	.string "you two!\p"
	.string "Don't worry about me. I'll be right\n"
	.string "here, and I expect calls.\p"
	.string "{PARTNER}: I'll drive. I already know\n"
	.string "the way home.$"

PartnerJohto_Text_MoveInNoFirst:
	.string "{PARTNER}: Oh. …Okay.\p"
	.string "Are you sure? It's fine to need time.\n"
	.string "I'd rather you tell me straight than\l"
	.string "say yes to be kind.$"

PartnerJohto_Text_MoveInAgain:
	.string "{PARTNER}: That's all right. Take a\n"
	.string "breath. I'll ask again.$"

PartnerJohto_Text_MoveInNoFinal:
	.string "{PARTNER}: …Okay. Thank you for telling\n"
	.string "me straight. That's who you are.\p"
	.string "It stings a little. I won't pretend\n"
	.string "it doesn't. But I'd rather have you\l"
	.string "as a friend than lose you over this.\p"
	.string "MOM: Oh, dear… Come here. Some things\n"
	.string "take as long as they take. Whatever\l"
	.string "you decide, I'm proud of you.\p"
	.string "{PARTNER}: I'm still going home to\n"
	.string "HOENN, and you'll need a hand moving.\p"
	.string "Friends help friends move. I'll\n"
	.string "drive the truck.$"
