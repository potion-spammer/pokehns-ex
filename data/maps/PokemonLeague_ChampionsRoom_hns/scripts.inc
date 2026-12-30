PokemonLeague_ChampionsRoom_hns_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionRoom_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, PokemonLeague_ChampionsRoom_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonLeague_ChampionsRoom_OnTransition
	.byte 0

PokemonLeague_ChampionsRoom_OnResume::
	setvar VAR_0x8004, 4
	special DoPokemonLeagueLightingEffect
	end

ChampionRoom_OnFrame::
	map_script_2 VAR_TEMP_0, 0, ChampionRoom_CloseDoor
	.2byte 0

ChampionRoom_CloseDoor::
	lock
	setflag FLAG_TEMP_2
	special DrawWholeMapView
	applymovement OBJ_EVENT_ID_PLAYER, ChamionRoom_Movement_Enter
	waitmovement 0
	setvar VAR_TEMP_0, 1
	release
	end

ChamionRoom_Movement_Enter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

ChampionRoom_Trigger::
	lock
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp1
	waitmovement 0
	release
	end

PokemonLeague_WillsRoom_EventScript_Lance::
	lockall
	call_if_eq VAR_FACING, DIR_EAST, PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingEast
	call_if_eq VAR_FACING, DIR_SOUTH, PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingSouth
	call_if_eq VAR_FACING, DIR_WEST, PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingWest
	faceplayer
	goto_if_set FLAG_IS_CHAMPION, PokemonLeague_WillsRoom_EventScript_LanceRematch
	msgbox PokemonLeague_ChampionsRoom_Text_BattleIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call EliteTier_LANCE
	trainerbattle_no_intro TRAINER_LANCE_1_HNS, PokemonLeague_ChampionsRoom_Text_BattleWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatJohto

PokemonLeague_WillsRoom_EventScript_LanceRematch::
	@ KANTO LEAGUE rematches rotate the champion: Lance -> the partner -> BLUE -> the other GOLD/SILVER hero. The first KANTO LEAGUE run is the partner.
	call ChampionRotation_Select
	goto_if_eq VAR_RESULT, 1, ChampionRotation_Partner
	goto_if_eq VAR_RESULT, 2, ChampionRotation_Blue
	goto_if_eq VAR_RESULT, 3, ChampionRotation_Hero
	goto_if_eq VAR_RESULT, 4, ChampionRotation_Green
	goto_if_unset FLAG_IS_KANTO_CHAMPION, PokemonLeague_WillsRoom_EventScript_LanceRematchStandard
	goto_if_ge VAR_SINJOH_STORYLINE, 13, PokemonLeague_WillsRoom_EventScript_LanceRematchPostOBC

PokemonLeague_WillsRoom_EventScript_LanceRematchStandard::
	msgbox PokemonLeague_ChampionsRoom_Text_RematchBattleIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call EliteTier_LANCE
	trainerbattle_no_intro TRAINER_LANCE_2_HNS, PokemonLeague_ChampionsRoom_Text_BattleWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

PokemonLeague_WillsRoom_EventScript_LanceRematchPostOBC::
	msgbox PokemonLeague_ChampionsRoom_Text_RematchBattleIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call EliteTier_LANCE
	trainerbattle_no_intro TRAINER_LANCE_POSTOBC_HNS, PokemonLeague_ChampionsRoom_Text_BattleWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

PokemonLeague_WillsRoom_EventScript_LanceOnDefeatJohto::
	clearflag FLAG_TEMP_5
	call ChampionRotation_AfterText
	closemessage
	call LeagueGrind_Johto
	setmetatile 6, 1, 0x3F2, FALSE
	setmetatile 6, 2, 0x296, FALSE	
	playse SE_BANG
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	special DrawWholeMapView
	playse SE_PIN
	applymovement LOCALID_LEAGUE_LANCE, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LEAGUE_LANCE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerMoveToCenter
	applymovement LOCALID_LEAGUE_LANCE, PokemonLeague_ChampionsRoom_Movement_LanceMoveOver
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_LEAGUE_LANCE
	addobject LOCALID_LEAGUE_MARY
	addobject LOCALID_LEAGUE_OAK
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryEnter
	waitmovement 0
	msgbox PokemonLeague_ChampionsRoom_Text_MaryOhNoOak, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEAGUE_OAK, PokemonLeague_ChampionsRoom_Movement_OakEnter
	delay 60
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryMoveOver
	waitmovement LOCALID_LEAGUE_MARY
	waitmovement LOCALID_LEAGUE_OAK
	msgbox PokemonLeague_ChampionsRoom_Text_OakCongratulations, MSGBOX_DEFAULT
	call ChampionRotation_OakReaction
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryInterview
	waitmovement 0
	msgbox PokemonLeague_ChampionsRoom_Text_MaryInterview, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEAGUE_LANCE, PokemonLeague_ChampionsRoom_Movement_LanceAnxious
	waitmovement 0
	call ChampionRotation_NoisyText
	closemessage
	applymovement LOCALID_LEAGUE_LANCE, PokemonLeague_ChampionsRoom_Movement_LanceLeave
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerLeave
	waitmovement LOCALID_LEAGUE_LANCE
	@setobjectxyperm LOCALID_LEAGUE_LANCE, 6, 14
	removeobject LOCALID_LEAGUE_LANCE
	playse SE_EXIT
	waitmovement OBJ_EVENT_ID_PLAYER
	special SpawnCameraObject
	removeobject OBJ_EVENT_ID_PLAYER
	playse SE_EXIT
	waitse
	delay 50
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LEAGUE_MARY, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LEAGUE_MARY
	msgbox PokemonLeague_ChampionsRoom_Text_MaryNoInterview, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LEAGUE_STATE, 6
	warpsilent MAP_POKEMON_LEAGUE_HALL_OF_FAME_HNS, 0
	waitstate
	releaseall
	end

PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto::
	clearflag FLAG_TEMP_5
	call ChampionRotation_Advance
	call ChampionRotation_AfterText
	closemessage
	call LeagueGrind_Kanto
	setmetatile 6, 1, 0x3F2, FALSE
	setmetatile 6, 2, 0x296, FALSE	
	playse SE_BANG
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	special DrawWholeMapView
	playse SE_PIN
	applymovement LOCALID_LEAGUE_LANCE, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LEAGUE_LANCE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerMoveToCenter
	applymovement LOCALID_LEAGUE_LANCE, PokemonLeague_ChampionsRoom_Movement_LanceMoveOver
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_LEAGUE_LANCE
	addobject LOCALID_LEAGUE_MARY
	addobject LOCALID_LEAGUE_OAK
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryEnter
	waitmovement 0
	msgbox PokemonLeague_ChampionsRoom_Text_MaryOhNoOak, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEAGUE_OAK, PokemonLeague_ChampionsRoom_Movement_OakEnter
	delay 60
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryMoveOver
	waitmovement LOCALID_LEAGUE_MARY
	waitmovement LOCALID_LEAGUE_OAK
	msgbox PokemonLeague_ChampionsRoom_Text_RematchOakCongratulations, MSGBOX_DEFAULT
	call ChampionRotation_OakReaction
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryInterview
	waitmovement 0
	msgbox PokemonLeague_ChampionsRoom_Text_RematchMaryInterview, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEAGUE_LANCE, PokemonLeague_ChampionsRoom_Movement_LanceAnxious
	waitmovement 0
	call ChampionRotation_NoisyText
	closemessage
	applymovement LOCALID_LEAGUE_LANCE, PokemonLeague_ChampionsRoom_Movement_LanceLeave
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerLeave
	waitmovement LOCALID_LEAGUE_LANCE
	@setobjectxyperm LOCALID_LEAGUE_LANCE, 6, 14
	removeobject LOCALID_LEAGUE_LANCE
	playse SE_EXIT
	waitmovement OBJ_EVENT_ID_PLAYER
	special SpawnCameraObject
	removeobject OBJ_EVENT_ID_PLAYER
	playse SE_EXIT
	waitse
	delay 50
	applymovement LOCALID_LEAGUE_MARY, PokemonLeague_ChampionsRoom_Movement_MaryLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LEAGUE_MARY, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LEAGUE_MARY
	msgbox PokemonLeague_ChampionsRoom_Text_RematchMaryNoInterview, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LEAGUE_STATE, 6
	warpsilent MAP_POKEMON_LEAGUE_HALL_OF_FAME_HNS, 0
	waitstate
	releaseall
	end

PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingEast::
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingEast
	waitmovement 0
	return
PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingSouth::
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingSouth
	waitmovement 0
	return
PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingWest::
	applymovement OBJ_EVENT_ID_PLAYER, PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingWest
	waitmovement 0
	return

PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingEast:
	walk_down
	walk_right
	face_up
	step_end
PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingSouth:
	walk_left
	walk_down
	walk_down
	walk_right
	face_up
	step_end
PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingWest:
	walk_down
	walk_left
	face_up
	step_end

PokemonLeague_ChampionsRoom_Movement_PlayerMoveToCenter:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

PokemonLeague_ChampionsRoom_Movement_LanceMoveOver:
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

PokemonLeague_ChampionsRoom_Movement_MaryEnter:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	delay_2
	walk_in_place_fast_down
	step_end

PokemonLeague_ChampionsRoom_Movement_MaryMoveOver:
	walk_left
	face_right
	step_end

