InsideOfTruck_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, InsideOfTruck_OnLoad
	map_script MAP_SCRIPT_ON_RESUME, InsideOfTruck_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, InsideOfTruck_OnFrame
	.byte 0

InsideOfTruck_OnFrame:
	map_script_2 VAR_TEMP_1, 0, InsideOfTruck_EventScript_MovingDay
	.2byte 0

@ CONTINUE after the first KANTO Hall of Fame lands here (FLAG_HOENN_MOVE_PENDING, see GameClear). The years pass, the
@ partner (or, after a final NO, a friend) drives the truck, and the player walks out into LITTLEROOT as before.
InsideOfTruck_EventScript_MovingDay::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_HOENN_MOVE_PENDING, InsideOfTruck_EventScript_MovingDayEnd
	clearflag FLAG_HOENN_MOVE_PENDING
	call PartnerJohto_SetGfx
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_SetPartnerGfxGirlfriend
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_SetPartnerGfxBoyfriend
	msgbox LittlerootTown_Text_TimeSkip1, MSGBOX_DEFAULT
	call LittlerootTown_EventScript_SayTimeSkip2
	msgbox LittlerootTown_Text_TimeSkip3, MSGBOX_DEFAULT
	call LittlerootTown_EventScript_AskPet
	call_if_eq VAR_RESULT, YES, LittlerootTown_EventScript_SetPetGrowlithe
	call_if_eq VAR_RESULT, NO, LittlerootTown_EventScript_SetPetHoundour
	closemessage
	goto_if_set FLAG_PARTNER_DECLINED, InsideOfTruck_EventScript_MovingDayFriend
	msgbox InsideOfTruck_Text_DriverPartner, MSGBOX_DEFAULT
	goto InsideOfTruck_EventScript_MovingDayEnd

InsideOfTruck_EventScript_MovingDayFriend::
	msgbox InsideOfTruck_Text_DriverFriend, MSGBOX_DEFAULT
InsideOfTruck_EventScript_MovingDayEnd::
	closemessage
	releaseall
	end

InsideOfTruck_Text_DriverPartner:
	.string "{PARTNER}: (from the cab) Everything\n"
	.string "still in one piece back there?\p"
	.string "Almost home. Our home. I keep saying\n"
	.string "it just to hear how it sounds.$"

InsideOfTruck_Text_DriverFriend:
	.string "{PARTNER}: (from the cab) Boxes\n"
	.string "holding up back there?\p"
	.string "A few more minutes to LITTLEROOT. I'll\n"
	.string "help you carry it all in, then I'll\l"
	.string "get out of your way.$"

InsideOfTruck_OnLoad:
	setmetatile 4, 1, METATILE_InsideOfTruck_ExitLight_Top, FALSE
	setmetatile 4, 2, METATILE_InsideOfTruck_ExitLight_Mid, FALSE
	setmetatile 4, 3, METATILE_InsideOfTruck_ExitLight_Bottom, FALSE
	end

InsideOfTruck_OnResume:
	setstepcallback STEP_CB_TRUCK
	end

InsideOfTruck_EventScript_SetIntroFlags::
	lockall
	setflag FLAG_HIDE_MAP_NAME_POPUP
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, InsideOfTruck_EventScript_SetIntroFlagsMale
	goto_if_eq VAR_RESULT, FEMALE, InsideOfTruck_EventScript_SetIntroFlagsFemale
	end

InsideOfTruck_EventScript_SetIntroFlagsMale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	setvar VAR_LITTLEROOT_INTRO_STATE, 1
	call InsideOfTruck_EventScript_SetPartnerMovedIn
	setflag FLAG_PARTNER_MET
	setflag FLAG_ENABLE_MOM_MATCH_CALL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 1
	setdynamicwarp MAP_LITTLEROOT_TOWN, 3, 10
	releaseall
	end

InsideOfTruck_EventScript_SetIntroFlagsFemale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	setvar VAR_LITTLEROOT_INTRO_STATE, 2
	call InsideOfTruck_EventScript_SetPartnerMovedIn
	setflag FLAG_PARTNER_MET
	setflag FLAG_ENABLE_MOM_MATCH_CALL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 1
	setdynamicwarp MAP_LITTLEROOT_TOWN, 12, 10
	releaseall
	end

@ FLAG_PARTNER_MOVED_IN means the partner lives with the player. After a final NO (FLAG_PARTNER_DECLINED) it stays unset.
InsideOfTruck_EventScript_SetPartnerMovedIn::
	goto_if_set FLAG_PARTNER_DECLINED, InsideOfTruck_EventScript_SkipPartnerMovedIn
	setflag FLAG_PARTNER_MOVED_IN
	return

InsideOfTruck_EventScript_SkipPartnerMovedIn::
	return

InsideOfTruck_EventScript_MovingBox::
	msgbox InsideOfTruck_Text_BoxPrintedWithMonLogo, MSGBOX_SIGN
	end

InsideOfTruck_Text_BoxPrintedWithMonLogo:
	.string "The box is printed with a POKéMON logo.\p"
	.string "A note on the side reads, in familiar\n"
	.string "handwriting: “OUR THINGS. HANDLE\l"
	.string "WITH CARE.”\p"
	.string "It's a POKéMON brand moving and\n"
	.string "delivery service.$"

