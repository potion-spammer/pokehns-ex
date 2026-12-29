@ The player's partner is NORMAN's child, the "new kid in town" of the original HOENN story ({PARTNER}: MAY for a male
@ player, BRENDAN for a female player). They arrive by ferry in OLIVINE CITY, the only way into JOHTO until the
@ MAGNET TRAIN is repaired, and are met there after the lighthouse AMPHAROS is healed. Later one-time scenes follow
@ in Cianwood, Mahogany, Blackthorn and Vermilion. The partner's sprite is VAR_OBJ_GFX_ID_C (the same one the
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

PartnerJohto_UpdateVermilion::
	call PartnerJohto_SetGfx
	goto_if_set FLAG_PARTNER_SCENE_VERMILION_DONE, PartnerJohto_HideVermilion
	goto_if_unset FLAG_PARTNER_MET, PartnerJohto_HideVermilion
	goto_if_unset FLAG_DEFEATED_VERMILION_GYM, PartnerJohto_HideVermilion
	clearflag FLAG_HIDE_PARTNER_VERMILION
	return

PartnerJohto_HideVermilion::
	setflag FLAG_HIDE_PARTNER_VERMILION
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
	giveitem ITEM_SWEET_HEART
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox PartnerJohto_Text_BlackthornAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_PARTNER_SCENE_BLACKTHORN_DONE
	setflag FLAG_HIDE_PARTNER_BLACKTHORN
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_BLACKTHORN
	fadescreen FADE_FROM_BLACK
	release
	end

@ ---- VERMILION CITY (after the Vermilion GYM): the invitation to HOENN ----
PartnerJohto_EventScript_Vermilion::
	lock
	faceplayer
	msgbox PartnerJohto_Text_Vermilion, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PartnerJohto_VermilionNo
	msgbox PartnerJohto_Text_VermilionYes, MSGBOX_DEFAULT
	goto PartnerJohto_VermilionEnd

PartnerJohto_VermilionNo::
	msgbox PartnerJohto_Text_VermilionNo, MSGBOX_DEFAULT
	goto PartnerJohto_VermilionEnd

PartnerJohto_VermilionEnd::
	closemessage
	setflag FLAG_PARTNER_SCENE_VERMILION_DONE
	setflag FLAG_HIDE_PARTNER_VERMILION
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_VERMILION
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
	.string "LEADER there. OLIVINE's port is the\l"
	.string "only way in until the MAGNET TRAIN\l"
	.string "is repaired, so we came by ferry.\p"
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
	.string "{PARTNER}: {PLAYER}! I heard about the\n"
	.string "RADIO TOWER and the hideout. TEAM\l"
	.string "ROCKET is back, and you went\l"
	.string "straight in.\p"
	.string "I was scared for you. And a little\n"
	.string "in awe.\p"
	.string "I ran into that red-haired boy on\n"
	.string "the road. SILVER. He said he's the\l"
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
	.string "Good luck at the LEAGUE, {PLAYER}!$"

PartnerJohto_Text_Vermilion:
	.string "{PARTNER}: The harbor smells like salt\n"
	.string "and engine oil. It reminds me of\l"
	.string "HOENN.\p"
	.string "You beat the JOHTO LEAGUE, and now\n"
	.string "you're taking on KANTO. I'm so\l"
	.string "proud of you.\p"
	.string "Watching you made me want a JOHTO\n"
	.string "journey of my own. I told Dad I'd\l"
	.string "stay a while and take on the GYMs\l"
	.string "here. Your mom said I could use the\l"
	.string "spare room in NEW BARK as a base.\p"
	.string "{PLAYER}… whenever you pass through,\n"
	.string "stop by? I'd love to hear about\l"
	.string "every GYM.\p"
	.string "Will you? Promise?$"

PartnerJohto_Text_VermilionYes:
	.string "{PARTNER}: …Thank you. I'll be\n"
	.string "waiting at your place.\p"
	.string "Your mom has already found me an\n"
	.string "apron. I'm not sure how to feel\l"
	.string "about that.$"

