PokemonLeague_HallOfFame_hns_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_HallOfFame_OnFrame
	.byte 0

PokemonLeague_HallOfFame_OnFrame::
	map_script_2 VAR_LEAGUE_STATE, 6, PokemonLeague_HallOfFame_EventScript_Cutscene
	.2byte 0

PokemonLeague_HallOfFame_EventScript_Cutscene::
	lock
	goto_if_set FLAG_IS_CHAMPION, PokemonLeague_HallOfFame_EventScript_CutsceneKantoChamp
	applymovement LOCALID_HALLOFFAME_LANCE, PokemonLeague_HallOfFame_Movement_LanceEnter
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_HallOfFame_Movement_PlayerEnter
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_HALLOFFAME_LANCE
	call PokemonLeague_HallOfFame_TryRotationSpeech
	call_if_eq VAR_RESULT, FALSE, PokemonLeague_HallOfFame_LanceSpeechFirst
	closemessage
	special GivePartyMonChampionRibbon
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD_FRLG
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD_FRLG
	delay 40
	setvar VAR_TEMP_1, 1
	call PokemonLeague_HallOfFame_EventScript_SetFirstGameClearFlags
	setrespawn HEAL_LOCATION_NEW_BARK_TOWN_HNS
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	waitstate
	releaseall
	end

PokemonLeague_HallOfFame_EventScript_CutsceneKantoChamp::
	applymovement LOCALID_HALLOFFAME_LANCE, PokemonLeague_HallOfFame_Movement_LanceEnter
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_HallOfFame_Movement_PlayerEnter
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_HALLOFFAME_LANCE
	call PokemonLeague_HallOfFame_TryRotationSpeech
	call_if_eq VAR_RESULT, FALSE, PokemonLeague_HallOfFame_LanceSpeechRematch
	closemessage
	special GivePartyMonChampionRibbon
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD_FRLG
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD_FRLG
	delay 40
	setvar VAR_TEMP_1, 1
	call_if_unset FLAG_IS_KANTO_CHAMPION, PartnerJohto_EventScript_MoveInScene
	call PokemonLeague_HallOfFame_EventScript_SetGameClearFlags
	setrespawn HEAL_LOCATION_NEW_BARK_TOWN_HNS
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	waitstate
	releaseall
	end

PokemonLeague_HallOfFame_EventScript_SetFirstGameClearFlags::
	setflag FLAG_HIDE_AZALEA_TOWN_SLOWPOKE
	setflag FLAG_HIDE_SLOWPOKE_WELL_TAILLESS_SLOWPOKES
	clearflag FLAG_HIDE_AZALEA_TOWN_TAILED_SLOWPOKES
	clearflag FLAG_HIDE_LEAGUE_BLACKBELT
	setflag FLAG_IS_CHAMPION
	setflag FLAG_HIDE_BATTLEFRONTIER_ENGINEER
	setvar VAR_LEAGUE_STATE, 1
	setvar VAR_NEWBARK_TOWN_STATE, 6
	setvar VAR_SSAQUA_STATE, 0
	return

PokemonLeague_HallOfFame_EventScript_SetGameClearFlags::
	setflag FLAG_HIDE_AZALEA_TOWN_SLOWPOKE
	setflag FLAG_HIDE_SLOWPOKE_WELL_TAILLESS_SLOWPOKES
	clearflag FLAG_HIDE_AZALEA_TOWN_TAILED_SLOWPOKES
	clearflag FLAG_HIDE_LATIOS
	clearflag FLAG_HIDE_LATIAS
	@ FLAG_HIDE_RAYQUAZA stays set: the early copy is locked, the Hoenn encounter is the only one
	@ FLAG_HIDE_GROUDON stays set: the early copy is locked, the Hoenn encounter is the only one
	@ FLAG_HIDE_KYOGRE stays set: the early copy is locked, the Hoenn encounter is the only one
	@ FLAG_HIDE_MEWTWO stays set: Mewtwo waits for Giovanni's release
	clearflag FLAG_HIDE_VERMILION_SNORLAX
	clearflag FLAG_HIDE_UNION_CAVE_LAPRAS
	clearflag FLAG_HIDE_SUDOWOODO
	clearflag FLAG_HIDE_ZAPDOS
	clearflag FLAG_HIDE_ARTICUNO
	clearflag FLAG_HIDE_MOLTRES
	clearflag FLAG_ITEM_GS_BALL
	setflag FLAG_HIDE_BATTLEFRONTIER_ENGINEER
	setflag FLAG_IS_KANTO_CHAMPION
	setvar VAR_COMPLETED_LUGIA, 4
	clearflag FLAG_HIDE_LUGIA
	setvar VAR_COMPLETED_HO_OH, 4
	clearflag FLAG_HIDE_HO_OH
	call PokemonLeague_HallOfFame_EventScript_SpawnRoamers
	call_if_ge VAR_SUICUNE_ENCOUNTERS, 8, PokemonLeague_HallOfFame_EventScript_SpawnSuicune
	call_if_set FLAG_CAUGHT_CELEBI, PokemonLeague_HallOfFame_EventScript_SpawnSecondCelebi
	call_if_ge VAR_VIRIDIAN_FOREST_PICHU, 4, PokemonLeague_HallOfFame_EventScript_SpawnPichu
	call_if_ge VAR_ALOLA_STATE, 4, PokemonLeague_HallOfFame_EventScript_SpawnAlolaMons
	call PokemonLeague_HallOfFame_EventScript_SpawnSinjohMons
	call_if_ge VAR_SINJOH_STORYLINE, 13 PokemonLeague_HallOfFame_EventScript_SpawnArceus
	clearflag FLAG_DEFEATED_MEW
	clearflag FLAG_CAUGHT_MEW
	clearflag FLAG_BATTLED_DEOXYS
	clearflag FLAG_DEFEATED_DEOXYS
	clearflag FLAG_SUMMONED_MTMOON_JIRACHI
	setvar VAR_LEAGUE_STATE, 1
	return