PokemonLeague_ChampionsRoom_Movement_OakEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_ChampionsRoom_Movement_MaryInterview:
	walk_fast_up
	walk_in_place_fast_right
	step_end

PokemonLeague_ChampionsRoom_Movement_LanceAnxious:
	face_up
	delay_16
	delay_16
	face_down
	delay_16
	delay_16
	face_left
	step_end

PokemonLeague_ChampionsRoom_Movement_LanceLeave:
	walk_up
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_ChampionsRoom_Movement_PlayerLeave:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_ChampionsRoom_Movement_MaryLeft:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PokemonLeague_ChampionsRoom_Text_RematchBattleIntro:
    .string "LANCE: Welcome back!\p"
    .string "You've proven yourself in JOHTO,\p"
    .string "acquiring all 8 badges and even\n"
    .string "besting me once.\p"
    .string "But now, you're in the big\n"
    .string "leagues.\p"
    .string "The KANTO LEAGUE!\p"
    .string "A region with its own trials and\n"
    .string "champions.\p"
    .string "Here, I am the final challenge,\n"
    .string "with a team stronger than ever\l"
    .string "before.\p"
    .string "This is the true test,\p"
    .string "a battle to determine the\n"
    .string "CHAMPION of KANTO.\p"
    .string "Are you ready to rise to this new\n"
    .string "challenge?\p"
    .string "To prove yourself once more?\p"
    .string "Show me the strength that\n"
    .string "conquered JOHTO, CHAMPION.$"

PokemonLeague_ChampionsRoom_Text_BattleIntro:
    .string "LANCE: I've been waiting for you.\p"
    .string "{PLAYER}!\p"
    .string "I knew that you, with your skills,\n"
    .string "would eventually reach me here.\p"
    .string "There's no need for words now.\p"
    .string "We will battle to determine who is\n"
    .string "the stronger of the two of us.\p"
    .string "As the most powerful trainer and as\n"
    .string "the POKéMON LEAGUE CHAMPION…\p"
    .string "I, LANCE the dragon master, accept\n"
    .string "your challenge!$"

PokemonLeague_ChampionsRoom_Text_BattleWin:
    .string "…It's over.\p"
    .string "But it's an odd feeling.\p"
    .string "I'm not angry that I lost. In fact,\n"
    .string "I feel happy.\p"
    .string "Happy that I witnessed the rise\n"
    .string "of a great new CHAMPION!$"

PokemonLeague_ChampionsRoom_Text_BattleAfter:
    .string "…Whew.\p"
    .string "You have become truly powerful,\n"
    .string "{PLAYER}.\p"
    .string "Your POKéMON have responded to your\n"
    .string "strong and upstanding nature.\p"
    .string "As a trainer, you will continue to\n"
    .string "grow strong with your POKéMON.$"

PokemonLeague_ChampionsRoom_Text_MaryOhNoOak:
    .string "MARY: Oh, no! It's all over!\p"
    .string "PROF.OAK, if you weren't so slow…$"

PokemonLeague_ChampionsRoom_Text_OakCongratulations:
    .string "PROF.OAK: Ah, {PLAYER}!\p"
    .string "It's been a long while.\p"
    .string "You certainly look more impressive.\p"
    .string "Your conquest of the JOHTO LEAGUE\n"
    .string "is just fantastic!\p"
    .string "Your dedication, trust and love for\n"
    .string "your POKéMON made this happen.\p"
    .string "Your POKéMON were outstanding too.\p"
    .string "Because they believed in you as a\n"
    .string "trainer, they persevered.\p"
    .string "Congratulations, {PLAYER}!$"

PokemonLeague_ChampionsRoom_Text_RematchOakCongratulations:
    .string "PROF.OAK: Ah, {PLAYER}!\p"
    .string "I've been following your progress\n"
    .string "since PROF.ELM sent you on your\l"
    .string "way.\p"
    .string "You've certainly become more\n"
    .string "impressive.\p"
    .string "Conquering both the JOHTO and now\n"
    .string "the KANTO LEAGUE is no small feat.\p"
    .string "You've truly outdone yourself!\p"
    .string "It's clear that your POKéMON trust\n"
    .string "you immensely,\p"
    .string "and that trust has been the\n"
    .string "foundation of your success.\p"
    .string "But remember, a trainer's journey\n"
    .string "is never truly over.\p"
    .string "Congratulations on your victory,\n"
    .string "{PLAYER}!$"

PokemonLeague_ChampionsRoom_Text_MaryInterview:
    .string "MARY: Let's interview the brand new\n"
    .string "JOHTO CHAMPION!$"

PokemonLeague_ChampionsRoom_Text_RematchMaryInterview:
    .string "MARY: Let's interview the brand new\n"
    .string "KANTO CHAMPION!$"

