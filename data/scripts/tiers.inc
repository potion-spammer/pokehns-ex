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
