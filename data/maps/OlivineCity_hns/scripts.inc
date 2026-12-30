OlivineCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCity_MapScript_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OlivineCity_OnFrame
	.byte 0

OlivineCity_MapScript_OnTransition::
	special TouristOnTransition
	call PartnerJohto_UpdateOlivine
	call OlivineCity_EventScript_CheckPartnerLighthouse
	callnative SetTimeBasedEncounters
	goto_if_ge VAR_OLIVINE_CITY_STATE, 5, OlivineCity_MapScript_ClearWeather
	end

OlivineCity_MapScript_ClearWeather::
	setweather WEATHER_NONE
	end

OlivineCity_OnFrame::
	map_script_2 VAR_SAFARI_ZONE_GATE_STATE, 1, OlivineCity_EventScript_BaobaCall
	map_script_2 VAR_TRIGGER_ELM_ROCKET_CALL, 1, Mahoganytown_EventScript_RocketTrigger
	map_script_2 VAR_TEMP_2, 1, OlivineCity_EventScript_PartnerLighthouseMeet
	.2byte 0

@ After the lighthouse AMPHAROS is healed, the partner (already met at the GYM door) meets the player right outside the
@ lighthouse door. The lighthouse blocks DIG/TELEPORT and FLY does not work indoors, so the player always comes out
@ onto the tile below the door (39, 50). Any other arrival skips the scene; the partner then waits by the sea instead.
OlivineCity_EventScript_CheckPartnerLighthouse::
	goto_if_set FLAG_PARTNER_SCENE_OLIVINE_DONE, OlivineCity_EventScript_CheckPartnerLighthouseEnd
	goto_if_unset FLAG_PARTNER_MET, OlivineCity_EventScript_CheckPartnerLighthouseEnd
	goto_if_unset FLAG_AMPHAROS_HEALED, OlivineCity_EventScript_CheckPartnerLighthouseEnd
	setvar VAR_TEMP_2, 1
OlivineCity_EventScript_CheckPartnerLighthouseEnd::
	return

OlivineCity_EventScript_PartnerLighthouseMeet::
	lockall
	setvar VAR_TEMP_2, 2
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 39, OlivineCity_EventScript_PartnerLighthouseSkip
	goto_if_ne VAR_0x8005, 50, OlivineCity_EventScript_PartnerLighthouseSkip
	setspeaker PartnerJohto_Text_PlateauName
	pokenavcall PartnerJohto_Text_LighthouseCall
	waitmessage
	delay 20
	call PartnerJohto_SetGfx
	setobjectxyperm LOCALID_PARTNER_OLIVINE_GATE, 39, 52
	clearflag FLAG_HIDE_PARTNER_OLIVINE_GATE
	addobject LOCALID_PARTNER_OLIVINE_GATE
	applymovement LOCALID_PARTNER_OLIVINE_GATE, Common_Movement_WalkUp1
	waitmovement 0
	msgbox PartnerJohto_Text_OlivineThanks, MSGBOX_DEFAULT
	msgbox PartnerJohto_Text_Olivine, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_PARTNER_SCENE_OLIVINE_DONE
	setflag FLAG_HIDE_PARTNER_OLIVINE
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_PARTNER_OLIVINE_GATE
	removeobject LOCALID_PARTNER_OLIVINE_GATE
	removeobject LOCALID_PARTNER_OLIVINE
	fadescreen FADE_FROM_BLACK
	releaseall
	end

OlivineCity_EventScript_PartnerLighthouseSkip::
	releaseall
	end

OlivineCity_EventScript_BaobaCall::
	lock
	setspeaker OlivineCity_Text_BaobaName
	pokenavcall OlivineCity_Text_Baoba
	waitmessage
	delay 30
	setvar VAR_SAFARI_ZONE_GATE_STATE, 2
	release
	end

OlivineCity_Text_BaobaName:
	.string "BAOBA$"

OlivineCity_Text_Baoba:
	.string "{PLAYER}!\p"
	.string "This is WARDEN BAOBA.\p"
	.string "Sorry to have kept you waiting.\n"
	.string "We've finally opened the\l"
	.string "SAFARI ZONE!\p"
	.string "Do you know where it is?\p"
	.string "You know the GATE inside the cavern\n"
	.string "in CIANWOOD CITY?\p"
	.string "If you go through there and walk for\n"
	.string "a short while, you should soon see\l"
	.string "the SAFARI ZONE!\p"
	.string "We're a little out of the way, but\n"
	.string "please come visit!$"

