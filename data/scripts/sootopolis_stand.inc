@ ---- SOOTOPOLIS: GIOVANNI'S STAND ----
@ Flow: after RAYQUAZA (SKY_PILLAR_STATE 3) -> StartStand warps to the plaza with SOOTOPOLIS_CITY_STATE 7
@ -> StandScene (intro) sets state 8 -> talk to GIOVANNI -> FinalBattle_Run -> StandAftermath -> state 5.

SootopolisCity_EventScript_StandObjects::
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_GIOVANNI
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_MEWTWO
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_DEOXYS
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_SILVER
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_GREEN
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 7, SootopolisCity_EventScript_ShowStandObjects
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 8, SootopolisCity_EventScript_ShowStandObjects
	return

SootopolisCity_EventScript_ShowStandObjects::
	clearflag FLAG_HIDE_SOOTOPOLIS_STAND_GIOVANNI
	clearflag FLAG_HIDE_SOOTOPOLIS_STAND_MEWTWO
	clearflag FLAG_HIDE_SOOTOPOLIS_STAND_DEOXYS
	@ GROUDON and KYOGRE rise out of the lake close enough to be in sight of the stand
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE
	setobjectxyperm LOCALID_SOOTOPOLIS_GROUDON, 28, 39
	setobjectxyperm LOCALID_SOOTOPOLIS_KYOGRE, 34, 39
	setobjectmovementtype LOCALID_SOOTOPOLIS_GROUDON, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_SOOTOPOLIS_KYOGRE, MOVEMENT_TYPE_FACE_UP
	return

SootopolisCity_EventScript_StartStand::
	lockall
	goto_if_unset FLAG_DEFEATED_RAYQUAZA, SootopolisCity_EventScript_StandNeedsRayquaza
	msgbox SootopolisCity_Text_StandSomethingWrong, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SKY_PILLAR_STATE, 4
	setvar VAR_SOOTOPOLIS_CITY_STATE, 7
	warpsilent MAP_SOOTOPOLIS_CITY, 31, 36
	waitstate
	end

@ Safety net: the stand never starts until RAYQUAZA has been beaten or caught at the top of the Sky Pillar.
SootopolisCity_EventScript_StandNeedsRayquaza::
	setvar VAR_SKY_PILLAR_STATE, 2
	releaseall
	end

SootopolisCity_EventScript_StandScene::
	lockall
	delay 40
	applymovement LOCALID_PLAYER, SootopolisCity_Movement_StandWalkUp
	waitmovement 0
	msgbox SootopolisCity_Text_StandIntro, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_CITY_STATE, 8
	releaseall
	end

SootopolisCity_Movement_StandWalkUp:
	walk_up
	step_end

SootopolisCity_EventScript_StandGiovanni::
	lockall
	msgbox SootopolisCity_Text_StandAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_EventScript_StandNotReady
	call FinalBattle_Run
	goto_if_eq VAR_TEMP_F, 0, SootopolisCity_EventScript_StandNotReady
	goto SootopolisCity_EventScript_StandAftermath

