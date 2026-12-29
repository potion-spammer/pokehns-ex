EventScript_MomGiftCall_Item::
	lockall
	pokenavcall Mom_Text_GiftCall_Item
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Berry::
	lockall
	pokenavcall Mom_Text_GiftCall_Berry
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Decoration::
	lockall
	pokenavcall Mom_Text_GiftCall_Decoration
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

Mom_Text_GiftCall_Item:
	.string "MOM: Hi, sweetie!\p"
	.string "I bought something nice\n"
	.string "for you with your savings!\p"
	.string "I sent it to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Berry:
	.string "MOM: Hi, sweetie!\p"
	.string "I found some nice BERRIES\n"
	.string "at the store for you!\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Decoration:
	.string "MOM: Hi, sweetie!\p"
	.string "I bought a cute POKé DOLL\n"
	.string "for your room!\p"
	.string "Check your DECORATIONS when you\n"
	.string "come home. Take care!$"

@ Milestone presents from Mom in JOHTO and KANTO (every second BADGE, 2 to 16): she calls, and a flying POKéMON
@ delivers the package. Mom_TryTriggerMilestoneCall (mom_savings.c) picks the stage and checks the bag has room.

MomMilestone_EventScript_Gift1::
	lockall
	pokenavcall MomMilestone_Text_Call1
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_1
	playmoncry SPECIES_PIDGEOTTO, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery1, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_SUPER_POTION, 5
	giveitem ITEM_REPEL, 5
	releaseall
	end

MomMilestone_EventScript_Gift2::
	lockall
	pokenavcall MomMilestone_Text_Call2
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_2
	playmoncry SPECIES_NOCTOWL, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery2, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_GREAT_BALL, 10
	giveitem ITEM_REVIVE, 2
	releaseall
	end

MomMilestone_EventScript_Gift3::
	lockall
	pokenavcall MomMilestone_Text_Call3
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_3
	playmoncry SPECIES_XATU, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery3, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_HYPER_POTION, 5
	giveitem ITEM_FULL_HEAL, 5
	releaseall
	end

MomMilestone_EventScript_Gift4::
	lockall
	pokenavcall MomMilestone_Text_Call4
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_4
	playmoncry SPECIES_CROBAT, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery4, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_MAX_REVIVE, 2
	giveitem ITEM_RARE_CANDY, 2
	releaseall
	end

MomMilestone_EventScript_Gift5::
	lockall
	pokenavcall MomMilestone_Text_Call5
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_5
	playmoncry SPECIES_FEAROW, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery5, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_ULTRA_BALL, 10
	giveitem ITEM_MAX_REPEL, 5
	releaseall
	end

MomMilestone_EventScript_Gift6::
	lockall
	pokenavcall MomMilestone_Text_Call6
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_6
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery6, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_FULL_RESTORE, 3
	giveitem ITEM_MAX_REVIVE, 2
	releaseall
	end

MomMilestone_EventScript_Gift7::
	lockall
	pokenavcall MomMilestone_Text_Call7
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_7
	playmoncry SPECIES_AERODACTYL, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery7, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_RARE_CANDY, 3
	giveitem ITEM_PP_UP, 3
	releaseall
	end

MomMilestone_EventScript_Gift8::
	lockall
	pokenavcall MomMilestone_Text_Call8
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_8
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
	msgbox MomMilestone_Text_Delivery8, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_RARE_CANDY, 3
	giveitem ITEM_PP_MAX
	releaseall
	end

MomMilestone_Text_Call1:
	.string "MOM: Hi, sweetie!\p"
	.string "Guess what? I discovered POKéZON!\n"
	.string "You order anything, and a flying\l"
	.string "POKéMON brings it to your door.\p"
	.string "I heard you earned your second BADGE,\n"
	.string "so I may have gone a little\l"
	.string "overboard. Free shipping, too!$"

MomMilestone_Text_Delivery1:
	.string "A PIDGEOTTO in a tiny POKéZON cap\n"
	.string "fluttered down with a package from\l"
	.string "MOM!$"

MomMilestone_Text_Call2:
	.string "MOM: Hi, sweetie!\p"
	.string "Four BADGES already! Your room at home\n"
	.string "is starting to look like a trophy room.\p"
	.string "I placed another POKéZON order for\n"
	.string "you: BALLS and REVIVES.\p"
	.string "Don't forget to eat!$"

MomMilestone_Text_Delivery2:
	.string "A NOCTOWL glided in with a package\n"
	.string "from MOM!$"

MomMilestone_Text_Call3:
	.string "MOM: Hi, sweetie!\p"
	.string "Six BADGES! I told everyone at the\n"
	.string "market about you.\p"
	.string "Here's something for the tough\n"
	.string "battles ahead. Be careful, okay?$"

MomMilestone_Text_Delivery3:
	.string "A XATU stared at you, then dropped a\n"
	.string "package from MOM!$"

MomMilestone_Text_Call4:
	.string "MOM: Hi, sweetie!\p"
	.string "All eight JOHTO BADGES! I'm so proud\n"
	.string "of you, sweetie.\p"
	.string "This is a little reward from me.\n"
	.string "You've earned every bit of it!$"

MomMilestone_Text_Delivery4:
	.string "A CROBAT swooped in silently and left\n"
	.string "a package from MOM!$"

MomMilestone_Text_Call5:
	.string "MOM: Hi, sweetie!\p"
	.string "KANTO already! Your BADGE case must be\n"
	.string "getting heavy.\p"
	.string "I sent some things for the road.\n"
	.string "Call me when you can!$"

MomMilestone_Text_Delivery5:
	.string "A FEAROW screeched and dropped a\n"
	.string "package from MOM!$"

MomMilestone_Text_Call6:
	.string "MOM: Hi, sweetie!\p"
	.string "Twelve BADGES! I can't stop smiling.\p"
	.string "I hope these help with the tough\n"
	.string "ones. Please stay safe, sweetie.$"

MomMilestone_Text_Delivery6:
	.string "A PIDGEOT flew in with a package from\n"
	.string "MOM!$"

MomMilestone_Text_Call7:
	.string "MOM: Hi, sweetie!\p"
	.string "Fourteen BADGES. Almost there!\p"
	.string "The neighbors keep asking about you.\n"
	.string "I sent a little something to help.$"

MomMilestone_Text_Delivery7:
	.string "An AERODACTYL roared and dropped a\n"
	.string "package from MOM!$"

MomMilestone_Text_Call8:
	.string "MOM: Hi, sweetie!\p"
	.string "All sixteen BADGES! JOHTO and KANTO\n"
	.string "both! I'm bursting with pride.\p"
	.string "This present is on its way. A very\n"
	.string "special delivery for a very special\lchild!$"

MomMilestone_Text_Delivery8:
	.string "A DRAGONITE came down gently with a\n"
	.string "package from MOM!$"