OlivineCity_EventScript_CityTrigger:: @FLAGHEAP
	setflag FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE
	setflag FLAG_HIDE_OLIVINE_SILVER
	setflag FLAG_VISITED_OLIVINE_CITY
	clearflag FLAG_SAFARI_ZONE_WEST_EXPANSION
	clearflag FLAG_SAFARI_ZONE_EAST_EXPANSION
	clearflag FLAG_HIDE_BATTLEFRONTIER_ENGINEER
	clearflag FLAG_HIDE_LIGHTHOUSE_JASMINE
	clearflag FLAG_HIDE_WHIRL_ISLANDS_TENTACRUEL
	setvar VAR_GETFLY, 0
	
	setvar VAR_OLIVINE_CITY_STATE, 1

	@cianwood flags
	setvar VAR_SUICUNE_ENCOUNTERS, 1
	clearflag FLAG_HIDE_CIANWOOD_SUICUNE
	setflag FLAG_HIDE_CIANWOOD_EUSINE
	setvar VAR_CIANWOOD_CITY_STATE, 1
	end

OlivineCity_EventScript_SilverTrigger::
	lock
	clearflag FLAG_HIDE_OLIVINE_SILVER
	opendoor 11, 27
	addobject LOCALID_OLIVINE_SILVER
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	delay 20 
	closedoor 11, 27
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 28, OlivineCity_EventScript_SilverWalkToPlayer1
	call_if_eq VAR_TEMP_1, 29, OlivineCity_EventScript_SilverWalkToPlayer2
	call_if_eq VAR_TEMP_1, 30, OlivineCity_EventScript_SilverWalkToPlayer3
	msgbox OlivineCity_Text_SilverEncounter, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 28, OlivineCity_EventScript_SilverLeaveAdjust1
	call_if_eq VAR_TEMP_1, 29, OlivineCity_EventScript_SilverLeaveAdjust2
	call_if_eq VAR_TEMP_1, 30, OlivineCity_EventScript_SilverLeaveAdjust2
	applymovement LOCALID_OLIVINE_SILVER, OlivineCity_Movement_SilverLeave
	waitmovement 0
	setvar VAR_OLIVINE_CITY_STATE, 2
	setflag FLAG_HIDE_OLIVINE_SILVER
	removeobject LOCALID_OLIVINE_SILVER
	fadedefaultbgm
	call OlivineCity_EventScript_PartnerGateMeeting
	release
	end

@ The partner steps out of the GYM right after the rival leaves: they are covering the door for JASMINE, tell the player
@ about the sick AMPHAROS, and swap POKeGEAR numbers. They go back inside afterwards. (Same path the rival used.)
OlivineCity_EventScript_PartnerGateMeeting::
	goto_if_set FLAG_PARTNER_MET, OlivineCity_EventScript_PartnerGateDone
	call PartnerJohto_SetGfx
	clearflag FLAG_HIDE_PARTNER_OLIVINE_GATE
	addobject LOCALID_PARTNER_OLIVINE_GATE
	opendoor 11, 27
	delay 20
	closedoor 11, 27
	call_if_eq VAR_TEMP_1, 28, OlivineCity_EventScript_PartnerWalkToPlayer1
	call_if_eq VAR_TEMP_1, 29, OlivineCity_EventScript_PartnerWalkToPlayer2
	call_if_eq VAR_TEMP_1, 30, OlivineCity_EventScript_PartnerWalkToPlayer3
	playse SE_PIN
	applymovement LOCALID_PARTNER_OLIVINE_GATE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PartnerJohto_Text_GateMeet, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox PartnerJohto_Text_Registered, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	setflag FLAG_PARTNER_MET
	setflag FLAG_ENABLE_MOM_MATCH_CALL
	msgbox PartnerJohto_Text_GateMeetAfter, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 28, OlivineCity_EventScript_PartnerWalkBack1
	call_if_eq VAR_TEMP_1, 29, OlivineCity_EventScript_PartnerWalkBack2
	call_if_eq VAR_TEMP_1, 30, OlivineCity_EventScript_PartnerWalkBack3
	opendoor 11, 27
	applymovement LOCALID_PARTNER_OLIVINE_GATE, Common_Movement_WalkUp1
	waitmovement 0
	closedoor 11, 27
	setflag FLAG_HIDE_PARTNER_OLIVINE_GATE
	removeobject LOCALID_PARTNER_OLIVINE_GATE
