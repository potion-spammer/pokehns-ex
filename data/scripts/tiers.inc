@ Tiered challenge rounds. See src/tiers.c and tools/tiers/.

TierCall_EventScript_Tier2::
	lockall
	pokenavcall TierCall_Text_Tier2
	waitmessage
	delay 30
	special Tier_StartNext
	playfanfare MUS_OBTAIN_ITEM
	msgbox TierCall_Text_Tier2Notice, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	releaseall
	end

TierCall_EventScript_Tier3::
	lockall
	pokenavcall TierCall_Text_Tier3
	waitmessage
	delay 30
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