PokemonLeague_ChampionsRoom_Text_Noisy:
    .string "LANCE: This is getting to be a bit\n"
    .string "too noisy…\p"
    .string "{PLAYER}, could you come with me?$"

PokemonLeague_ChampionsRoom_Text_MaryNoInterview:
    .string "MARY: Oh, wait! We haven't done\n"
    .string "the interview!$"

PokemonLeague_ChampionsRoom_Text_RematchMaryNoInterview:
    .string "MARY: Come on! You can't blow off\n"
    .string "the interview AGAIN!$"

@ ---- Champion rotation (HnS Extended Legacy) ----
@ VAR_RESULT after ChampionRotation_Select: 0 = Lance, 1 = the partner, 2 = BLUE, 3 = the other GOLD/SILVER hero
@ (GOLD for a female player, KRIS for a male player). VAR_TEMP_1 remembers the champion of this visit.
PokemonLeague_ChampionsRoom_OnTransition::
	call ChampionRotation_Select
	goto_if_eq VAR_RESULT, 1, ChampionRotation_GfxPartner
	goto_if_eq VAR_RESULT, 2, ChampionRotation_GfxBlue
	goto_if_eq VAR_RESULT, 3, ChampionRotation_GfxHero
	goto_if_eq VAR_RESULT, 4, ChampionRotation_GfxGreen
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_LANCE_HNS
	end

ChampionRotation_GfxGreen::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_LEAF
	end

ChampionRotation_GfxBlue::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BLUE_HNS
	end

ChampionRotation_GfxHero::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, ChampionRotation_GfxKris
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_GOLD_NORMAL_HNS
	end

ChampionRotation_GfxKris::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_KRIS_NORMAL_HNS
	end

ChampionRotation_GfxPartner::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, ChampionRotation_GfxMay
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BRENDAN_NORMAL
	end

ChampionRotation_GfxMay::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_MAY_NORMAL
	end

@ Rotation state: BIT0 + 2*BIT1 + 4*BIT2. 0 Lance, 1 partner, 2 BLUE, 3 GREEN, 4 the other hero (VAR_RESULT 0, 1, 2, 4, 3).
ChampionRotation_Select::
	goto_if_unset FLAG_IS_CHAMPION, ChampionRotation_SelectLance
	goto_if_unset FLAG_IS_KANTO_CHAMPION, ChampionRotation_SelectPartner
	goto_if_set FLAG_CHAMPION_ROTATION_BIT2, ChampionRotation_SelectHero
	goto_if_set FLAG_CHAMPION_ROTATION_BIT1, ChampionRotation_SelectUpper
	goto_if_set FLAG_CHAMPION_ROTATION_BIT0, ChampionRotation_SelectPartner
ChampionRotation_SelectLance::
	setvar VAR_RESULT, 0
	return

ChampionRotation_SelectPartner::
	setvar VAR_RESULT, 1
	return

ChampionRotation_SelectUpper::
	goto_if_set FLAG_CHAMPION_ROTATION_BIT0, ChampionRotation_SelectGreen
	setvar VAR_RESULT, 2
	return

ChampionRotation_SelectGreen::
	setvar VAR_RESULT, 4
	return

ChampionRotation_SelectHero::
	setvar VAR_RESULT, 3
	return

@ Advances only once the KANTO LEAGUE has been won.
ChampionRotation_Advance::
	goto_if_unset FLAG_IS_KANTO_CHAMPION, ChampionRotation_AdvanceDone
	goto_if_set FLAG_CHAMPION_ROTATION_BIT2, ChampionRotation_AdvanceFrom4
	goto_if_set FLAG_CHAMPION_ROTATION_BIT1, ChampionRotation_AdvanceFromUpper
	goto_if_set FLAG_CHAMPION_ROTATION_BIT0, ChampionRotation_AdvanceFrom1
	setflag FLAG_CHAMPION_ROTATION_BIT0
	return

ChampionRotation_AdvanceFrom1::
	clearflag FLAG_CHAMPION_ROTATION_BIT0
	setflag FLAG_CHAMPION_ROTATION_BIT1
	return

ChampionRotation_AdvanceFromUpper::
	goto_if_set FLAG_CHAMPION_ROTATION_BIT0, ChampionRotation_AdvanceFrom3
	setflag FLAG_CHAMPION_ROTATION_BIT0
	return

ChampionRotation_AdvanceFrom3::
	clearflag FLAG_CHAMPION_ROTATION_BIT0
	clearflag FLAG_CHAMPION_ROTATION_BIT1
	setflag FLAG_CHAMPION_ROTATION_BIT2
	return

ChampionRotation_AdvanceFrom4::
	clearflag FLAG_CHAMPION_ROTATION_BIT2
