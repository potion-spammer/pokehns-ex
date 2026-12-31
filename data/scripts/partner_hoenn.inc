@ The partner's Hoenn story beats: the "I know them!" POKeGEAR call, and the WEATHER INSTITUTE tag battle.

PartnerHoenn_EventScript_Nop::
	return

@ ---- LAVARIDGE TOWN (after MT. CHIMNEY): "I know them!" ----
PartnerHoenn_EventScript_RocketCall::
	lock
	call PartnerJohto_SetGfx
	setspeaker PartnerHoenn_Text_CallName
	pokenavcall PartnerHoenn_Text_RocketCall
	waitmessage
	delay 30
	setvar VAR_TEMP_1, 2
	setflag FLAG_PARTNER_ROCKET_CALL_DONE
	release
	end

PartnerHoenn_Text_CallName:
	.string "{PARTNER}$"

PartnerHoenn_Text_RocketCall:
	.string "{PLAYER}! It's {PARTNER}.\p"
	.string "I heard you ran into TEAM AQUA and\n"
	.string "TEAM MAGMA. Both of them. Again.\p"
	.string "I know them!\p"
	.string "Years ago, AQUA wanted to flood the\n"
	.string "world and MAGMA wanted to dry it out.\l"
	.string "I ended up in the middle of it.\p"
	.string "They shouldn't be working at the same\n"
	.string "time. Not unless somebody's…\p"
	.string "If I recall correctly… no. Never mind.\p"
	.string "I'll see you soon. I think I know what\n"
	.string "they're up to.$"

@ ---- ROUTE 119 WEATHER INSTITUTE 2F: the partner joins the fight against SHELLY ----
@ Reached from the SHELLY script when the call is done and the scene hasn't happened yet.
PartnerHoenn_EventScript_WeatherInstScene::
	lockall
	msgbox Route119_WeatherInstitute_2F_Text_ShellyIntro, MSGBOX_DEFAULT
	closemessage
	call PartnerJohto_SetGfx
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PartnerHoenn_Text_WaitUp, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_PARTNER_WEATHER_INST
	addobject LOCALID_WEATHER_INSTITUTE_2F_PARTNER
	applymovement LOCALID_WEATHER_INSTITUTE_2F_PARTNER, PartnerHoenn_Movement_WalkIn
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox PartnerHoenn_Text_ImHere, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, PartnerHoenn_EventScript_WeatherInstBattle
	special LoadPlayerParty
	msgbox PartnerHoenn_Text_PickYourTeam, MSGBOX_DEFAULT
	closemessage
	goto PartnerHoenn_EventScript_WeatherInstScene_Retry

PartnerHoenn_EventScript_WeatherInstScene_Retry::
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, PartnerHoenn_EventScript_WeatherInstBattle
	special LoadPlayerParty
	goto PartnerHoenn_EventScript_WeatherInstScene_Retry

PartnerHoenn_EventScript_WeatherInstBattle::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, PartnerHoenn_EventScript_WeatherInstBattleMay
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, PartnerHoenn_EventScript_BattleBrendanFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, PartnerHoenn_EventScript_BattleBrendanWater
	multi_2_vs_2 TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyDefeat, TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Defeat, PARTNER_BRENDAN_GRASS_HNS
	goto PartnerHoenn_EventScript_WeatherInstAfter

PartnerHoenn_EventScript_BattleBrendanFire::
	multi_2_vs_2 TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyDefeat, TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Defeat, PARTNER_BRENDAN_FIRE_HNS
	goto PartnerHoenn_EventScript_WeatherInstAfter

PartnerHoenn_EventScript_BattleBrendanWater::
	multi_2_vs_2 TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyDefeat, TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Defeat, PARTNER_BRENDAN_WATER_HNS
	goto PartnerHoenn_EventScript_WeatherInstAfter

PartnerHoenn_EventScript_WeatherInstBattleMay::
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, PartnerHoenn_EventScript_BattleMayFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, PartnerHoenn_EventScript_BattleMayWater
	multi_2_vs_2 TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyDefeat, TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Defeat, PARTNER_MAY_GRASS_HNS
	goto PartnerHoenn_EventScript_WeatherInstAfter

PartnerHoenn_EventScript_BattleMayFire::
	multi_2_vs_2 TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyDefeat, TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Defeat, PARTNER_MAY_FIRE_HNS
	goto PartnerHoenn_EventScript_WeatherInstAfter

