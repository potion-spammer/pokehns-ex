SSAqua_PlayersRoom_hns_MapScripts::
	.byte 0

SSAquaRooms_EventScript_Bed::
	specialvar VAR_RESULT, IsPokecenterChallengeActivated
	goto_if_eq VAR_RESULT, TRUE, SSAquaRooms_EventScript_Bed_PokecenterChallenge
	lockall
	msgbox SSAquaRooms_Text_TakeRestOnBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	releaseall
	end

SSAquaRooms_EventScript_Bed_PokecenterChallenge::
	msgbox SSAquaRooms_Text_TakeRestOnBed_PokecenterChallenge, MSGBOX_DEFAULT
	closemessage
	release
	end


SSAquaRooms_Text_TakeRestOnBed_PokecenterChallenge:
	.string "Sorry, you are playing with\n"
	.string "the POKéCENTER challenge!$"

SSAquaRooms_Text_TakeRestOnBed:
	.string "There's a bed…\n"
	.string "Let's take a rest.$"

@ The OLD SEA MAP (FARAWAY ISLAND) is found on the S.S. AQUA on the way from Johto to Kanto.
SSAqua_PlayersRoom_EventScript_ItemOldSeaMap::
	lockall
	msgbox SSAqua_PlayersRoom_Text_OldSeaMap, MSGBOX_DEFAULT
	giveitem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, FALSE, SSAqua_PlayersRoom_EventScript_OldSeaMapBagFull
	setflag FLAG_ITEM_SSAQUA_OLD_SEA_MAP
	removeobject VAR_LAST_TALKED
	closemessage
	msgbox SSAqua_PlayersRoom_Text_OldSeaMapUse, MSGBOX_DEFAULT
	releaseall
	end

SSAqua_PlayersRoom_EventScript_OldSeaMapBagFull::
	releaseall
	end

SSAqua_PlayersRoom_Text_OldSeaMap:
	.string "A rolled-up chart is tucked behind\n"
	.string "the cabin's porthole.$"

SSAqua_PlayersRoom_Text_OldSeaMapUse:
	.string "It marks a faraway island on the sea.\p"
	.string "Use it from the BAG, outside in a\n"
	.string "town or city, to sail there. The\l"
	.string "route back is marked too.$"
