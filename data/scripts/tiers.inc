@ Tiered challenge rounds. See src/tiers.c and tools/tiers/.

TierCall_EventScript_Tier2::
	lockall
	goto_if_eq VAR_0x8004, 1, TierCall_EventScript_Tier2_Direct
	pokenavcall TierCall_Text_Tier2
	waitmessage
	delay 30
	goto TierCall_EventScript_Tier2_Common

TierCall_EventScript_Tier2_Direct::
	msgbox TierCall_Text_Tier2, MSGBOX_DEFAULT

TierCall_EventScript_Tier2_Common::
	special Tier_StartNext
	playfanfare MUS_OBTAIN_ITEM
	msgbox TierCall_Text_Tier2Notice, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	releaseall
	end

TierCall_EventScript_Tier3::
	lockall
	goto_if_eq VAR_0x8004, 1, TierCall_EventScript_Tier3_Direct
	pokenavcall TierCall_Text_Tier3
	waitmessage
	delay 30
	goto TierCall_EventScript_Tier3_Common

TierCall_EventScript_Tier3_Direct::
	msgbox TierCall_Text_Tier3, MSGBOX_DEFAULT

TierCall_EventScript_Tier3_Common::
	special Tier_StartNext
	playfanfare MUS_OBTAIN_ITEM
	msgbox TierCall_Text_Tier3Notice, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	releaseall
	end

TierCall_Text_Tier2:
	.string "MR. POKéMON: {PLAYER}! It's MR.\n"
	.string "POKéMON!\p"
	.string "I just hung up with PROF. OAK and I\n"
	.string "had to call you right away.\p"
	.string "The POKéMON LEAGUE has reopened every\n"
	.string "GYM in JOHTO, KANTO and HOENN!\p"
	.string "The LEADERS have trained like never\n"
	.string "before. They've picked new partners,\l"
	.string "and their trainers are fired up too.\p"
	.string "They all want a rematch with the one\n"
	.string "who beat them. Go show them what a\l"
	.string "true CHAMPION can do!$"

TierCall_Text_Tier2Notice:
	.string "The GYMS have reopened for a new\n"
	.string "challenge!\p"
	.string "The LEADERS, their trainers and the\n"
	.string "ELITE FOUR are stronger than ever.$"

TierCall_Text_Tier3:
	.string "MR. POKéMON: {PLAYER}! You did it\n"
	.string "again, in all three regions!\p"
	.string "The LEADERS have asked me to pass on\n"
	.string "a message. They want one last round,\l"
	.string "holding absolutely nothing back.\p"
	.string "Every GYM is open once more. This is\n"
	.string "the real test, {PLAYER}.\p"
	.string "I'll be cheering for you, and so will\n"
	.string "PROF. OAK!$"

TierCall_Text_Tier3Notice:
	.string "The GYMS have reopened for the final\n"
	.string "challenge!\p"
	.string "The LEADERS and the ELITE FOUR will\n"
	.string "give you everything they've got.$"

@ ---- League grind reward: every repeat run of a league pays prize money and may drop a rare item ----
@ The prize grows with the tier. The first run of each league gives nothing extra (its own story rewards apply).
LeagueGrind_Johto::
	goto_if_unset FLAG_IS_CHAMPION, LeagueGrind_Return
	goto LeagueGrind_Reward

LeagueGrind_Kanto::
	goto_if_unset FLAG_IS_KANTO_CHAMPION, LeagueGrind_Return
	goto LeagueGrind_Reward

LeagueGrind_Hoenn::
	goto_if_unset FLAG_IS_HOENN_CHAMPION, LeagueGrind_Return
	goto LeagueGrind_Reward

LeagueGrind_Return::
	return

LeagueGrind_Reward::
	goto_if_set FLAG_TIER3_ACTIVE, LeagueGrind_Money3
	goto_if_set FLAG_TIER2_ACTIVE, LeagueGrind_Money2
	addmoney 10000
	msgbox LeagueGrind_Text_Money1, MSGBOX_DEFAULT
	goto LeagueGrind_Item

LeagueGrind_Money2::
	addmoney 25000
	msgbox LeagueGrind_Text_Money2, MSGBOX_DEFAULT
	goto LeagueGrind_Item

LeagueGrind_Money3::
	addmoney 50000
	msgbox LeagueGrind_Text_Money3, MSGBOX_DEFAULT
	goto LeagueGrind_Item

LeagueGrind_Item::
	random 100
	goto_if_lt VAR_RESULT, 40, LeagueGrind_RareCandy
	goto_if_lt VAR_RESULT, 60, LeagueGrind_PPMax
	goto_if_lt VAR_RESULT, 75, LeagueGrind_BottleCap
	goto_if_lt VAR_RESULT, 90, LeagueGrind_HeartScale
	goto_if_lt VAR_RESULT, 98, LeagueGrind_AbilityCapsule
	giveitem ITEM_GOLD_BOTTLE_CAP
	return

LeagueGrind_RareCandy::
	giveitem ITEM_RARE_CANDY
	return

LeagueGrind_PPMax::
	giveitem ITEM_PP_MAX
	return

LeagueGrind_BottleCap::
	giveitem ITEM_BOTTLE_CAP
	return

LeagueGrind_HeartScale::
	giveitem ITEM_HEART_SCALE, 3
	return

LeagueGrind_AbilityCapsule::
	giveitem ITEM_ABILITY_CAPSULE
	return