PartnerHoenn_EventScript_BattleMayWater::
	multi_2_vs_2 TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyDefeat, TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Defeat, PARTNER_MAY_WATER_HNS
	goto PartnerHoenn_EventScript_WeatherInstAfter

PartnerHoenn_EventScript_WeatherInstAfter::
	switch VAR_RESULT
	case 1, PartnerHoenn_EventScript_WeatherInstWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

PartnerHoenn_EventScript_WeatherInstWon::
	special LoadPlayerParty
	setflag TRAINER_FLAGS_START + TRAINER_SHELLY_WEATHER_INSTITUTE
	setflag TRAINER_FLAGS_START + TRAINER_GRUNT_WEATHER_INST_2
	setflag FLAG_PARTNER_WEATHER_SCENE_DONE
	@ The villains finally get a good look at who they're fighting.
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_FaceRight
	waitmovement 0
	msgbox PartnerHoenn_Text_ShellyRecognizes, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_ExclamationMark
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PartnerHoenn_Text_GruntPanics, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox PartnerHoenn_Text_ShellyRecovers, MSGBOX_DEFAULT
	closemessage
	msgbox PartnerHoenn_Text_PartnerReply, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WEATHER_INSTITUTE_2F_PARTNER, PartnerHoenn_Movement_WalkOut
	waitmovement 0
	setflag FLAG_HIDE_PARTNER_WEATHER_INST
	removeobject LOCALID_WEATHER_INSTITUTE_2F_PARTNER
	goto Route119_WeatherInstitute_2F_EventScript_ShellyDefeated

PartnerHoenn_Movement_WalkIn:
	walk_left
	walk_left
	step_end

PartnerHoenn_Movement_WalkOut:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

PartnerHoenn_Text_WaitUp:
	.string "???: Hold it right there!$"

PartnerHoenn_Text_ImHere:
	.string "{PARTNER}: Sorry I'm late, {PLAYER}!\n"
	.string "I told you I'd see you soon.\p"
	.string "I'll take the one on the left.\n"
	.string "Ready?$"

PartnerHoenn_Text_PickYourTeam:
	.string "{PARTNER}: Pick two POKéMON.\n"
	.string "I'll keep up.$"

PartnerHoenn_Text_ShellyRecognizes:
	.string "SHELLY: Ahaha… that stance.\n"
	.string "That blue-eyed glare. I know you.\p"
	.string "You… you're {PARTNER}!\p"
	.string "The kid who sank our ship!\n"
	.string "The HOENN CHAMPION!\p"
	.string "And you must be the one they moved\n"
	.string "into that LITTLEROOT house with.\l"
	.string "The whole coast has been gossiping.$"

PartnerHoenn_Text_GruntPanics:
	.string "GRUNT: C-CHAMPION?!\p"
	.string "Admin SHELLY, we're done for! We've\n"
	.string "got to run! Right now!$"

PartnerHoenn_Text_ShellyRecovers:
	.string "SHELLY: Quiet, you fool.\p"
	.string "…Hmph. Then again.\p"
	.string "Perhaps this isn't so bad.\p"
	.string "If the brat who beat us is meddling\n"
	.string "again, and has brought a friend\l"
	.string "just as strong…\p"
	.string "Then maybe somebody can finally stop\n"
	.string "what's coming. It isn't ours.$"

PartnerHoenn_Text_PartnerReply:
	.string "{PARTNER}: …What's coming?\p"
	.string "{PLAYER}, we'll talk later. I need to\n"
	.string "check on something. Stay safe!$"

@ ---- Picks the partner entry that matches the player's gender and Johto starter, then fights a tag battle ----
	.macro partner_multi t1:req, l1:req, t2:req, l2:req, after:req
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, PartnerMulti_May_\@
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, PartnerMulti_BrendanFire_\@
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, PartnerMulti_BrendanWater_\@
	multi_2_vs_2 \t1, \l1, \t2, \l2, PARTNER_BRENDAN_GRASS_HNS
	goto \after
PartnerMulti_BrendanFire_\@:
	multi_2_vs_2 \t1, \l1, \t2, \l2, PARTNER_BRENDAN_FIRE_HNS
	goto \after
PartnerMulti_BrendanWater_\@:
	multi_2_vs_2 \t1, \l1, \t2, \l2, PARTNER_BRENDAN_WATER_HNS
	goto \after
PartnerMulti_May_\@:
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, PartnerMulti_MayFire_\@
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, PartnerMulti_MayWater_\@
	multi_2_vs_2 \t1, \l1, \t2, \l2, PARTNER_MAY_GRASS_HNS
	goto \after