PokemonLeague_HallOfFame_EventScript_SpawnAlolaMons::
	clearflag FLAG_HIDE_TAPU_BULU
	clearflag FLAG_HIDE_TAPU_FINI
	clearflag FLAG_HIDE_TAPU_KOKO
	clearflag FLAG_HIDE_TAPU_LELE
	clearflag FLAG_HIDE_DUGTRIO_ALOLA
	clearflag FLAG_HIDE_MAROWAK_ALOLA
	clearflag FLAG_HIDE_EXEGGUTOR_ALOLA
	clearflag FLAG_HIDE_SANDSLASH_ALOLA
	clearflag FLAG_HIDE_NINETALES_ALOLA
	clearflag FLAG_HIDE_MUK_ALOLA
	clearflag FLAG_HIDE_RAICHU_ALOLA
	clearflag FLAG_HIDE_GOLEM_ALOLA
	return

PokemonLeague_HallOfFame_EventScript_SpawnSinjohMons::
	@ FLAG_HIDE_SINJOHRUINS_REGIROCK stays set: the Regis are Hoenn-only; Regigigas opens once all three are caught
	@ FLAG_HIDE_SINJOHRUINS_REGICE stays set: the Regis are Hoenn-only; Regigigas opens once all three are caught
	@ FLAG_HIDE_SINJOHRUINS_REGISTEEL stays set: the Regis are Hoenn-only; Regigigas opens once all three are caught
	clearflag FLAG_HIDE_SINJOHRUINS_REGIELEKI
	clearflag FLAG_HIDE_SINJOHRUINS_REGIDRAGO
	@ FLAG_HIDE_SINJOHRUINS_REGIGIGAS stays set: the Regis are Hoenn-only; Regigigas opens once all three are caught
	return

PokemonLeague_HallOfFame_EventScript_SpawnArceus::
	clearflag FLAG_HIDE_SINJOHRUINS_ARCEUSROOM_ARCEUS
	return

PokemonLeague_HallOfFame_EventScript_SpawnPichu::
	clearflag FLAG_HIDE_VIRIDIAN_FOREST_SPIKY_EARED_PICHU
	return

PokemonLeague_HallOfFame_EventScript_SpawnRoamers::
	clearflag FLAG_CAUGHT_ENTEI
	clearflag FLAG_CAUGHT_RAIKOU
	special InitRoamer
	copyvar VAR_0x8004, VAR_ROAMER_POKEMON_HNS
	special InitKantoRoamers
	setflag FLAG_LATIOS_OR_LATIAS_ROAMING
	return

PokemonLeague_HallOfFame_EventScript_SpawnSuicune::
	clearflag FLAG_HIDE_ROUTE25_SUICUNE
	return

PokemonLeague_HallOfFame_EventScript_SpawnSecondCelebi::
	clearflag FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI
	return

PokemonLeague_HallOfFame_Movement_LanceEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	face_left
	step_end

PokemonLeague_HallOfFame_Movement_PlayerEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	face_right
	step_end

PokemonLeague_HallOfFame_LanceText:
    .string "LANCE: It's been a long time since I\n"
    .string "last came here.\p"
    .string "This is where we honor the LEAGUE\n"
    .string "CHAMPIONS for all eternity.\p"
    .string "Their courageous POKéMON are also\n"
    .string "inducted.\p"
    .string "Here today, we witnessed the rise\n"
    .string "of a new LEAGUE CHAMPION--a\p"
    .string "trainer who feels compassion for,\n"
    .string "and trust toward, all POKéMON.\p"
    .string "A trainer who succeeded through\n"
    .string "perseverance and determination.\p"
    .string "The new LEAGUE CHAMPION who has\n"
    .string "all the makings of greatness!\p"
    .string "{PLAYER}, allow me to register you\n"
    .string "and your partners as CHAMPIONS!$"

