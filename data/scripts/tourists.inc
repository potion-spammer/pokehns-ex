@ TOWN CROWDS: tourists and passers-by in the pilot towns (OLIVINE, GOLDENROD, VERMILION, LILYCOVE).
@ Who stands where is decided in TouristOnTransition (src/tourists.c); the lines live in tools/tourist_lines.py.
@ Slots 0 and 1 are tourist trainers (human + their lead POKéMON); slots 2 and 3 are chatty passers-by.

Tourist_EventScript_Pair0::
	setvar VAR_0x8004, 0
	goto Tourist_EventScript_TalkPair

Tourist_EventScript_Pair1::
	setvar VAR_0x8004, 1
	goto Tourist_EventScript_TalkPair

Tourist_EventScript_Mon0::
	setvar VAR_0x8004, 0
	goto Tourist_EventScript_TalkMon

Tourist_EventScript_Mon1::
	setvar VAR_0x8004, 1
	goto Tourist_EventScript_TalkMon

Tourist_EventScript_Crowd2::
	setvar VAR_0x8004, 2
	goto Tourist_EventScript_TalkCrowd

Tourist_EventScript_Crowd3::
	setvar VAR_0x8004, 3
	goto Tourist_EventScript_TalkCrowd

Tourist_EventScript_TalkCrowd::
	lock
	faceplayer
	special TouristPrepareTalk
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end

Tourist_EventScript_TalkMon::
	lock
	special TouristBufferMon
	msgbox Tourist_Text_MonIdle, MSGBOX_DEFAULT
	release
	end

Tourist_EventScript_TalkPair::
	lock
	faceplayer
	special TouristPrepareTalk
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto_if_eq VAR_RESULT, 2, Tourist_EventScript_AlreadyBattled
	msgbox Tourist_Text_BattleOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Tourist_EventScript_Declined
	msgbox Tourist_Text_Accept, MSGBOX_DEFAULT
	closemessage
	special TouristStartBattle
	waitstate
	special TouristAfterBattle
	msgbox Tourist_Text_Heal, MSGBOX_DEFAULT
	release
	end

Tourist_EventScript_Declined::
	msgbox Tourist_Text_Declined, MSGBOX_DEFAULT
	release
	end

Tourist_EventScript_AlreadyBattled::
	msgbox Tourist_Text_AlreadyBattled, MSGBOX_DEFAULT
	release
	end

Tourist_Text_BattleOffer:
	.string "My {STR_VAR_1} and I are up for a\n"
	.string "friendly battle. No stakes at all.\p"
	.string "Want to try?$"

Tourist_Text_Accept:
	.string "Great! Let's see what you've got!$"

Tourist_Text_Declined:
	.string "No problem. Maybe next time!$"

Tourist_Text_AlreadyBattled:
	.string "It was fun battling you!$"

Tourist_Text_Heal:
	.string "Let me patch up your team. There,\n"
	.string "all better! Come back any time.$"

Tourist_Text_MonIdle:
	.string "{STR_VAR_1} is resting beside its\n"
	.string "trainer.$"