PartnerJohto_Text_VermilionNo:
	.string "{PARTNER}: Oh. That's okay.\p"
	.string "Still call me, alright? I'll be\n"
	.string "hoping.$"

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

PartnerJohto_Text_PlateauName:
	.string "{PARTNER}$"

PartnerJohto_Text_PlateauCall:
	.string "{PLAYER}! It's {PARTNER}.\p"
	.string "I saw you made it to the INDIGO\n"
	.string "PLATEAU. Of course you did.\p"
	.string "I'm in KANTO, training for my own\n"
	.string "LEAGUE. Funny, we're climbing the\l"
	.string "same mountain from opposite sides.\p"
	.string "Don't let the ELITE FOUR rattle you.\n"
	.string "And don't hold anything back for\l"
	.string "my sake. I'd never forgive you.\p"
	.string "Whatever happens in there, call me\n"
	.string "after. Win or lose, I want to hear\l"
	.string "every bit of it.\p"
	.string "I'll be waiting at the other end.\n"
	.string "Go get them, {PLAYER}!$"


@ ---- After the 8th KANTO badge: a PokeGEAR call, then the scene in the player's New Bark home ----
@ Tail of the VIRIDIAN gym trip: the partner (who sailed home from VERMILION) is back in JOHTO and calls.
PartnerJohto_EventScript_HomeCall::
	lock
	call PartnerJohto_SetGfx
	setspeaker PartnerJohto_Text_PlateauName
	pokenavcall PartnerJohto_Text_HomeCall
	waitmessage
	delay 30
	setvar VAR_TEMP_1, 2
	setflag FLAG_PARTNER_HOME_CALL_DONE
	release
	end

@ Called from the New Bark home's OnTransition: the partner sits at the table with Mom until the scene is done.
PartnerJohto_UpdateHome::
	call PartnerJohto_SetGfx
	setflag FLAG_HIDE_PARTNER_HOME
	goto_if_set FLAG_PARTNER_HOME_SCENE_DONE, PartnerJohto_UpdateHome_End
	goto_if_unset FLAG_PARTNER_SCENE_VERMILION_DONE, PartnerJohto_UpdateHome_End
	clearflag FLAG_HIDE_PARTNER_HOME
	setobjectxyperm LOCALID_MOM, 8, 4
	setobjectmovementtype LOCALID_MOM, MOVEMENT_TYPE_FACE_LEFT
PartnerJohto_UpdateHome_End::
	return

PartnerJohto_EventScript_HomeScene::
	lock
	faceplayer
	goto_if_set FLAG_BADGE16_GET, PartnerJohto_HomeProposal
	goto_if_set FLAG_BADGE14_GET, PartnerJohto_HomeChat3
	goto_if_set FLAG_BADGE12_GET, PartnerJohto_HomeChat2
	call PartnerJohto_BufferStarter
	msgbox PartnerJohto_Text_HomeChat1, MSGBOX_DEFAULT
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

PartnerJohto_HomeProposal::
	msgbox PartnerJohto_Text_HomeGreet, MSGBOX_DEFAULT
	msgbox PartnerJohto_Text_HomeAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PartnerJohto_HomeNo
	msgbox PartnerJohto_Text_HomeYes, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_PARTNER_HOME_SCENE_DONE
	setflag FLAG_HIDE_PARTNER_HOME
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_HOME
	fadescreen FADE_FROM_BLACK
	msgbox PartnerJohto_Text_HomeMomAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

PartnerJohto_HomeNo::
	msgbox PartnerJohto_Text_HomeNoFirst, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PartnerJohto_HomeNotYet
	msgbox PartnerJohto_Text_HomeNoFinal, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_PARTNER_DECLINED
	setflag FLAG_PARTNER_HOME_SCENE_DONE
	setflag FLAG_HIDE_PARTNER_HOME
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARTNER_HOME
	fadescreen FADE_FROM_BLACK
	msgbox PartnerJohto_Text_HomeMomAfterNo, MSGBOX_DEFAULT
	closemessage
	release
	end

