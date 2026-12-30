EverGrandeCity_ChampionsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_ChampionsRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_ChampionsRoom_OnFrame
	.byte 0

EverGrandeCity_ChampionsRoom_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	call HoennChampion_Select
	goto_if_eq VAR_RESULT, 1, HoennChampion_GfxSteven
	goto_if_eq VAR_RESULT, 2, HoennChampion_GfxPartner
	goto_if_eq VAR_RESULT, 3, HoennChampion_GfxExRival
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_WALLACE
	end

EverGrandeCity_ChampionsRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_ChampionsRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp4
	waitmovement 0
	delay 40
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace
	waitmovement 0
	setvar VAR_TEMP_1, 1
	goto EverGrandeCity_ChampionsRoom_EventScript_Wallace
	releaseall
	end

EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_EventScript_Wallace::
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	call HoennChampion_Select
	goto_if_eq VAR_RESULT, 1, HoennChampion_Steven
	goto_if_eq VAR_RESULT, 2, HoennChampion_Partner
	goto_if_eq VAR_RESULT, 3, HoennChampion_ExRival
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	call EliteTier_WALLACE
	trainerbattle_no_intro TRAINER_WALLACE, EverGrandeCity_ChampionsRoom_Text_Defeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

EverGrandeCity_ChampionsRoom_EventScript_Defeated::
	call HoennChampion_Advance
	call LeagueGrind_Hoenn
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	checkplayergender
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic
	addobject LOCALID_CHAMPIONS_ROOM_RIVAL
	call EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_MayAdvice
	goto_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice
	end

EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_MayAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF::
	closemessage
	addobject LOCALID_CHAMPIONS_ROOM_BIRCH
	applymovement LOCALID_CHAMPIONS_ROOM_BIRCH, EverGrandeCity_ChampionsRoom_Movement_BirchArrives
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex, MSGBOX_DEFAULT
	call ProfBirch_EventScript_RatePokedex
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchCongratulations, MSGBOX_DEFAULT
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
	applymovement LOCALID_CHAMPIONS_ROOM_BIRCH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalFollows
	waitmovement 0
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside, MSGBOX_DEFAULT
	checkplayergender
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExit
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer::
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth::
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth
	waitmovement 0
	return

EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_PlayerExit:
	walk_up
	delay_16
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_in_place_faster_right
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth:
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_up
	delay_8
	walk_in_place_faster_right
	delay_16
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalFollows:
	walk_right
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart:
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExit:
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_BirchArrives:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_in_place_faster_left
	step_end

EverGrandeCity_ChampionsRoom_Text_IntroSpeech:
	.string "WALLACE: Welcome, {PLAYER}{KUN}.\p"
	.string "That incident in SOOTOPOLIS CITY…\n"
	.string "That was superb work, putting an end\l"
	.string "to that crisis all by yourself.\p"
	.string "Oops!\p"
	.string "It wouldn't be fair to say that you\n"
	.string "alone ended the crisis.\p"
	.string "You overcame that difficult situation\n"
	.string "by working as one with your POKéMON.\p"
	.string "We TRAINERS raise POKéMON by giving\n"
	.string "them items and by teaching them new\l"
	.string "techniques for battle.\p"
	.string "But we ourselves also learn many\n"
	.string "things from POKéMON.\p"
	.string "And this is where your achievements\n"
	.string "are put to the test against what\l"
	.string "others like you have achieved.\p"
	.string "Now!\p"
	.string "Who can most elegantly dance with\n"
	.string "their POKéMON in HOENN?\p"
	.string "Show me right here and now!$"

