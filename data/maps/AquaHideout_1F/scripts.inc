AquaHideout_1F_MapScripts::
	.byte 0

@ The below two entrance guards give hints about what to do to progress the story
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint1
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint1
	msgbox AquaHideout_1F_Text_OurBossIsSnatchingSomething, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint1::
	msgbox AquaHideout_1F_Text_WhereMightMagmaHideoutBe, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint1::
	msgbox AquaHideout_1F_Text_BossWentToJackASubmarine, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint2
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint2
	msgbox AquaHideout_1F_Text_BossIsOnRoute122, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint2::
	msgbox AquaHideout_1F_Text_TeamMagmaAtMtChimney, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint2::
	msgbox AquaHideout_1F_Text_BossIsInSlateportCity, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_OurBossIsSnatchingSomething:
	.string "Hm? What do you want with TEAM\n"
	.string "ROCKET?\p"
	.string "Yeah, we moved in. The AQUA fish-heads\n"
	.string "left their HIDEOUT lying around.\p"
	.string "The BOSS isn't here. He's off\n"
	.string "borrowing something important.\p"
	.string "Where? Ha! Like I'd tell you.$"

AquaHideout_1F_Text_WhereMightMagmaHideoutBe:
	.string "Hm? You smell like TEAM MAGMA.\p"
	.string "Don't bother. Our crew took their\n"
	.string "HIDEOUT too. It's past JAGGED PASS,\l"
	.string "up in the mountain.\p"
	.string "Oops. I wasn't supposed to say that.$"

AquaHideout_1F_Text_BossWentToJackASubmarine:
	.string "Hm? What do you want with TEAM\n"
	.string "ROCKET?\p"
	.string "The BOSS isn't here!\n"
	.string "He's gone to borrow a submarine!\p"
	.string "The AQUA fools never even locked it.\p"
	.string "Where? Ha! Do you think I'd tell\n"
	.string "you something that crucial?$"

AquaHideout_1F_Text_BossIsOnRoute122:
	.string "Hm? What do you want with TEAM\n"
	.string "ROCKET?\p"
	.string "The BOSS isn't here. He's headed for\n"
	.string "MT. PYRE on ROUTE 122!\p"
	.string "Why? Ha! Like I'd tell you\n"
	.string "something that crucial!$"

AquaHideout_1F_Text_TeamMagmaAtMtChimney:
	.string "Hm? You aren't one of ours.\p"
	.string "Word is TEAM MAGMA is still fussing\n"
	.string "over a meteorite at MT. CHIMNEY.\p"
	.string "They think they're in charge.\n"
	.string "Adorable.$"

AquaHideout_1F_Text_BossIsInSlateportCity:
	.string "Hm? What do you want with TEAM\n"
	.string "ROCKET?\p"
	.string "The BOSS isn't here!\n"
	.string "He's on his way to SLATEPORT CITY!\p"
	.string "Why? Ha! Do you think I'd tell\n"
	.string "you something that crucial?$"

AquaHideout_1F_Text_Grunt1Intro:
	.string "Wait… what are YOU doing here?!\p"
	.string "Wah! A visitor in our new HIDEOUT?\p"
	.string "This place came with free fish!$"

AquaHideout_1F_Text_Grunt1Defeat:
	.string "The fish are better trainers than I am…$"

AquaHideout_1F_Text_Grunt1PostBattle:
	.string "Whatever. We only needed the base\n"
	.string "for a little while longer.$"