PartnerMulti_MayFire_\@:
	multi_2_vs_2 \t1, \l1, \t2, \l2, PARTNER_MAY_FIRE_HNS
	goto \after
PartnerMulti_MayWater_\@:
	multi_2_vs_2 \t1, \l1, \t2, \l2, PARTNER_MAY_WATER_HNS
	goto \after
	.endm

@ ---- MOSSDEEP SPACE CENTER 1F: ARCHIE and MAXIE call a truce (the redemption beat) ----
PartnerHoenn_EventScript_CheckTruce::
	goto_if_unset FLAG_DEFEATED_MAGMA_SPACE_CENTER, PartnerHoenn_EventScript_Nop
	goto_if_set FLAG_HOENN_TRUCE_DONE, PartnerHoenn_EventScript_Nop
	setvar VAR_TEMP_1, 1
	return

PartnerHoenn_EventScript_TruceScene::
	lockall
	call PartnerJohto_SetGfx
	clearflag FLAG_HIDE_TRUCE_PEOPLE
	addobject LOCALID_SPACE_CENTER_1F_TRUCE_ARCHIE
	addobject LOCALID_SPACE_CENTER_1F_TRUCE_MAXIE
	addobject LOCALID_SPACE_CENTER_1F_TRUCE_PARTNER
	delay 20
	msgbox PartnerHoenn_Text_TruceA, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_1F_TRUCE_ARCHIE, Common_Movement_FaceRight
	applymovement LOCALID_SPACE_CENTER_1F_TRUCE_MAXIE, Common_Movement_FaceLeft
	waitmovement 0
	msgbox PartnerHoenn_Text_TruceB, MSGBOX_DEFAULT
	closemessage
	msgbox PartnerHoenn_Text_TruceC, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SPACE_CENTER_1F_TRUCE_ARCHIE
	removeobject LOCALID_SPACE_CENTER_1F_TRUCE_MAXIE
	removeobject LOCALID_SPACE_CENTER_1F_TRUCE_PARTNER
	setflag FLAG_HIDE_TRUCE_PEOPLE
	setflag FLAG_HOENN_TRUCE_DONE
	setvar VAR_TEMP_1, 2
	fadescreen FADE_FROM_BLACK
	releaseall
	end

PartnerHoenn_Text_TruceA:
	.string "{PARTNER}: {PLAYER}! Over here.\p"
	.string "I found two people who need to say\n"
	.string "something. To each other, and to you.\p"
	.string "ARCHIE: Don't look at me like that.\n"
	.string "I'm only here because I have to be.\p"
	.string "MAXIE: …The feeling is mutual.$"

PartnerHoenn_Text_TruceB:
	.string "ARCHIE: MAXIE. Years of fighting.\n"
	.string "The sea against the land.\p"
	.string "And a stranger in black walks in and\n"
	.string "takes both our homes at once.\p"
	.string "MAXIE: GIOVANNI wants GROUDON and\n"
	.string "KYOGRE. Not to share the world. To own\l"
	.string "it.\p"
	.string "ARCHIE: Land and sea, MAXIE. We can\n"
	.string "settle which one matters after this\l"
	.string "man is gone.\p"
	.string "MAXIE: Agreed. For once.\p"
	.string "ARCHIE: Then it's a truce.\n"
	.string "MAXIE: For now.$"

PartnerHoenn_Text_TruceC:
	.string "ARCHIE: My crew will hold the harbor.\n"
	.string "MAXIE: Mine will hold the roads.\p"
	.string "ARCHIE: The ORBS stay with us. If he\n"
	.string "gets one, he gets a titan.\p"
	.string "MAXIE: Whatever happens, GIOVANNI must\n"
	.string "not reach them first.\p"
	.string "{PARTNER}: I'll keep in touch, {PLAYER}.\n"
	.string "We finish this together.$"

@ ---- MOSSDEEP SPACE CENTER 2F: GIOVANNI waits for the final battle ----
PartnerHoenn_EventScript_ShowGiovanniIfReady::
	goto_if_unset FLAG_HOENN_TRUCE_DONE, PartnerHoenn_EventScript_Nop
	goto_if_lt VAR_SKY_PILLAR_STATE, 2, PartnerHoenn_EventScript_Nop
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, PartnerHoenn_EventScript_Nop
	clearflag FLAG_HIDE_SPACE_CENTER_GIOVANNI
	return