EverGrandeCity_ChampionsRoom_Text_Defeat:
	.string "I, the CHAMPION, fall in defeat…\p"
	.string "That was wonderful work.\n"
	.string "You were elegant, infuriatingly so.\l"
	.string "And yet it was utterly glorious!\p"
	.string "Kudos to you, {PLAYER}{KUN}!\p"
	.string "You are a truly noble POKéMON\n"
	.string "TRAINER!$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech:
	.string "WALLACE: The POKéMON you sent into\n"
	.string "battle…\p"
	.string "At times they danced like a spring\n"
	.string "breeze, and at times they struck\l"
	.string "like lightning.\p"
	.string "It was with light, yet surefooted,\n"
	.string "elegance that you led your POKéMON.\p"
	.string "Even I felt bedazzled by your\n"
	.string "masterful performance!\p"
	.string "You now stand at the glorious peak\n"
	.string "of the POKéMON LEAGUE.\p"
	.string "I now proclaim you to be the new\n"
	.string "HOENN region…$"

EverGrandeCity_ChampionsRoom_Text_MayAdvice:
	.string "MAY: {PLAYER}{KUN}!\p"
	.string "Here's some advice before you challenge\n"
	.string "the CHAMPION…$"

EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver:
	.string "MAY: Huh?\n"
	.string "What, what, what?\p"
	.string "{PLAYER}{KUN}…\n"
	.string "Could it be that…\l"
	.string "It's already over?$"

EverGrandeCity_ChampionsRoom_Text_BrendanAdvice:
	.string "BRENDAN: {PLAYER}!\p"
	.string "How would you like some advice before\n"
	.string "you challenge the CHAMPION?…$"

EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon:
	.string "BRENDAN: {PLAYER}…\p"
	.string "Are you trying to tell me…\n"
	.string "You've beaten the CHAMPION?$"

EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex:
	.string "PROF. BIRCH: See?\n"
	.string "What did I tell you, {EXRIVAL}?\p"
	.string "Didn't I tell you that you don't need\n"
	.string "to worry about {PLAYER}{KUN}?\p"
	.string "… … … … … … … …\n"
	.string "{PLAYER}{KUN}, you've finally done it.\p"
	.string "When I heard that you defeated your\n"
	.string "own father at the PETALBURG GYM,\l"
	.string "I thought perhaps you had a chance…\p"
	.string "But to think you've actually become\n"
	.string "the CHAMPION!\p"
	.string "Ah, yes!\p"
	.string "What became of your POKéDEX?\n"
	.string "Here, let me see.$"

EverGrandeCity_ChampionsRoom_Text_BirchCongratulations:
	.string "PROF. BIRCH: Anyways,\n"
	.string "congratulations!\p"
	.string "Now, go proudly into the final room!$"

EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe:
	.string "WALLACE: {PLAYER}{KUN}…\p"
	.string "No, let me rephrase that properly.\p"
	.string "The new CHAMPION!\p"
	.string "Come with me.$"

EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside:
	.string "WALLACE: I'm sorry, but…\p"
	.string "From here on, only those TRAINERS who\n"
	.string "have become CHAMPIONS may enter.\p"
	.string "You'll have to wait outside with\n"
	.string "PROF. BIRCH.$"

EverGrandeCity_ChampionsRoom_Text_MayCongratulations:
	.string "MAY: Groan…\p"
	.string "… … … … … … … …\n"
	.string "… … … … … … … …\p"
	.string "I'm just joking! That's okay!\n"
	.string "That's the rule!\p"
	.string "{PLAYER}{KUN}!\n"
	.string "Honestly, congratulations!$"

EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations:
	.string "BRENDAN: Whaaaat?! … … … … …\n"
	.string "… … … … … … … …\p"
	.string "It can't be helped if that's the rule.\p"
	.string "{PLAYER}, way to go!\n"
	.string "Congratulations!$"

@ ---- HOENN champion rotation (HnS Extended Legacy) ----
@ The first run is always WALLACE. After that the champion rotates: WALLACE -> STEVEN -> the partner -> the HOENN rival.
HoennChampion_Select::
	goto_if_unset FLAG_IS_HOENN_CHAMPION, HoennChampion_SelectWallace
	goto_if_set FLAG_HOENN_CHAMPION_ROTATION_BIT1, HoennChampion_SelectUpper
	goto_if_set FLAG_HOENN_CHAMPION_ROTATION_BIT0, HoennChampion_SelectSteven