ChampionRotation_AdvanceDone::
	return

ChampionRotation_Blue::
	setvar VAR_TEMP_1, 2
	msgbox ChampionRotation_Text_BlueIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call EliteTier_BLUE
	trainerbattle_no_intro TRAINER_BLUE_2_HNS, ChampionRotation_Text_BlueWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_Green::
	setvar VAR_TEMP_1, 4
	msgbox ChampionRotation_Text_GreenIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call EliteTier_GREEN
	trainerbattle_no_intro TRAINER_CHAMPION_GREEN, ChampionRotation_Text_GreenWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_Partner::
	setvar VAR_TEMP_1, 1
	call PartnerJohto_BufferStarter
	goto_if_unset FLAG_IS_KANTO_CHAMPION, ChampionRotation_PartnerFirstIntro
	msgbox ChampionRotation_Text_PartnerRematchIntro, MSGBOX_DEFAULT
	goto ChampionRotation_PartnerBattle

ChampionRotation_PartnerFirstIntro::
	msgbox ChampionRotation_Text_PartnerFirstIntro, MSGBOX_DEFAULT
	goto ChampionRotation_PartnerBattle

@ The partner's starter matches the player's JOHTO starter's type: Cyndaquil -> Torchic, Totodile -> Mudkip,
@ Chikorita -> Treecko. Their champion ace is that starter's final evolution.
ChampionRotation_PartnerBattle::
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, ChampionRotation_PartnerMay
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, ChampionRotation_PartnerBrendanFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, ChampionRotation_PartnerBrendanWater
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_BRENDAN_GRASS, ChampionRotation_Text_PartnerWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_PartnerBrendanFire::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_BRENDAN_FIRE, ChampionRotation_Text_PartnerWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_PartnerBrendanWater::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_BRENDAN_WATER, ChampionRotation_Text_PartnerWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_PartnerMay::
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, ChampionRotation_PartnerMayFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, ChampionRotation_PartnerMayWater
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_MAY_GRASS, ChampionRotation_Text_PartnerWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_PartnerMayFire::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_MAY_FIRE, ChampionRotation_Text_PartnerWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_PartnerMayWater::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_MAY_WATER, ChampionRotation_Text_PartnerWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

@ The other GOLD/SILVER hero. Their ace is the next JOHTO starter in the cycle after the player's own:
@ Chikorita -> Typhlosion, Cyndaquil -> Feraligatr, Totodile -> Meganium.
ChampionRotation_BufferHeroName::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, ChampionRotation_BufferKris
	bufferstring STR_VAR_2, ChampionRotation_Text_NameGold
	return

ChampionRotation_BufferKris::
	bufferstring STR_VAR_2, ChampionRotation_Text_NameKris
	return

ChampionRotation_Hero::
	setvar VAR_TEMP_1, 3
	call ChampionRotation_BufferHeroName
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, ChampionRotation_HeroFeraligatr
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, ChampionRotation_HeroMeganium
	bufferspeciesname STR_VAR_1, SPECIES_TYPHLOSION
	msgbox ChampionRotation_Text_HeroIntro, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, ChampionRotation_HeroKrisTyphlosion
	call EliteTier_HERO
	trainerbattle_no_intro TRAINER_CHAMPION_GOLD_TYPHLOSION, ChampionRotation_Text_HeroWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_HeroKrisTyphlosion::
	call EliteTier_HERO
	trainerbattle_no_intro TRAINER_CHAMPION_KRIS_TYPHLOSION, ChampionRotation_Text_HeroWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_HeroFeraligatr::
	bufferspeciesname STR_VAR_1, SPECIES_FERALIGATR
	msgbox ChampionRotation_Text_HeroIntro, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, ChampionRotation_HeroKrisFeraligatr
	call EliteTier_HERO
	trainerbattle_no_intro TRAINER_CHAMPION_GOLD_FERALIGATR, ChampionRotation_Text_HeroWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_HeroKrisFeraligatr::
	call EliteTier_HERO
	trainerbattle_no_intro TRAINER_CHAMPION_KRIS_FERALIGATR, ChampionRotation_Text_HeroWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_HeroMeganium::
	bufferspeciesname STR_VAR_1, SPECIES_MEGANIUM
	msgbox ChampionRotation_Text_HeroIntro, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, ChampionRotation_HeroKrisMeganium
	call EliteTier_HERO
	trainerbattle_no_intro TRAINER_CHAMPION_GOLD_MEGANIUM, ChampionRotation_Text_HeroWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_HeroKrisMeganium::
	call EliteTier_HERO
	trainerbattle_no_intro TRAINER_CHAMPION_KRIS_MEGANIUM, ChampionRotation_Text_HeroWin
	goto PokemonLeague_WillsRoom_EventScript_LanceOnDefeatKanto