PartnerHoenn_EventScript_GiovanniFinal::
	lock
	faceplayer
	call PartnerJohto_SetGfx
	msgbox PartnerHoenn_Text_FinalIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PartnerHoenn_EventScript_FinalNotReady
	clearflag FLAG_HIDE_PARTNER_SPACE_CENTER
	addobject LOCALID_SPACE_CENTER_PARTNER_FINAL
	applymovement LOCALID_SPACE_CENTER_PARTNER_FINAL, Common_Movement_FaceUp
	waitmovement 0
	msgbox PartnerHoenn_Text_FinalPartnerJoins, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_eq VAR_RESULT, 0, PartnerHoenn_EventScript_FinalCancel
	partner_multi TRAINER_GIOVANNI_FINAL_1, PartnerHoenn_Text_Giovanni1Defeat, TRAINER_ARCHER_FINAL, PartnerHoenn_Text_ArcherDefeat, PartnerHoenn_EventScript_FinalRound1Done

PartnerHoenn_EventScript_FinalNotReady::
	msgbox PartnerHoenn_Text_FinalNotReady, MSGBOX_DEFAULT
	release
	end

PartnerHoenn_EventScript_FinalCancel::
	special LoadPlayerParty
	removeobject LOCALID_SPACE_CENTER_PARTNER_FINAL
	setflag FLAG_HIDE_PARTNER_SPACE_CENTER
	release
	end

PartnerHoenn_EventScript_FinalRound1Done::
	switch VAR_RESULT
	case 1, PartnerHoenn_EventScript_FinalRound1Won
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

PartnerHoenn_EventScript_FinalRound1Won::
	special LoadPlayerParty
	special HealPlayerParty
	msgbox PartnerHoenn_Text_FinalBetween, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_eq VAR_RESULT, 0, PartnerHoenn_EventScript_FinalRound2Pick
	partner_multi TRAINER_GIOVANNI_FINAL_2, PartnerHoenn_Text_Giovanni2Defeat, TRAINER_ARIANA_FINAL, PartnerHoenn_Text_ArianaDefeat, PartnerHoenn_EventScript_FinalRound2Done

PartnerHoenn_EventScript_FinalRound2Pick::
	special LoadPlayerParty
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_eq VAR_RESULT, 0, PartnerHoenn_EventScript_FinalRound2Pick
	partner_multi TRAINER_GIOVANNI_FINAL_2, PartnerHoenn_Text_Giovanni2Defeat, TRAINER_ARIANA_FINAL, PartnerHoenn_Text_ArianaDefeat, PartnerHoenn_EventScript_FinalRound2Done

PartnerHoenn_EventScript_FinalRound2Done::
	switch VAR_RESULT
	case 1, PartnerHoenn_EventScript_FinalWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

PartnerHoenn_EventScript_FinalWon::
	special LoadPlayerParty
	setflag FLAG_GIOVANNI_FINAL_DONE
	msgbox PartnerHoenn_Text_FinalWon, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SILVER_SPACE_CENTER
	addobject LOCALID_SPACE_CENTER_SILVER
	delay 20
	applymovement LOCALID_SPACE_CENTER_SILVER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox PartnerHoenn_Text_SilverArrives, MSGBOX_DEFAULT
	closemessage
	msgbox PartnerHoenn_Text_GiovanniReleases, MSGBOX_DEFAULT
	closemessage
	call PartnerHoenn_EventScript_GiveAuroraTicket
	msgbox PartnerHoenn_Text_GiovanniTicket, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_CERULEANCAVE_GUARD
	clearflag FLAG_HIDE_MEWTWO
	msgbox PartnerHoenn_Text_OrbsArchie, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	giveitem ITEM_BLUE_ORB
	msgbox PartnerHoenn_Text_OrbsMaxie, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	giveitem ITEM_RED_ORB
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_SPACE_CENTER_GIOVANNI
	removeobject LOCALID_SPACE_CENTER_GIOVANNI
	removeobject LOCALID_SPACE_CENTER_PARTNER_FINAL
	setflag FLAG_HIDE_PARTNER_SPACE_CENTER
	removeobject LOCALID_SPACE_CENTER_SILVER
	setflag FLAG_HIDE_SILVER_SPACE_CENTER
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@ ARCHIE and MAXIE hand over the ORBS only now, to show they want to protect HOENN, not rule it.
@ (They are at the harbor and on the roads; the partner carries their message. The Sootopolis rework will let them hand them over in person.)
PartnerHoenn_Text_OrbsArchie:
	.string "{PARTNER}: ARCHIE and MAXIE sent word.\n"
	.string "They want you to have these.\p"
	.string "ARCHIE says: “Take the BLUE ORB. We\n"
	.string "spent years trying to own the sea. You\l"
	.string "just showed us how to protect it.”$"