PartnerJohto_HomeNotYet::
	msgbox PartnerJohto_Text_HomeNotYet, MSGBOX_DEFAULT
	closemessage
	release
	end

PartnerJohto_Text_HomeCall:
	.string "{PLAYER}! It's {PARTNER}.\p"
	.string "You beat the last GYM in KANTO,\n"
	.string "didn't you? Your mom turned the news\l"
	.string "up so loud I heard it from the\l"
	.string "kitchen.\p"
	.string "Come home when you can. There's\n"
	.string "something I'd rather say to you in\l"
	.string "person than over a POKéGEAR.\p"
	.string "If the MAGNET TRAIN isn't running\n"
	.string "yet, that's the way back. I'll be\l"
	.string "here.$"

PartnerJohto_Text_HomeChat1:
	.string "{PARTNER}: Oh, hi, {PLAYER}! I'm using your\n"
	.string "mom's spare room as a base while I\l"
	.string "take on the JOHTO GYMs myself.\p"
	.string "FALKNER went down this morning. My\n"
	.string "{STR_VAR_1} won't let me forget it.\p"
	.string "Now tell me about KANTO. Don't skip\n"
	.string "the funny parts.$"

PartnerJohto_Text_HomeChat2:
	.string "{PARTNER}: Your mom keeps two tallies\n"
	.string "on the fridge now, yours and mine.\l"
	.string "Hers for you is longer. Don't tell\l"
	.string "her I noticed.\p"
	.string "JOHTO's GYMs are tougher than I\n"
	.string "expected. I like it.$"

PartnerJohto_Text_HomeChat3:
	.string "{PARTNER}: Mom wrote. She says the\n"
	.string "house in LITTLEROOT is far too big\l"
	.string "for one person, and she's thinking\l"
	.string "of moving back in with Dad in\l"
	.string "PETALBURG.\p"
	.string "Once somebody has a place of their\n"
	.string "own, she says. I wonder who she\l"
	.string "means.\p"
	.string "Almost there, {PLAYER}. One GYM left,\n"
	.string "and then the LEAGUE.$"

PartnerJohto_Text_HomeGreet:
	.string "MOM: There you are, {PLAYER}!\p"
	.string "{PARTNER} has been telling me all\n"
	.string "about your trip. I couldn't get a\l"
	.string "word in!\p"
	.string "{PARTNER}: Hi, {PLAYER}. I hope it's\n"
	.string "okay that I'm here. Your mom made\l"
	.string "me stay for dinner. Twice.\p"
	.string "MOM: I'll go and check on the stove.\n"
	.string "You two take your time.$"

PartnerJohto_Text_HomeAsk:
	.string "{PARTNER}: I've been rehearsing this\n"
	.string "since JOHTO. Since the LIGHTHOUSE,\l"
	.string "really.\p"
	.string "I came to you for help that day, and\n"
	.string "you just went. No questions. Every\l"
	.string "badge since then, every time you got\l"
	.string "back up…\p"
	.string "I don't want to be the friend who\n"
	.string "only calls, {PLAYER}. I want to be the\l"
	.string "one who's with you, for real.\l"
	.string "Whatever comes next.\p"
	.string "Will you be with me?$"

PartnerJohto_Text_HomeYes:
	.string "{PARTNER}: …Really?\p"
	.string "I mean, okay. Good. I was afraid you\n"
	.string "were going to say you needed to\l"
	.string "think about it.\p"
	.string "MOM: I heard that! Congratulations,\n"
	.string "you two!\p"
	.string "{PARTNER}: Thank you, ma'am!\p"
	.string "{PARTNER}: I should head home and tell\n"
	.string "Dad. He'll pretend he isn't thrilled.\l"
	.string "He'll fail.\p"
	.string "Finish what you started here, {PLAYER}.\n"
	.string "The ELITE FOUR is waiting. And then\l"
	.string "come to HOENN. I'll be there.\p"
	.string "I'll call you every night. Don't you\n"
	.string "dare not pick up!$"