LeagueGrind_Text_Money1:
	.string "The LEAGUE pays a prize of ¥10,000\n"
	.string "for another victory!$"

LeagueGrind_Text_Money2:
	.string "The LEAGUE pays a prize of ¥25,000\n"
	.string "for another victory!$"

LeagueGrind_Text_Money3:
	.string "The LEAGUE pays a prize of ¥50,000\n"
	.string "for another victory!$"

@ Professor calls after a region is cleared again (one per region per tier). VAR_0x8004 = 1 when match calls are
@ disabled: the same words are shown as a plain message.

TierProf_Johto2::
	lockall
	goto_if_eq VAR_0x8004, 1, TierProf_Johto2_Direct
	pokenavcall TierProf_Johto2_Text
	waitmessage
	delay 30
	closemessage
	releaseall
	end

TierProf_Johto2_Direct::
	msgbox TierProf_Johto2_Text, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

TierProf_Johto2_Text:
	.string "PROF. ELM: {PLAYER}!\n"
	.string "I heard you took on the JOHTO\n"
	.string "challenge again!\p"
	.string "I saw a POKéMON from SINNOH\n"
	.string "recently, near ROUTE 29.\p"
	.string "I wonder why it is so far away\n"
	.string "from home.\p"
	.string "Keep an eye on the grass and\n"
	.string "the water out there.$"

TierProf_Johto3::
	lockall
	goto_if_eq VAR_0x8004, 1, TierProf_Johto3_Direct
	pokenavcall TierProf_Johto3_Text
	waitmessage
	delay 30
	closemessage
	releaseall
	end

TierProf_Johto3_Direct::
	msgbox TierProf_Johto3_Text, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

TierProf_Johto3_Text:
	.string "PROF. ELM: {PLAYER}!\n"
	.string "I heard you swept the JOHTO\n"
	.string "GYMS yet again!\p"
	.string "I saw a POKéMON from ALOLA\n"
	.string "recently, near ROUTE 29.\p"
	.string "I wonder why it is so far away\n"
	.string "from home.\p"
	.string "The routes are livelier than\n"
	.string "ever. Be careful out there!$"

TierProf_Kanto2::
	lockall
	goto_if_eq VAR_0x8004, 1, TierProf_Kanto2_Direct
	pokenavcall TierProf_Kanto2_Text
	waitmessage
	delay 30
	closemessage
	releaseall
	end

TierProf_Kanto2_Direct::
	msgbox TierProf_Kanto2_Text, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

TierProf_Kanto2_Text:
	.string "PROF. OAK: {PLAYER}!\n"
	.string "I heard you took on the KANTO\n"
	.string "challenge again!\p"
	.string "I saw a POKéMON from UNOVA\n"
	.string "recently, near ROUTE 1.\p"
	.string "I wonder why it is so far away\n"
	.string "from home.\p"
	.string "Keep an eye on the grass and\n"
	.string "the water out there.$"

TierProf_Kanto3::
	lockall
	goto_if_eq VAR_0x8004, 1, TierProf_Kanto3_Direct
	pokenavcall TierProf_Kanto3_Text
	waitmessage
	delay 30
	closemessage
	releaseall
	end

TierProf_Kanto3_Direct::
	msgbox TierProf_Kanto3_Text, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

TierProf_Kanto3_Text:
	.string "PROF. OAK: {PLAYER}!\n"
	.string "I heard you swept the KANTO\n"
	.string "GYMS yet again!\p"
	.string "I saw a POKéMON from GALAR\n"
	.string "recently, near ROUTE 1.\p"
	.string "I wonder why it is so far away\n"
	.string "from home.\p"
	.string "The routes are livelier than\n"
	.string "ever. Be careful out there!$"

TierProf_Hoenn2::
	lockall
	goto_if_eq VAR_0x8004, 1, TierProf_Hoenn2_Direct
	pokenavcall TierProf_Hoenn2_Text
	waitmessage
	delay 30
	closemessage
	releaseall
	end

TierProf_Hoenn2_Direct::
	msgbox TierProf_Hoenn2_Text, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

TierProf_Hoenn2_Text:
	.string "PROF. BIRCH: {PLAYER}!\n"
	.string "I heard you took on the HOENN\n"
	.string "challenge again!\p"
	.string "I saw a POKéMON from KALOS\n"
	.string "recently, near ROUTE 101.\p"
	.string "I wonder why it is so far away\n"
	.string "from home.\p"
	.string "Keep an eye on the grass and\n"
	.string "the water out there.$"

TierProf_Hoenn3::
	lockall
	goto_if_eq VAR_0x8004, 1, TierProf_Hoenn3_Direct
	pokenavcall TierProf_Hoenn3_Text
	waitmessage
	delay 30
	closemessage
	releaseall
	end

TierProf_Hoenn3_Direct::
	msgbox TierProf_Hoenn3_Text, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

TierProf_Hoenn3_Text:
	.string "PROF. BIRCH: {PLAYER}!\n"
	.string "I heard you swept the HOENN\n"
	.string "GYMS yet again!\p"
	.string "I saw a POKéMON from PALDEA\n"
	.string "recently, near ROUTE 101.\p"
	.string "I wonder why it is so far away\n"
	.string "from home.\p"
	.string "The routes are livelier than\n"
	.string "ever. Be careful out there!$"
