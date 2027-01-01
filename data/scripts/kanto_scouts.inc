@ AQUA and MAGMA scouts in the old KANTO ROCKET cities. They appear after the 2nd KANTO badge and hint at the rumors
@ about ROCKET's return. They leave for good after the Hoenn finale (FLAG_GIOVANNI_FINAL_DONE).
@ Their bosses were beaten by the partner (see the beat sheet), so they scout instead of fighting.

KantoScout_UpdateViridian::
	goto_if_unset FLAG_BADGE10_GET, KantoScout_HideViridian
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, KantoScout_HideViridian
	clearflag FLAG_HIDE_KANTO_SCOUT_VIRIDIAN
	return

KantoScout_HideViridian::
	setflag FLAG_HIDE_KANTO_SCOUT_VIRIDIAN
	return

KantoScout_UpdateSaffron::
	goto_if_unset FLAG_BADGE10_GET, KantoScout_HideSaffron
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, KantoScout_HideSaffron
	clearflag FLAG_HIDE_KANTO_SCOUT_SAFFRON
	return

KantoScout_HideSaffron::
	setflag FLAG_HIDE_KANTO_SCOUT_SAFFRON
	return

KantoScout_UpdateLavender::
	goto_if_unset FLAG_BADGE10_GET, KantoScout_HideLavender
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, KantoScout_HideLavender
	clearflag FLAG_HIDE_KANTO_SCOUT_LAVENDER
	return

KantoScout_HideLavender::
	setflag FLAG_HIDE_KANTO_SCOUT_LAVENDER
	return

KantoScout_UpdateCeladon::
	goto_if_unset FLAG_BADGE10_GET, KantoScout_HideCeladon
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, KantoScout_HideCeladon
	clearflag FLAG_HIDE_KANTO_SCOUT_CELADON
	return

KantoScout_HideCeladon::
	setflag FLAG_HIDE_KANTO_SCOUT_CELADON
	return

KantoScout_EventScript_Viridian::
	msgbox KantoScout_Text_Viridian, MSGBOX_NPC
	end

KantoScout_Text_Viridian:
	.string "I'm not here to fight, kid. The\n"
	.string "boss told us to stay out of trouble\l"
	.string "after that PETALBURG kid beat us.\p"
	.string "He sent me to VIRIDIAN instead. Rumor\n"
	.string "is TEAM ROCKET's last boss used to run\l"
	.string "the GYM here. Nobody will say who.\p"
	.string "The GYM has been shut for years, and\n"
	.string "then a kid like you reopens it.\l"
	.string "Funny how that works.$"

KantoScout_EventScript_Saffron::
	msgbox KantoScout_Text_Saffron, MSGBOX_NPC
	end

KantoScout_Text_Saffron:
	.string "TEAM AQUA is on a quiet job. We're\n"
	.string "just looking around this city.\p"
	.string "TEAM ROCKET held this whole city once,\n"
	.string "and what they did here still makes\l"
	.string "our bosses nervous.\p"
	.string "The MAGMA people are poking around\n"
	.string "KANTO too. We agreed not to fight\l"
	.string "over it. Hard to believe, I know.$"

KantoScout_EventScript_Lavender::
	msgbox KantoScout_Text_Lavender, MSGBOX_NPC
	end

KantoScout_Text_Lavender:
	.string "The POKéMON TOWER here was ROCKET's\n"
	.string "worst crime. Ask anyone in town.\p"
	.string "I've heard rumors that ROCKET's boss\n"
	.string "is gathering a crew again. Ships that\l"
	.string "sail at night. Supplies that vanish.\p"
	.string "Our boss MAXIE wants to know what's\n"
	.string "coming. After losing to that kid from\l"
	.string "PETALBURG, he's afraid of surprises.$"

KantoScout_EventScript_Celadon::
	msgbox KantoScout_Text_Celadon, MSGBOX_NPC
	end

KantoScout_Text_Celadon:
	.string "This GAME CORNER used to be a front\n"
	.string "for TEAM ROCKET. I have been asking\l"
	.string "around about it.\p"
	.string "Word is that the KANTO ROCKET went\n"
	.string "quiet, and that is what worries me.\l"
	.string "Quiet means they're planning.\p"
	.string "Our boss ARCHIE once dreamed of big\n"
	.string "plans too. Look where it got us.\l"
	.string "Never mind. I didn't say that.$"