SootopolisCity_EventScript_StandNotReady::
	msgbox SootopolisCity_Text_StandNotReady, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_StandAftermath::
	msgbox SootopolisCity_Text_StandDefeated, MSGBOX_DEFAULT
	closemessage
	@ SILVER arrives
	clearflag FLAG_HIDE_SOOTOPOLIS_STAND_SILVER
	addobject LOCALID_SOOTOPOLIS_SILVER
	applymovement LOCALID_SOOTOPOLIS_SILVER, SootopolisCity_Movement_SilverArrives
	waitmovement 0
	applymovement LOCALID_SOOTOPOLIS_GIOVANNI, Common_Movement_FaceLeft
	waitmovement 0
	msgbox SootopolisCity_Text_StandSilver, MSGBOX_DEFAULT
	closemessage
	@ the four are released
	msgbox SootopolisCity_Text_StandRelease, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	removeobject LOCALID_SOOTOPOLIS_MEWTWO
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_MEWTWO
	removeobject LOCALID_SOOTOPOLIS_DEOXYS
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_DEOXYS
	delay 30
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	waitmoncry
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	removeobject LOCALID_SOOTOPOLIS_GROUDON
	removeobject LOCALID_SOOTOPOLIS_KYOGRE
	clearflag FLAG_LEGENDARIES_IN_SOOTOPOLIS
	setflag FLAG_HIDE_CERULEANCAVE_GUARD
	clearflag FLAG_HIDE_MEWTWO
	msgbox SootopolisCity_Text_StandTicket, MSGBOX_DEFAULT
	call PartnerHoenn_EventScript_GiveAuroraTicket
	msgbox SootopolisCity_Text_StandTicketAfter, MSGBOX_DEFAULT
	closemessage
	@ GREEN and LOOKER arrive
	clearflag FLAG_HIDE_SOOTOPOLIS_STAND_GREEN
	addobject LOCALID_SOOTOPOLIS_GREEN
	applymovement LOCALID_SOOTOPOLIS_GREEN, SootopolisCity_Movement_GreenArrives
	waitmovement 0
	msgbox SootopolisCity_Text_StandLooker, MSGBOX_DEFAULT
	closemessage
	@ GREEN speaks to ARCHIE and MAXIE
	applymovement LOCALID_SOOTOPOLIS_GREEN, Common_Movement_FaceRight
	waitmovement 0
	msgbox SootopolisCity_Text_StandGreenOffer, MSGBOX_DEFAULT
	closemessage
	msgbox SootopolisCity_Text_StandOrbs, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	giveitem ITEM_BLUE_ORB
	playfanfare MUS_OBTAIN_ITEM
	giveitem ITEM_RED_ORB
	msgbox SootopolisCity_Text_StandGoodbye, MSGBOX_DEFAULT
	closemessage
	@ everyone leaves
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SOOTOPOLIS_GIOVANNI
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_GIOVANNI
	removeobject LOCALID_SOOTOPOLIS_SILVER
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_SILVER
	removeobject LOCALID_SOOTOPOLIS_GREEN
	setflag FLAG_HIDE_SOOTOPOLIS_STAND_GREEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_MAXIE
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_ARCHIE
	setflag FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE
	setflag FLAG_MET_ARCHIE_SOOTOPOLIS
	setflag FLAG_MET_MAXIE_SOOTOPOLIS
	setflag FLAG_GIOVANNI_FINAL_DONE
	setvar VAR_SOOTOPOLIS_CITY_STATE, 5
	setweather WEATHER_NONE
	clearflag FLAG_SYS_WEATHER_CTRL
	fadenewbgm MUS_SOOTOPOLIS
	delay 60
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	warpwhitefade MAP_SOOTOPOLIS_CITY, 31, 34
	waitstate
	end

SootopolisCity_Movement_SilverArrives:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_left
	step_end

SootopolisCity_Movement_GreenArrives:
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

SootopolisCity_Text_StandSomethingWrong:
	.string "You reach the city.\p"
	.string "The rain has stopped, but the water\n"
	.string "in the bay is boiling, and the air\l"
	.string "hums like a struck bell.\p"
	.string "Look, it's GIOVANNI!$"

SootopolisCity_Text_StandIntro:
	.string "GIOVANNI stands at the GYM door.\p"
	.string "MEWTWO and DEOXYS hover at his sides.\n"
	.string "Beyond them, GROUDON and KYOGRE\l"
	.string "loom out of the water, waiting.\p"
	.string "GIOVANNI: …RAYQUAZA failed. The\n"
	.string "sky dragon could not silence them,\l"
	.string "and it will not stop me.\p"
	.string "The super-ancient POKéMON answer to\n"
	.string "MEWTWO's mind and DEOXYS's signal.\l"
	.string "My signal.\p"
	.string "Every region I touched fell. Now I\n"
	.string "take the last one, and the ones who\l"
	.string "stood against me.$"