PartnerHoenn_Text_OrbsMaxie:
	.string "MAXIE says: “The RED ORB too. Don't\n"
	.string "make me regret it.”$"

@ The AURORA TICKET only works at the port with FLAG_ENABLE_SHIP_BIRTH_ISLAND set. If the bag is full, STEVEN hands it over later.
PartnerHoenn_EventScript_GiveAuroraTicket::
	checkitemspace ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	playfanfare MUS_OBTAIN_ITEM
	giveitem ITEM_AURORA_TICKET
	setflag FLAG_RECEIVED_AURORA_TICKET
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	return

PartnerHoenn_Text_SilverArrives:
	.string "???: Father.\p"
	.string "{RIVAL}: It's over. Please.\n"
	.string "No more.\p"
	.string "{PARTNER}: {RIVAL}…\p"
	.string "GIOVANNI: …{RIVAL}. You came all this\n"
	.string "way. After everything I did.\p"
	.string "{RIVAL}: I came because I finally\n"
	.string "learned something. You can too.$"

PartnerHoenn_Text_GiovanniReleases:
	.string "GIOVANNI: …Perhaps I can.\p"
	.string "MEWTWO. DEOXYS. You are no longer\n"
	.string "mine to command. Go.\p"
	.string "MEWTWO will return to its cave in\n"
	.string "CERULEAN. DEOXYS will fly back to\l"
	.string "BIRTH ISLAND.\p"
	.string "And the titans will return to their\n"
	.string "own places, with their orbs.\p"
	.string "Take this, {PLAYER}. It's the ticket\n"
	.string "to BIRTH ISLAND. I won't need it.$"

PartnerHoenn_Text_GiovanniTicket:
	.string "GIOVANNI: Use it well.\p"
	.string "{RIVAL}: Come on, Father. We have a lot\n"
	.string "to answer for.\p"
	.string "{PARTNER}: {PLAYER}… Let's go home.\n"
	.string "I think the sea and the land can rest.$"

PartnerHoenn_Text_FinalIntro:
	.string "GIOVANNI: You came. And with the\n"
	.string "HOENN CHAMPION's blessing, no doubt.\p"
	.string "The titans answer to MEWTWO's mind\n"
	.string "and DEOXYS's signal. My signal.\p"
	.string "Are you ready to face them?$"

PartnerHoenn_Text_FinalNotReady:
	.string "GIOVANNI: Take your time. The\n"
	.string "world will still be mine afterward.$"

PartnerHoenn_Text_FinalPartnerJoins:
	.string "{PARTNER}: I'm here, {PLAYER}.\p"
	.string "GIOVANNI: …So it is you. Another\n"
	.string "meddling child, like RED years ago.\p"
	.string "And beside you, the one who broke\n"
	.string "AQUA and MAGMA. Wherever I go, you\l"
	.string "two keep turning up.\p"
	.string "Whatever binds you, it is a nuisance.\n"
	.string "How fitting. Now both of you at once.$"

PartnerHoenn_Text_Giovanni1Defeat:
	.string "Hmph. Not bad.\n"
	.string "But that was only the warm-up.$"

PartnerHoenn_Text_ArcherDefeat:
	.string "Lord GIOVANNI… I failed.$"

PartnerHoenn_Text_FinalBetween:
	.string "GIOVANNI: You're strong. Both of you.\p"
	.string "Then you'll see what a real signal\n"
	.string "can do.\p"
	.string "{PARTNER}: Heal up, {PLAYER}. Here.\n"
	.string "Pick your next three. This is it.$"

PartnerHoenn_Text_Giovanni2Defeat:
	.string "Impossible… The titans…\n"
	.string "The signal… it was perfect!$"

PartnerHoenn_Text_ArianaDefeat:
	.string "No! Lord GIOVANNI!$"

PartnerHoenn_Text_FinalWon:
	.string "GIOVANNI: …I see.\p"
	.string "I built this on the strength of\n"
	.string "others. I lost to the strength of\l"
	.string "two. How… poetic.\p"
	.string "{PARTNER}: It's over, GIOVANNI.$"