PartnerJohto_Text_HomeNoFirst:
	.string "{PARTNER}: Oh. …Okay.\p"
	.string "Can I ask you one thing? Are you\n"
	.string "sure? It's fine to need time. I'd\l"
	.string "rather you tell me straight than\l"
	.string "say yes to be kind.$"

PartnerJohto_Text_HomeNotYet:
	.string "{PARTNER}: That's all right. That was\n"
	.string "a lot to spring on you in your own\l"
	.string "kitchen.\p"
	.string "Take your time. I'm not going\n"
	.string "anywhere.$"

PartnerJohto_Text_HomeNoFinal:
	.string "{PARTNER}: …Okay. Thank you for telling\n"
	.string "me straight. That's who you are.\p"
	.string "It stings a little. I won't pretend\n"
	.string "it doesn't. But I'd rather have you\l"
	.string "as a friend than lose you over this.\p"
	.string "I'll head back to HOENN and finish\n"
	.string "what I started here on my own.\p"
	.string "You can still call me. Any time.\n"
	.string "If you ever need someone beside you\l"
	.string "in a hard fight, you know my number.\p"
	.string "Good luck at the LEAGUE, {PLAYER}.$"

PartnerJohto_Text_HomeMomAfterNo:
	.string "MOM: Oh, dear… Come here.\p"
	.string "Some things take as long as they\n"
	.string "take. Whatever you decide, I'm proud\l"
	.string "of you.\p"
	.string "Now go win that LEAGUE. I'll have\n"
	.string "dinner waiting.$"

PartnerJohto_Text_HomeMomAfter:
	.string "MOM: Look at you. All grown up, and\n"
	.string "so brave. I'm so proud of you.\p"
	.string "Now go win that LEAGUE, dear.\n"
	.string "Everyone's waiting for you.$"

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
	msgbox PartnerSolo_Text_DeliverySwellow, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_FIRE_STONE
	giveitem ITEM_WATER_STONE
	giveitem ITEM_THUNDER_STONE
	giveitem ITEM_LEAF_STONE
	giveitem ITEM_MOON_STONE
	releaseall
	end

PartnerSolo_EventScript_GiftStones2::
	lockall
	pokenavcall PartnerSolo_Text_CallStones2
	waitmessage
	delay 30
	setflag FLAG_PARTNER_GIFT_STONES_2
	playmoncry SPECIES_PELIPPER, CRY_MODE_NORMAL
	msgbox PartnerSolo_Text_DeliveryPelipper, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_SUN_STONE
	giveitem ITEM_SHINY_STONE
	giveitem ITEM_DUSK_STONE
	giveitem ITEM_DAWN_STONE
	giveitem ITEM_ICE_STONE
	releaseall
	end

PartnerSolo_EventScript_GiftCandy::
	lockall
	pokenavcall PartnerSolo_Text_CallCandy
	waitmessage
	delay 30
	setflag FLAG_PARTNER_GIFT_CANDY
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	msgbox PartnerSolo_Text_DeliveryPidgeot, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_RARE_CANDY, 5
	giveitem ITEM_PP_MAX, 3
	releaseall
	end

PartnerSolo_EventScript_GiftCapsule::
	lockall
	pokenavcall PartnerSolo_Text_CallCapsule
	waitmessage
	delay 30
	setflag FLAG_PARTNER_GIFT_CAPSULE
	playmoncry SPECIES_SKARMORY, CRY_MODE_NORMAL
	msgbox PartnerSolo_Text_DeliverySkarmory, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_ABILITY_CAPSULE
	giveitem ITEM_GOLD_BOTTLE_CAP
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

PartnerSolo_Text_DeliverySwellow:
	.string "A SWELLOW swooped down with a package\n"
	.string "from MOM!$"

PartnerSolo_Text_DeliveryPelipper:
	.string "A PELIPPER glided in and dropped off a\n"
	.string "package from MOM!$"

PartnerSolo_Text_DeliveryPidgeot:
	.string "A PIDGEOT flew in with a package from\n"
	.string "MOM!$"

PartnerSolo_Text_DeliverySkarmory:
	.string "A SKARMORY landed with a clang and\n"
	.string "handed over a package from MOM!$"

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