ChampionRotation_AfterText::
	goto_if_eq VAR_TEMP_1, 1, ChampionRotation_AfterPartner
	goto_if_eq VAR_TEMP_1, 2, ChampionRotation_AfterBlue
	goto_if_eq VAR_TEMP_1, 3, ChampionRotation_AfterHero
	goto_if_eq VAR_TEMP_1, 4, ChampionRotation_AfterGreen
	msgbox PokemonLeague_ChampionsRoom_Text_BattleAfter, MSGBOX_DEFAULT
	return

ChampionRotation_AfterGreen::
	msgbox ChampionRotation_Text_GreenAfter, MSGBOX_DEFAULT
	return

ChampionRotation_NoisyGreen::
	msgbox ChampionRotation_Text_GreenNoisy, MSGBOX_DEFAULT
	return

ChampionRotation_AfterBlue::
	msgbox ChampionRotation_Text_BlueAfter, MSGBOX_DEFAULT
	return

ChampionRotation_AfterHero::
	call ChampionRotation_BufferHeroName
	msgbox ChampionRotation_Text_HeroAfter, MSGBOX_DEFAULT
	return

ChampionRotation_AfterPartner::
	goto_if_unset FLAG_IS_KANTO_CHAMPION, ChampionRotation_AfterPartnerFirst
	msgbox ChampionRotation_Text_PartnerAfterRematch, MSGBOX_DEFAULT
	return

ChampionRotation_AfterPartnerFirst::
	msgbox ChampionRotation_Text_PartnerAfterFirst, MSGBOX_DEFAULT
	return

ChampionRotation_NoisyText::
	goto_if_eq VAR_TEMP_1, 1, ChampionRotation_NoisyPartner
	goto_if_eq VAR_TEMP_1, 2, ChampionRotation_NoisyBlue
	goto_if_eq VAR_TEMP_1, 3, ChampionRotation_NoisyHero
	goto_if_eq VAR_TEMP_1, 4, ChampionRotation_NoisyGreen
	msgbox PokemonLeague_ChampionsRoom_Text_Noisy, MSGBOX_DEFAULT
	return

ChampionRotation_NoisyBlue::
	msgbox ChampionRotation_Text_BlueNoisy, MSGBOX_DEFAULT
	return

ChampionRotation_NoisyHero::
	call ChampionRotation_BufferHeroName
	msgbox ChampionRotation_Text_HeroNoisy, MSGBOX_DEFAULT
	return

ChampionRotation_NoisyPartner::
	msgbox ChampionRotation_Text_PartnerNoisy, MSGBOX_DEFAULT
	return

ChampionRotation_Text_NameGold:
	.string "ETHAN$"

ChampionRotation_Text_NameKris:
	.string "LYRA$"

ChampionRotation_Text_BlueIntro:
	.string "BLUE: Heh. Took you long enough to\n"
	.string "get here, {PLAYER}.\p"
	.string "I got tired of losing to you in the\n"
	.string "gym, so I climbed the ranks to meet\l"
	.string "you in this room.\p"
	.string "No more excuses. This time I'm the\n"
	.string "one standing in your way!$"

ChampionRotation_Text_BlueWin:
	.string "BLUE: …Tch. Beaten, again.\p"
	.string "Fine. You win. Don't let it go to\n"
	.string "your head.$"

ChampionRotation_Text_BlueAfter:
	.string "BLUE: You know, {PLAYER}, I'm kind of\n"
	.string "glad it's you who keeps beating me.\p"
	.string "Go on. The HALL OF FAME's waiting.\n"
	.string "Don't make me wait for the next one.$"

ChampionRotation_Text_BlueNoisy:
	.string "BLUE: Man, it's loud in here.\p"
	.string "{PLAYER}, let's get out of the\n"
	.string "spotlight.$"

ChampionRotation_Text_GreenIntro:
	.string "GREEN: Hey, {PLAYER}! Surprised to see\n"
	.string "me in the big chair?\p"
	.string "I used to be the girl who stole\n"
	.string "starters and sold fake items. Funny,\l"
	.string "right?\p"
	.string "Somebody trusted me anyway. I'm still\n"
	.string "trying to be worth it.\p"
	.string "RED and BLUE make the rest of us look\n"
	.string "good. Let me show you what my team\l"
	.string "and I have been up to!$"

ChampionRotation_Text_GreenWin:
	.string "GREEN: Ha! That was great, {PLAYER}.\n"
	.string "Really great.\p"
	.string "You're the kind of trainer I wish I'd\n"
	.string "met a lot earlier.$"