HoennChampion_SelectWallace::
	setvar VAR_RESULT, 0
	return

HoennChampion_SelectSteven::
	setvar VAR_RESULT, 1
	return

HoennChampion_SelectUpper::
	goto_if_set FLAG_HOENN_CHAMPION_ROTATION_BIT0, HoennChampion_SelectExRival
	setvar VAR_RESULT, 2
	return

HoennChampion_SelectExRival::
	setvar VAR_RESULT, 3
	return

HoennChampion_Advance::
	goto_if_set FLAG_HOENN_CHAMPION_ROTATION_BIT1, HoennChampion_AdvanceUpper
	goto_if_set FLAG_HOENN_CHAMPION_ROTATION_BIT0, HoennChampion_AdvanceFrom1
	setflag FLAG_HOENN_CHAMPION_ROTATION_BIT0
	return

HoennChampion_AdvanceFrom1::
	clearflag FLAG_HOENN_CHAMPION_ROTATION_BIT0
	setflag FLAG_HOENN_CHAMPION_ROTATION_BIT1
	return

HoennChampion_AdvanceUpper::
	goto_if_set FLAG_HOENN_CHAMPION_ROTATION_BIT0, HoennChampion_AdvanceFrom3
	setflag FLAG_HOENN_CHAMPION_ROTATION_BIT0
	return

HoennChampion_AdvanceFrom3::
	clearflag FLAG_HOENN_CHAMPION_ROTATION_BIT0
	clearflag FLAG_HOENN_CHAMPION_ROTATION_BIT1
	return

HoennChampion_GfxSteven::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_STEVEN_HNS
	end

HoennChampion_GfxPartner::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, HoennChampion_GfxMay
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BRENDAN_NORMAL
	end

HoennChampion_GfxMay::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_MAY_NORMAL
	end

@ The rival is the other HOENN hero, the same gender as the player.
HoennChampion_GfxExRival::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, HoennChampion_GfxBrendan
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_MAY_NORMAL
	end

HoennChampion_GfxBrendan::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_BRENDAN_NORMAL
	end

HoennChampion_Steven::
	setvar VAR_TEMP_2, 1
	msgbox HoennChampion_Text_StevenIntro, MSGBOX_DEFAULT
	call EliteTier_STEVEN
	trainerbattle_no_intro TRAINER_STEVEN_HNS, HoennChampion_Text_StevenWin
	goto HoennChampion_RotationDefeated

HoennChampion_ExRival::
	setvar VAR_TEMP_2, 3
	msgbox HoennChampion_Text_ExRivalIntro, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, HoennChampion_ExRivalMay
	call EliteTier_EXRIVAL
	trainerbattle_no_intro TRAINER_EX_RIVAL_BRENDAN, HoennChampion_Text_ExRivalWin
	goto HoennChampion_RotationDefeated

HoennChampion_ExRivalMay::
	call EliteTier_EXRIVAL
	trainerbattle_no_intro TRAINER_EX_RIVAL_MAY, HoennChampion_Text_ExRivalWin
	goto HoennChampion_RotationDefeated

HoennChampion_Partner::
	setvar VAR_TEMP_2, 2
	call PartnerJohto_BufferStarter
	msgbox HoennChampion_Text_PartnerIntro, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, HoennChampion_PartnerMay
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, HoennChampion_PartnerBrendanFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, HoennChampion_PartnerBrendanWater
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_BRENDAN_GRASS, HoennChampion_Text_PartnerWin
	goto HoennChampion_RotationDefeated

HoennChampion_PartnerBrendanFire::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_BRENDAN_FIRE, HoennChampion_Text_PartnerWin
	goto HoennChampion_RotationDefeated

HoennChampion_PartnerBrendanWater::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_BRENDAN_WATER, HoennChampion_Text_PartnerWin
	goto HoennChampion_RotationDefeated