PokemonLeague_HallOfFame_Rematch_LanceText:
    .string "LANCE: I remember, it wasn't long ago\n"
    .string "I stood here, welcoming you as\p"
    .string "the CHAMPION of JOHTO.\p"
    .string "And now, here we are again, in this\n"
    .string "sacred place where we honor the very\p"
    .string "best trainers and their POKéMON.\p"
    .string "Today, you've proven yourself not\n"
    .string "just in JOHTO, but in KANTO as well,\l"
    .string "besting even my strongest team.\p"
    .string "You've shown remarkable compassion\n"
    .string "and trust in your POKéMON,\l"
    .string "a bond that has carried you to\l"
    .string "victory time and again.\p"
    .string "Your journey, marked by\n"
    .string "perseverance and unwavering\l"
    .string "determination,\l"
    .string "speaks to your true spirit as a\l"
    .string "trainer.\p"
    .string "You have all the makings of a true\n"
    .string "great, perhaps even the greatest.\p"
    .string "{PLAYER}, it is my honor to register\n"
    .string "you, and your trusted partners,\l"
    .string "as champions once again.$"

@ The object here wears the champion's sprite (VAR_OBJ_GFX_ID_E, set when the Champions Room loaded), so the speech has to
@ match whoever held the seat this time. Lance keeps his original speeches; the rotating champions get their own.
PokemonLeague_HallOfFame_LanceSpeechFirst::
	msgbox PokemonLeague_HallOfFame_LanceText, MSGBOX_DEFAULT
	return

PokemonLeague_HallOfFame_LanceSpeechRematch::
	msgbox PokemonLeague_HallOfFame_Rematch_LanceText, MSGBOX_DEFAULT
	return

PokemonLeague_HallOfFame_TryRotationSpeech::
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BLUE_HNS, PokemonLeague_HallOfFame_SpeechBlue
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_LEAF, PokemonLeague_HallOfFame_SpeechGreen
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_GOLD_NORMAL_HNS, PokemonLeague_HallOfFame_SpeechHero
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_KRIS_NORMAL_HNS, PokemonLeague_HallOfFame_SpeechHero
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_MAY_NORMAL, PokemonLeague_HallOfFame_SpeechPartner
	goto_if_eq VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BRENDAN_NORMAL, PokemonLeague_HallOfFame_SpeechPartner
	setvar VAR_RESULT, FALSE
	return

PokemonLeague_HallOfFame_SpeechBlue::
	msgbox PokemonLeague_HallOfFame_BlueText, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

PokemonLeague_HallOfFame_SpeechGreen::
	msgbox PokemonLeague_HallOfFame_GreenText, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

PokemonLeague_HallOfFame_SpeechHero::
	call ChampionRotation_BufferHeroName
	msgbox PokemonLeague_HallOfFame_HeroText, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

PokemonLeague_HallOfFame_SpeechPartner::
	msgbox PokemonLeague_HallOfFame_PartnerText, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

PokemonLeague_HallOfFame_BlueText:
    .string "BLUE: Quiet in here, after all that\n"
    .string "noise.\p"
    .string "Every trainer who beat the LEAGUE is\n"
    .string "on that wall. Even a few I would\l"
    .string "rather forget.\p"
    .string "{PLAYER}, you earned your spot. And I\n"
    .string "won't pretend I'm not a little\l"
    .string "jealous.\p"
    .string "Now step up. Let's get you and your\n"
    .string "POKéMON on the record!$"

PokemonLeague_HallOfFame_GreenText:
    .string "GREEN: The HALL OF FAME. I used to\n"
    .string "think a place like this was for other\l"
    .string "people.\p"
    .string "{PLAYER}, you helped me believe I could\n"
    .string "stand in this room, even as the one\l"
    .string "who lost.\p"
    .string "Come on. Let's get you and your\n"
    .string "POKéMON recorded for good!$"

PokemonLeague_HallOfFame_HeroText:
    .string "{STR_VAR_2}: The HALL OF FAME! I dreamed\n"
    .string "about this room all the way from\l"
    .string "NEW BARK TOWN.\p"
    .string "{PLAYER}, you got here first. But the\n"
    .string "best seat in the house was watching\l"
    .string "you win.\p"
    .string "Go on. Let's get you and your\n"
    .string "POKéMON on the record!$"

PokemonLeague_HallOfFame_PartnerText:
    .string "{PARTNER}: So this is where my own\n"
    .string "record lives. It looks different from\l"
    .string "the other side of the glass.\p"
    .string "{PLAYER}, I'm so proud of you. Two of\n"
    .string "us, in the same hall.\p"
    .string "Go on, register your team. I'll be\n"
    .string "right here.$"