ChampionRotation_Text_GreenAfter:
	.string "GREEN: I never thought I'd enjoy\n"
	.string "losing this much.\p"
	.string "You know, there's a trainer I look\n"
	.string "after, back in JOHTO. He'd say he\l"
	.string "doesn't need anyone. He's wrong.\p"
	.string "If you see SILVER, tell him I said\n"
	.string "hi. And that I'm proud of him.\p"
	.string "Go on. The HALL OF FAME's waiting.$"

ChampionRotation_Text_GreenNoisy:
	.string "GREEN: Whoa, that's loud!\p"
	.string "Come on, {PLAYER}. Let's get out of the\n"
	.string "spotlight before my ears give out.$"

ChampionRotation_Text_HeroIntro:
	.string "{STR_VAR_2}: {PLAYER}! I wondered when\n"
	.string "we'd meet in here.\p"
	.string "I've been right behind you since\n"
	.string "NEW BARK TOWN, remember? PROF. ELM\l"
	.string "gave me one of the POKéMON you\l"
	.string "left behind, and my {STR_VAR_1} and I\l"
	.string "have trained for this seat ever\l"
	.string "since.\p"
	.string "Let's see who's the better trainer!$"

ChampionRotation_Text_HeroWin:
	.string "{STR_VAR_2}: Wow. You really are the\n"
	.string "best.\p"
	.string "I can't wait for the next one!$"

ChampionRotation_Text_HeroAfter:
	.string "{STR_VAR_2}: Thanks, {PLAYER}. That was\n"
	.string "the best battle I've ever had.\p"
	.string "Go on. The HALL OF FAME's waiting.$"

ChampionRotation_Text_HeroNoisy:
	.string "{STR_VAR_2}: It's so loud in here!\p"
	.string "Come on, {PLAYER}, let's go.$"

ChampionRotation_Text_StevenIntro:
	.string "STEVEN: Welcome to the champion's\n"
	.string "chair, {PLAYER}.\p"
	.string "They say a CHAMPION is never done\n"
	.string "training. I traveled all the way from\l"
	.string "HOENN to see if that is true of you.\p"
	.string "Show me the bond you share with your\n"
	.string "POKéMON. I will not hold back!$"

ChampionRotation_Text_StevenWin:
	.string "STEVEN: Magnificent.\p"
	.string "You and your POKéMON move as one.\n"
	.string "I am glad I came.$"

ChampionRotation_Text_StevenAfter:
	.string "STEVEN: …A fine battle, {PLAYER}.\p"
	.string "A bond like yours is rarer than any\n"
	.string "stone I have ever found.\p"
	.string "Hold on to it. The HALL OF FAME\n"
	.string "awaits.$"

ChampionRotation_Text_StevenNoisy:
	.string "STEVEN: It is rather loud in here.\p"
	.string "{PLAYER}, would you walk with me?$"

ChampionRotation_Text_PartnerFirstIntro:
	.string "{PARTNER}: Hi, {PLAYER}. Surprised?\p"
	.string "I said I'd be competing too, didn't\n"
	.string "I? While you were climbing the JOHTO\l"
	.string "LEAGUE, I was climbing the KANTO one.\p"
	.string "I'm the CHAMPION now. My {STR_VAR_1} and\n"
	.string "I have waited a long time to stand\l"
	.string "across from you.\p"
	.string "You mean far too much to me for me\n"
	.string "to hold back. Ready, {PLAYER}?$"

ChampionRotation_Text_PartnerWin:
	.string "{PARTNER}: …Ha. Of course.\p"
	.string "You really are the best I know.$"

ChampionRotation_Text_PartnerAfterFirst:
	.string "{PARTNER}: I'm not sad. I'm proud.\p"
	.string "The title should belong to the person\n"
	.string "who earned it by being exactly who\l"
	.string "they are.\p"
	.string "That's you. Go. The HALL OF FAME is\n"
	.string "waiting. I'll cheer from the front\l"
	.string "row.$"

ChampionRotation_Text_PartnerRematchIntro:
	.string "{PARTNER}: CHAMPION to CHAMPION this\n"
	.string "time, {PLAYER}.\p"
	.string "My {STR_VAR_1} has been training for\n"
	.string "this. No holding back!$"

ChampionRotation_Text_PartnerAfterRematch:
	.string "{PARTNER}: Every rematch, you get\n"
	.string "stronger. I love watching it.\p"
	.string "Go on. I'll see you at home.$"

ChampionRotation_Text_PartnerNoisy:
	.string "{PARTNER}: It's getting loud in here.\p"
	.string "Come with me?$"

@ ---- The champion reacts when PROF. OAK walks in (VAR_TEMP_1 = champion of this visit) ----
ChampionRotation_OakReaction::
	goto_if_eq VAR_TEMP_1, 1, ChampionRotation_OakPartner
	goto_if_eq VAR_TEMP_1, 2, ChampionRotation_OakBlue
	goto_if_eq VAR_TEMP_1, 3, ChampionRotation_OakHero
	goto_if_eq VAR_TEMP_1, 4, ChampionRotation_OakGreen
	msgbox ChampionRotation_Text_OakLance, MSGBOX_DEFAULT
	return