HoennChampion_PartnerMay::
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_CYNDAQUIL, HoennChampion_PartnerMayFire
	goto_if_eq PLAYER_STARTER_SPECIES, SPECIES_TOTODILE, HoennChampion_PartnerMayWater
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_MAY_GRASS, HoennChampion_Text_PartnerWin
	goto HoennChampion_RotationDefeated

HoennChampion_PartnerMayFire::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_MAY_FIRE, HoennChampion_Text_PartnerWin
	goto HoennChampion_RotationDefeated

HoennChampion_PartnerMayWater::
	call EliteTier_PARTNER
	trainerbattle_no_intro TRAINER_PARTNER_CHAMPION_MAY_WATER, HoennChampion_Text_PartnerWin
	goto HoennChampion_RotationDefeated

@ A visiting champion has been beaten: open the door, a last word, then straight to the HALL OF FAME.
HoennChampion_RotationDefeated::
	call HoennChampion_Advance
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	goto_if_eq VAR_TEMP_2, 2, HoennChampion_AfterPartner
	goto_if_eq VAR_TEMP_2, 3, HoennChampion_AfterExRival
	msgbox HoennChampion_Text_StevenAfter, MSGBOX_DEFAULT
	goto HoennChampion_ToHallOfFame

HoennChampion_AfterPartner::
	msgbox HoennChampion_Text_PartnerAfter, MSGBOX_DEFAULT
	goto HoennChampion_ToHallOfFame

HoennChampion_AfterExRival::
	msgbox HoennChampion_Text_ExRivalAfter, MSGBOX_DEFAULT
	goto HoennChampion_ToHallOfFame

HoennChampion_ToHallOfFame::
	closemessage
	call LeagueGrind_Hoenn
	playse SE_DOOR
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

HoennChampion_Text_StevenIntro:
	.string "STEVEN: Welcome to the champion's\n"
	.string "chair, {PLAYER}.\p"
	.string "WALLACE and I take turns holding\n"
	.string "this seat, and today it is mine.\p"
	.string "I have collected stones from every\n"
	.string "corner of the world, but none as\l"
	.string "rare as a TRAINER like you.\p"
	.string "Show me your bond. I will not hold\n"
	.string "back!$"

HoennChampion_Text_StevenWin:
	.string "STEVEN: Magnificent.\p"
	.string "You and your POKéMON move as one.\n"
	.string "I am glad I took the seat today.$"

HoennChampion_Text_StevenAfter:
	.string "STEVEN: …A fine battle, {PLAYER}.\p"
	.string "A bond like yours is rarer than any\n"
	.string "stone I have ever found.\p"
	.string "The HALL OF FAME awaits.$"

HoennChampion_Text_PartnerIntro:
	.string "{PARTNER}: Surprised? The LEAGUE asked\n"
	.string "me to defend the title this season.\l"
	.string "I may have forgotten to mention it.\l"
	.string "On purpose.\p"
	.string "My {STR_VAR_1} and I trained all the\n"
	.string "way up to this chair.\p"
	.string "I'm not holding back, {PLAYER}. You\n"
	.string "wouldn't want me to.$"

HoennChampion_Text_PartnerWin:
	.string "{PARTNER}: …Ha. Of course.\p"
	.string "You really are the best I know.$"

HoennChampion_Text_PartnerAfter:
	.string "{PARTNER}: Every time I think I've\n"
	.string "caught up, you pull ahead again.\p"
	.string "Go on. I'll be right behind you.$"

HoennChampion_Text_ExRivalIntro:
	.string "{EXRIVAL}: Hey, {PLAYER}! Surprised?\p"
	.string "I told you I'd get stronger. I'm in\n"
	.string "the champion's rotation now!\p"
	.string "My team's been training harder than\n"
	.string "ever. Let's see who's better!$"

HoennChampion_Text_ExRivalWin:
	.string "{EXRIVAL}: Argh! Beaten again!\p"
	.string "…But that was fun.$"

HoennChampion_Text_ExRivalAfter:
	.string "{EXRIVAL}: Next time I'll win. I mean\n"
	.string "it!\p"
	.string "Go on, enjoy the HALL OF FAME.$"