OlivineCity_EventScript_PartnerGateDone::
	return

OlivineCity_EventScript_PartnerWalkToPlayer1::
	applymovement LOCALID_PARTNER_OLIVINE_GATE, OlivineCity_Movement_SilverWalkToPlayer1
	waitmovement 0
	return

OlivineCity_EventScript_PartnerWalkToPlayer2::
	applymovement LOCALID_PARTNER_OLIVINE_GATE, OlivineCity_Movement_SilverWalkToPlayer2
	waitmovement 0
	return

OlivineCity_EventScript_PartnerWalkToPlayer3::
	applymovement LOCALID_PARTNER_OLIVINE_GATE, OlivineCity_Movement_SilverWalkToPlayer3
	waitmovement 0
	return

OlivineCity_EventScript_PartnerWalkBack1::
	applymovement LOCALID_PARTNER_OLIVINE_GATE, OlivineCity_Movement_PartnerWalkBack1
	waitmovement 0
	return

OlivineCity_EventScript_PartnerWalkBack2::
	applymovement LOCALID_PARTNER_OLIVINE_GATE, OlivineCity_Movement_PartnerWalkBack2
	waitmovement 0
	return

OlivineCity_EventScript_PartnerWalkBack3::
	applymovement LOCALID_PARTNER_OLIVINE_GATE, OlivineCity_Movement_PartnerWalkBack3
	waitmovement 0
	return

@ The exact reverse of the walk to the player, ending on the tile just below the GYM door.
OlivineCity_Movement_PartnerWalkBack1:
	walk_left
	walk_left
	walk_left
	step_end

OlivineCity_Movement_PartnerWalkBack2:
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

OlivineCity_Movement_PartnerWalkBack3:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

OlivineCity_EventScript_SilverWalkToPlayer1::
	applymovement LOCALID_OLIVINE_SILVER OlivineCity_Movement_SilverWalkToPlayer1
	waitmovement 0
	return

OlivineCity_EventScript_SilverWalkToPlayer2::
	applymovement LOCALID_OLIVINE_SILVER OlivineCity_Movement_SilverWalkToPlayer2
	waitmovement 0
	return

OlivineCity_EventScript_SilverWalkToPlayer3::
	applymovement LOCALID_OLIVINE_SILVER OlivineCity_Movement_SilverWalkToPlayer3
	waitmovement 0
	return

OlivineCity_EventScript_SilverLeaveAdjust1::
	applymovement LOCALID_OLIVINE_SILVER Common_Movement_WalkDown1
	waitmovement 0
	return

OlivineCity_EventScript_SilverLeaveAdjust2::
	applymovement LOCALID_OLIVINE_SILVER Common_Movement_WalkUp1
	waitmovement 0
	return

OlivineCity_Movement_SilverWalkToPlayer1:
	walk_down
	walk_right
	walk_right
	walk_right
	step_end
OlivineCity_Movement_SilverWalkToPlayer2:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end
OlivineCity_Movement_SilverWalkToPlayer3:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end


OlivineCity_Movement_SilverLeave:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OlivineCity_Text_SilverEncounter:
	.string "You again?\n"
	.string "There's no need to be alert.\p"
	.string "I don't bother with wimps\n"
	.string "like you.\p"
	.string "Speaking of weaklings, the\n"
	.string "city's GYM LEADER isn't here.\l"
	.string "Something about a sick POKéMON.\p"
	.string "Humph! Boo-hoo!\n"
	.string "Just let sick POKéMON go!\p"
	.string "A POKéMON that can't battle\n"
	.string "is worthless!\p"
	.string "Out of my way. I've got no use\n"
	.string "for an empty GYM.$"

OlivineCity_EventScript_Sailor1::
	lock
	faceplayer
	msgbox OlivineCity_Text_Sailor1, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_Sailor2::
	lock
	faceplayer
	msgbox OlivineCity_Text_Sailor2, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox OlivineCity_Text_YoungsterPokegear, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_Machoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOKE, CRY_MODE_NORMAL
	msgbox OlivineCity_Text_Machoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