ChampionRotation_OakPartner::
	msgbox ChampionRotation_Text_OakPartner, MSGBOX_DEFAULT
	return

ChampionRotation_OakBlue::
	msgbox ChampionRotation_Text_OakBlue, MSGBOX_DEFAULT
	return

ChampionRotation_OakGreen::
	msgbox ChampionRotation_Text_OakGreen, MSGBOX_DEFAULT
	return

@ The other hero is standing right in front of OAK: they greet him and gush about the starter they will look after
@ at his lab (they take over the starter reserve later). The starter named is random.
ChampionRotation_OakHero::
	call ChampionRotation_BufferHeroName
	random 9
	goto_if_eq VAR_RESULT, 0, ChampionRotation_OakHeroStarter0
	goto_if_eq VAR_RESULT, 1, ChampionRotation_OakHeroStarter1
	goto_if_eq VAR_RESULT, 2, ChampionRotation_OakHeroStarter2
	goto_if_eq VAR_RESULT, 3, ChampionRotation_OakHeroStarter3
	goto_if_eq VAR_RESULT, 4, ChampionRotation_OakHeroStarter4
	goto_if_eq VAR_RESULT, 5, ChampionRotation_OakHeroStarter5
	goto_if_eq VAR_RESULT, 6, ChampionRotation_OakHeroStarter6
	goto_if_eq VAR_RESULT, 7, ChampionRotation_OakHeroStarter7
	goto_if_eq VAR_RESULT, 8, ChampionRotation_OakHeroStarter8
	goto ChampionRotation_OakHeroStarter0

ChampionRotation_OakHeroStarter0::
	bufferspeciesname STR_VAR_3, SPECIES_BULBASAUR
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter1::
	bufferspeciesname STR_VAR_3, SPECIES_CHARMANDER
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter2::
	bufferspeciesname STR_VAR_3, SPECIES_SQUIRTLE
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter3::
	bufferspeciesname STR_VAR_3, SPECIES_CHIKORITA
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter4::
	bufferspeciesname STR_VAR_3, SPECIES_CYNDAQUIL
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter5::
	bufferspeciesname STR_VAR_3, SPECIES_TOTODILE
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter6::
	bufferspeciesname STR_VAR_3, SPECIES_TREECKO
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter7::
	bufferspeciesname STR_VAR_3, SPECIES_TORCHIC
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroStarter8::
	bufferspeciesname STR_VAR_3, SPECIES_MUDKIP
	goto ChampionRotation_OakHeroSay

ChampionRotation_OakHeroSay::
	msgbox ChampionRotation_Text_OakHero, MSGBOX_DEFAULT
	return

ChampionRotation_Text_OakLance:
	.string "LANCE: PROF. OAK. It is an honor to\n"
	.string "have you in this room.\p"
	.string "PROF.OAK: The honor is mine, LANCE.\n"
	.string "I only wish I had a trainer like this\l"
	.string "in my own lab!$"

ChampionRotation_Text_OakPartner:
	.string "{PARTNER}: PROF. OAK! My dad talks about\n"
	.string "you at every dinner. He is going to\l"
	.string "be so jealous that I met you!\p"
	.string "PROF.OAK: Ha ha! Give PROF. BIRCH my\n"
	.string "regards. He raised a fine trainer.$"

ChampionRotation_Text_OakBlue:
	.string "BLUE: Gramps?! You came all this way\n"
	.string "just to watch me lose?\p"
	.string "PROF.OAK: I came for {PLAYER}, not for\n"
	.string "you. But you did put up a decent\l"
	.string "fight, BLUE.\p"
	.string "BLUE: …Thanks. I think.$"

ChampionRotation_Text_OakGreen:
	.string "GREEN: PROF. OAK… you came.\p"
	.string "PROF.OAK: Of course, GREEN. I would not\n"
	.string "miss this. Not after the road you\l"
	.string "walked to get here.\p"
	.string "GREEN: Don't make me cry in front of\n"
	.string "the cameras, PROF. OAK.$"

ChampionRotation_Text_OakHero:
	.string "{STR_VAR_2}: PROF. OAK! Hi! It's me!\p"
	.string "I'm almost done here. Then I'm all\n"
	.string "yours. I can't wait to get to your\l"
	.string "lab and start caring for the\l"
	.string "{STR_VAR_3}!\p"
	.string "PROF.OAK: Ha ha! Patience, young one.\n"
	.string "The starters will be waiting when\l"
	.string "you are ready.$"
