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
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_SUPER_POTION, 5
	mom_deliver_more ITEM_REPEL, 5
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_EventScript_Gift2::
	lockall
	pokenavcall MomMilestone_Text_Call2
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_2
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_GREAT_BALL, 10
	mom_deliver_more ITEM_REVIVE, 2
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_EventScript_Gift3::
	lockall
	pokenavcall MomMilestone_Text_Call3
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_3
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_HYPER_POTION, 5
	mom_deliver_more ITEM_FULL_HEAL, 5
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_EventScript_Gift4::
	lockall
	pokenavcall MomMilestone_Text_Call4
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_4
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_MAX_REVIVE, 2
	mom_deliver_more ITEM_RARE_CANDY, 2
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_EventScript_Gift5::
	lockall
	pokenavcall MomMilestone_Text_Call5
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_5
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_ULTRA_BALL, 10
	mom_deliver_more ITEM_MAX_REPEL, 5
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_EventScript_Gift6::
	lockall
	pokenavcall MomMilestone_Text_Call6
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_6
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_FULL_RESTORE, 3
	mom_deliver_more ITEM_MAX_REVIVE, 2
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_EventScript_Gift7::
	lockall
	pokenavcall MomMilestone_Text_Call7
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_7
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_RARE_CANDY, 3
	mom_deliver_more ITEM_PP_UP, 3
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_EventScript_Gift8::
	lockall
	pokenavcall MomMilestone_Text_Call8
	waitmessage
	delay 30
	setflag FLAG_MOM_MILESTONE_GIFT_8
	special StartMomDeliveryAnim
	waitstate
	mom_deliver ITEM_RARE_CANDY, 3
	mom_deliver_more ITEM_PP_MAX
	special FinishMomDeliveryAnim
	waitstate
	releaseall
	end

MomMilestone_Text_Call1:
	.string "MOM: Hi, sweetie!\p"
	.string "Guess what? I discovered POKéZON!\n"
	.string "You order anything, and a flying\l"
	.string "POKéMON brings it right to you.\p"
	.string "I heard you earned your second BADGE,\n"
	.string "so I may have gone a little\l"
	.string "overboard. Free shipping, too!$"


MomMilestone_Text_Call2:
	.string "MOM: Hi, sweetie!\p"
	.string "Four BADGES already! Your room at home\n"
	.string "is starting to look like a trophy room.\p"
	.string "I placed another POKéZON order for\n"
	.string "you: BALLS and REVIVES.\p"
	.string "Don't forget to eat!$"


MomMilestone_Text_Call3:
	.string "MOM: Hi, sweetie!\p"
	.string "Six BADGES! I told everyone at the\n"
	.string "market about you.\p"
	.string "Here's something for the tough\n"
	.string "battles ahead. Be careful, okay?$"


MomMilestone_Text_Call4:
	.string "MOM: Hi, sweetie!\p"
	.string "All eight JOHTO BADGES! I'm so proud\n"
	.string "of you, sweetie.\p"
	.string "This is a little reward from me.\n"
	.string "You've earned every bit of it!$"


MomMilestone_Text_Call5:
	.string "MOM: Hi, sweetie!\p"
	.string "KANTO already! Your BADGE case must be\n"
	.string "getting heavy.\p"
	.string "I sent some things for the road.\n"
	.string "Call me when you can!$"


MomMilestone_Text_Call6:
	.string "MOM: Hi, sweetie!\p"
	.string "Twelve BADGES! I can't stop smiling.\p"
	.string "I hope these help with the tough\n"
	.string "ones. Please stay safe, sweetie.$"


MomMilestone_Text_Call7:
	.string "MOM: Hi, sweetie!\p"
	.string "Fourteen BADGES. Almost there!\p"
	.string "The neighbors keep asking about you.\n"
	.string "I sent a little something to help.$"


MomMilestone_Text_Call8:
	.string "MOM: Hi, sweetie!\p"
	.string "All sixteen BADGES! JOHTO and KANTO\n"
	.string "both! I'm bursting with pride.\p"
	.string "This present is on its way. A very\n"
	.string "special delivery for a very special\lchild!$"


MomDelivery_Text_SentMore:
	.string "And that's not all!\n"
	.string "MOM also sent you {STR_VAR_1} {STR_VAR_2}!$"

MomDelivery_Text_Sent:
	.string "POKéZON delivery!\n"
	.string "{STR_VAR_3} brought a package.\p"
	.string "MOM has sent you {STR_VAR_1} {STR_VAR_2}!$"

@ Partner's presents for the player's room, tied to the story (see Partner_TryTriggerDecorCall in mom_savings.c).
@ The C side adds the decoration to the PC and buffers its name into STR_VAR_1 before the script runs.

PartnerDecor_EventScript_Gift1::
	lockall
	pokenavcall PartnerDecor_Text_Call1
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_1
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift2::
	lockall
	pokenavcall PartnerDecor_Text_Call2
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_2
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift3::
	lockall
	pokenavcall PartnerDecor_Text_Call3
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_3
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift4::
	lockall
	pokenavcall PartnerDecor_Text_Call4
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_4
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift5::
	lockall
	pokenavcall PartnerDecor_Text_Call5
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_5
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_Text_Call1:
	.string "MOM: Hi, sweetie!\p"
	.string "A package came from HOENN, just\nas you left MAHOGANY.\p"
	.string "There's a note: Thank you for taking\ncare of AMPHAROS, and for helping\lmy friend JASMINE.\p"
	.string "You must have left quite an\nimpression on them, sweetie!\p"
	.string "And a {STR_VAR_1},\njust like your first partner.\lI put it in your room.$"

PartnerDecor_Text_Call2:
	.string "MOM: Hi, sweetie!\p"
	.string "Another package from HOENN! This\none is a {STR_VAR_1}.\p"
	.string "The note says it's the same kind of\nPOKéMON they started out with.\p"
	.string "Do you know who your mystery\ngifter is, sweetie? You must have\lmade a friend in HOENN.\p"
	.string "I put it next to yours. They look\nlike old friends.$"

PartnerDecor_Text_Call3:
	.string "MOM: Hi, sweetie!\p"
	.string "{PARTNER} finally confessed over\n"
	.string "breakfast: they're the one who has\l"
	.string "been sending your dolls!\p"
	.string "This one is a giant {STR_VAR_1}.\n"
	.string "{PARTNER} had it shipped from HOENN\l"
	.string "and it barely fit through your\l"
	.string "bedroom door.\p"
	.string "They said it reminds them of the sea\n"
	.string "back home. I like them very much.$"

PartnerDecor_Text_Call4:
	.string "MOM: Hi, sweetie!\p"
	.string "{PARTNER} had another box sent from\n"
	.string "PETALBURG. A {STR_VAR_1}!\p"
	.string "They say they want to ride the sea\n"
	.string "with you someday. I'm teasing them\l"
	.string "mercilessly, of course.\p"
	.string "They laughed. Such a lovely laugh.$"

PartnerDecor_Text_Call5:
	.string "MOM: Hi, sweetie!\p"
	.string "The biggest one yet: a huge\n"
	.string "{STR_VAR_1} from {PARTNER}!\p"
	.string "It took two delivery POKéMON to get\n"
	.string "it up the stairs.\p"
	.string "I've told {PARTNER} they can stay as\n"
	.string "long as they like. Honestly, I don't\l"
	.string "want them to leave. No arguing.$"

PartnerDecor_Text_Added:
	.string "MOM put the {STR_VAR_1}\nin your room.$"