SootopolisCity_Text_StandAsk:
	.string "GIOVANNI: Are you ready to face the\n"
	.string "super-ancient POKéMON and the man\n"
	.string "who made them bow?$"

SootopolisCity_Text_StandNotReady:
	.string "GIOVANNI: Take your time. The world\n"
	.string "will still be mine afterward.$"

SootopolisCity_Text_StandDefeated:
	.string "GIOVANNI: …I see.\p"
	.string "Impossible. They were mine…\n"
	.string "The signal… it was perfect.\p"
	.string "And still, you stood.$"

SootopolisCity_Text_StandSilver:
	.string "???: Father.\p"
	.string "{RIVAL}: It's over. Please.\n"
	.string "No more.\p"
	.string "GIOVANNI: …{RIVAL}. You came all this\n"
	.string "way. After everything I did.\p"
	.string "{RIVAL}: I came because I finally\n"
	.string "learned something. You can too.$"

SootopolisCity_Text_StandRelease:
	.string "GIOVANNI: …Perhaps I can.\p"
	.string "MEWTWO. DEOXYS. You are no longer\n"
	.string "mine to command. Go.\p"
	.string "MEWTWO will return to its cave in\n"
	.string "CERULEAN. DEOXYS will fly back to\l"
	.string "BIRTH ISLAND.\p"
	.string "And GROUDON and KYOGRE will return\n"
	.string "to their own places.$"

SootopolisCity_Text_StandTicket:
	.string "GIOVANNI: Take this, {PLAYER}. It's the\n"
	.string "ticket to BIRTH ISLAND. I won't need it.$"

SootopolisCity_Text_StandTicketAfter:
	.string "GIOVANNI: Use it well.\p"
	.string "{RIVAL}: Come on, Father. We have a lot\n"
	.string "to answer for.$"

SootopolisCity_Text_StandLooker:
	.string "A voice calls out from the boats\n"
	.string "along the shore.\p"
	.string "???: Hold it right there.\p"
	.string "???: INTERNATIONAL POLICE. Call me\n"
	.string "LOOKER. Please.\p"
	.string "LOOKER: GIOVANNI, you're under\n"
	.string "arrest. The boy is willing to walk\l"
	.string "you in himself. I'll allow it.\p"
	.string "GREEN steps up beside {RIVAL}.\p"
	.string "GREEN: You didn't think I'd let you\n"
	.string "walk away, did you, SILVER?\p"
	.string "{RIVAL}: …I didn't.$"

SootopolisCity_Text_StandGreenOffer:
	.string "GREEN: And you two.\p"
	.string "ARCHIE. MAXIE. I know what you did,\n"
	.string "and the police know it too.\p"
	.string "But I also know you stood down\n"
	.string "when it mattered. HOENN's coasts\l"
	.string "and mountains are too big for the\l"
	.string "INTERNATIONAL POLICE to watch alone.\p"
	.string "Help us. Protect HOENN, on the right\n"
	.string "side of the law, and your crews'\l"
	.string "record can start over.\p"
	.string "ARCHIE: …Protect the sea, rather\n"
	.string "than own it. Aye. We'll do it.\p"
	.string "MAXIE: Protect the land. It's the\n"
	.string "first plan I've had in years that\l"
	.string "doesn't need a legend to work.$"

SootopolisCity_Text_StandOrbs:
	.string "ARCHIE: Take the BLUE ORB, {PLAYER}.\n"
	.string "We spent years trying to own the\l"
	.string "sea. You showed us how to protect it.\p"
	.string "MAXIE: The RED ORB too. Don't make\n"
	.string "me regret it.$"

SootopolisCity_Text_StandGoodbye:
	.string "GREEN: That's the deal, then. My\n"
	.string "name's on the paperwork, so please\l"
	.string "don't embarrass me.\p"
	.string "GREEN: {PLAYER}, thank you. Really.\n"
	.string "Go rest. The sea and the land can\l"
	.string "finally rest too.$"
