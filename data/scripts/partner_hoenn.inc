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
	.string "The HOENN CHAMPION!$"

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
