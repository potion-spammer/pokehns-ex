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

@ Partner's presents for the player's room: for each place visited past OLIVINE, once the partner has been met,
@ Mom calls and a decoration from HOENN is added to the player's PC. Triggered by Partner_TryTriggerDecorCall (mom_savings.c).

PartnerDecor_EventScript_Gift1::
	lockall
	pokenavcall PartnerDecor_Text_Call1
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_1
	adddecoration DECOR_TORCHIC_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added1, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift2::
	lockall
	pokenavcall PartnerDecor_Text_Call2
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_2
	adddecoration DECOR_MUDKIP_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added2, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift3::
	lockall
	pokenavcall PartnerDecor_Text_Call3
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_3
	adddecoration DECOR_TREECKO_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added3, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift4::
	lockall
	pokenavcall PartnerDecor_Text_Call4
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_4
	adddecoration DECOR_WAILMER_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added4, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift5::
	lockall
	pokenavcall PartnerDecor_Text_Call5
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_5
	adddecoration DECOR_DUSKULL_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added5, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift6::
	lockall
	pokenavcall PartnerDecor_Text_Call6
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_6
	adddecoration DECOR_SKITTY_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added6, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift7::
	lockall
	pokenavcall PartnerDecor_Text_Call7
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_7
	adddecoration DECOR_SWABLU_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added7, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_EventScript_Gift8::
	lockall
	pokenavcall PartnerDecor_Text_Call8
	waitmessage
	delay 30
	setflag FLAG_PARTNER_DECOR_8
	adddecoration DECOR_LOTAD_DOLL
	playfanfare MUS_OBTAIN_ITEM
	msgbox PartnerDecor_Text_Added8, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

PartnerDecor_Text_Call1:
	.string "MOM: Hi, sweetie!\p"
	.string "A package came for you\nfrom HOENN, from {PARTNER}.\p"
	.string "It's a TORCHIC DOLL. They bought it\nfor you before they left.\p"
	.string "I put it in your room. I like\nthat {PARTNER} already. Such a\lthoughtful child.$"

PartnerDecor_Text_Added1:
	.string "MOM put a TORCHIC DOLL in your room.$"

PartnerDecor_Text_Call2:
	.string "MOM: Hi, sweetie!\p"
	.string "Another package from\n{PARTNER}, all the way from HOENN.\p"
	.string "This time it's a MUDKIP DOLL. They\nwrote a little note. Something about\lyou needing to smile more!\p"
	.string "I put the note on your desk and the\ndoll on your bed.$"

PartnerDecor_Text_Added2:
	.string "MOM put a MUDKIP DOLL in your room.$"

PartnerDecor_Text_Call3:
	.string "MOM: Hi, sweetie!\p"
	.string "{PARTNER} called the\nhouse this morning to ask how I was.\p"
	.string "Can you imagine? We talked for an\nhour. A TREECKO DOLL arrived right\lafter, and it's in your room now.\p"
	.string "They're a lovely friend to have.$"

PartnerDecor_Text_Added3:
	.string "MOM put a TREECKO DOLL in your room.$"

PartnerDecor_Text_Call4:
	.string "MOM: Hi, sweetie!\p"
	.string "A giant box came\nfrom {PARTNER}. It's a WAILMER DOLL!\p"
	.string "It barely fit through your bedroom\ndoor. {PARTNER} said it reminded\lthem of the sea back home.\p"
	.string "I told them they're welcome here\nanytime.$"

PartnerDecor_Text_Added4:
	.string "MOM put a WAILMER DOLL in your room.$"

PartnerDecor_Text_Call5:
	.string "MOM: Hi, sweetie!\p"
	.string "{PARTNER} sent a\nDUSKULL DOLL. A bit spooky, but\lmy, it's well made!\p"
	.string "We've been writing letters, you\nknow. They told me about their\lfamily in HOENN. I wrote back about\lyou as a little one.$"

PartnerDecor_Text_Added5:
	.string "MOM put a DUSKULL DOLL in your room.$"

PartnerDecor_Text_Call6:
	.string "MOM: Hi, sweetie!\p"
	.string "A SKITTY DOLL came\nfor you, from {PARTNER}.\p"
	.string "The cats haven't left it alone\nsince it arrived. I may have to\lbuy a second one!\p"
	.string "{PARTNER} sounded so happy when I\ncalled to say thank you.$"

PartnerDecor_Text_Added6:
	.string "MOM put a SKITTY DOLL in your room.$"

PartnerDecor_Text_Call7:
	.string "MOM: Hi, sweetie!\p"
	.string "Another one from\n{PARTNER}: a SWABLU DOLL, soft as\la cloud.\p"
	.string "They said, tell them I'm\ncheering for them every day.\p"
	.string "I've decided {PARTNER} is part of\nthis family now. No arguing.$"

PartnerDecor_Text_Added7:
	.string "MOM put a SWABLU DOLL in your room.$"

PartnerDecor_Text_Call8:
	.string "MOM: Hi, sweetie!\p"
	.string "The last package\nis here: a LOTAD DOLL from {PARTNER}.\p"
	.string "There's a card with it. I won't read\nit out, it's for you. But I will say\lthat you two have something special.\p"
	.string "Come home soon, okay? And bring\n{PARTNER} for dinner.$"

PartnerDecor_Text_Added8:
	.string "MOM put a LOTAD DOLL in your room.$"