OlivineCity_EventScript_Sign::
	lock
	msgbox OlivineCity_Text_Sign, MSGBOX_SIGN
	end

OlivineCity_EventScript_PortSign::
	lock
	msgbox OlivineCity_Text_PortSign, MSGBOX_SIGN
	end

OlivineCity_EventScript_CafeSign::
	msgbox OlivineCity_Text_CafeSign, MSGBOX_SIGN
	end

OlivineCity_EventScript_GymSign::
	lock
	msgbox OlivineCity_Text_GymSign, MSGBOX_SIGN
	end

OlivineCity_EventScript_LighthouseSign::
	lock
	msgbox OlivineCity_Text_LighthouseSign, MSGBOX_SIGN
	end

OlivineCity_EventScript_Item_ChargeBeam::
	finditem ITEM_TM_CHARGE_BEAM
	end

OlivineCity_EventScript_EonTicketWoman::
	lock
	faceplayer
	checkitem ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_EventScript_EonTicketWomanAfter
	goto_if_set FLAG_IS_KANTO_CHAMPION, OlivineCity_EventScript_EonTicketWomanChamp
	msgbox OlivineCity_Text_EonTicketWoman1, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_EonTicketWomanChamp::
	msgbox OlivineCity_Text_EonTicketWoman2, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_EonTicketWomanAfter::
	msgbox OlivineCity_Text_EonTicketWoman3, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Text_CafeSign:
	.string "OLIVINE CAFE\n"
	.string "WHERE STRONG SAILORS ENJOY\l"
	.string "HEARTY MEALS OF STRENGTH$"

OlivineCity_Text_EonTicketWoman1:
	.string "My name is MARY!\p"
	.string "Just kidding, but I love MARY's\n"
	.string "radio show!$"

OlivineCity_Text_EonTicketWoman2:
	.string "You must be {PLAYER}!!!\p"
	.string "Oh my goodness! The champion!\p"
	.string "I heard about you on MARY's\n"
	.string "radio show!\p"
	.string "I'm so proud of you!$"

OlivineCity_Text_EonTicketWoman3:
	.string "I can't believe I met the\n"
	.string "champion!!!$"

OlivineCity_Text_Sailor1:
	.string "Dark roads are dangerous\n"
	.string "at night.\p"
	.string "But in the pitch-black of\n"
	.string "night, the sea is even more\l"
	.string "treacherous!\p"
	.string "Without the beacon of the\n"
	.string "LIGHTHOUSE to guide it,\l"
	.string "no ship can sail.$"

OlivineCity_Text_YoungsterPokegear:
	.string "That thing you have--\n"
	.string "it's a POKéGEAR, right?\l"
	.string "Wow, that's cool.$"

OlivineCity_Text_YoungsterPokedex:
	.string "Wow, you have a POKéDEX!\p"
	.string "That is just so awesome.$"

OlivineCity_Text_Sailor2:
	.string "The league has JASMINE\n"
	.string "pegged as the sixth\l"
	.string "strongest GYM LEADER!\p"
	.string "Hah! That's a load of crud.\p"
	.string "There's no way PRYCE could\n"
	.string "hurt JASMINE's STEEL-type\l"
	.string "POKéMON!\p"
	.string "Bureaucracy if you ask me.\p"
	.string "She's something to be feared,\n"
	.string "that's for sure!$"

OlivineCity_Text_Sign:
	.string "OLIVINE CITY\p"
	.string "The Port Closest to Foreign Lands$"

OlivineCity_Text_PortSign:
	.string "OLIVINE PORT\n"
	.string "FAST SHIP PIER$"

OlivineCity_Text_GymSign:
	.string "OLIVINE CITY POKéMON GYM\n"
	.string "LEADER: JASMINE\p"
	.string "The Steel-Clad Defense Girl$"

OlivineCity_Text_LighthouseSign:
	.string "OLIVINE LIGHTHOUSE\n"
	.string "Also known as the GLITTER\l"
	.string "LIGHTHOUSE$"

OlivineCity_Text_BattleTowerSign:
	.string "TRAINER HILL and\n"
	.string "BATTLE TENTS AHEAD.\p"
	.string "Opening Now!$"

OlivineCity_Text_Machoke:
	.string "MACHOKE: CHO!$"
