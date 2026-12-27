Common_EventScript_SetGymTrainers::
	switch VAR_0x8008
	case 1, RustboroCity_Gym_SetGymTrainers
	case 2, DewfordTown_Gym_SetGymTrainers
	case 3, MauvilleCity_Gym_SetGymTrainers
	case 4, LavaridgeTown_Gym_SetGymTrainers
	case 5, PetalburgCity_Gym_SetGymTrainers
	case 6, FortreeCity_Gym_SetGymTrainers
	case 7, MossdeepCity_Gym_SetGymTrainers
	case 8, SootopolisCity_Gym_SetGymTrainers
	end
	
Common_EventScript_SetGymTrainers_Frlg::
	switch VAR_0x8008
	case 1, EventScript_SetPewterGymTrainers
	case 2, EventScript_SetCeruleanGymTrainers
	case 3, EventScript_SetVermilionGymTrainers
	case 4, EventScript_SetCeladonGymTrainers
	case 5, EventScript_SetFuchsiaGymTrainers
	case 6, EventScript_SetSaffronGymTrainers
	case 7, EventScript_SetCinnabarGymTrainers
	case 8, EventScript_SetViridianGymTrainers
	end

RustboroCity_Gym_SetGymTrainers::
	settrainerflag TRAINER_JOSH
	settrainerflag TRAINER_TOMMY
	settrainerflag TRAINER_MARC
	return

DewfordTown_Gym_SetGymTrainers::
	settrainerflag TRAINER_TAKAO
	settrainerflag TRAINER_JOCELYN
	settrainerflag TRAINER_LAURA
	settrainerflag TRAINER_BRENDEN
	settrainerflag TRAINER_CRISTIAN
	settrainerflag TRAINER_LILITH
	return

MauvilleCity_Gym_SetGymTrainers::
	settrainerflag TRAINER_KIRK
	settrainerflag TRAINER_SHAWN
	settrainerflag TRAINER_BEN
	settrainerflag TRAINER_VIVIAN
	settrainerflag TRAINER_ANGELO
	return

LavaridgeTown_Gym_SetGymTrainers::
	settrainerflag TRAINER_COLE
	settrainerflag TRAINER_AXLE
	settrainerflag TRAINER_KEEGAN
	settrainerflag TRAINER_GERALD
	settrainerflag TRAINER_DANIELLE
	settrainerflag TRAINER_JACE
	settrainerflag TRAINER_JEFF
	settrainerflag TRAINER_ELI
	return

PetalburgCity_Gym_SetGymTrainers::
	settrainerflag TRAINER_RANDALL
	settrainerflag TRAINER_PARKER
	settrainerflag TRAINER_GEORGE
	settrainerflag TRAINER_BERKE
	settrainerflag TRAINER_MARY
	settrainerflag TRAINER_ALEXIA
	settrainerflag TRAINER_JODY
	return

FortreeCity_Gym_SetGymTrainers::
	settrainerflag TRAINER_JARED
	settrainerflag TRAINER_FLINT
	settrainerflag TRAINER_ASHLEY
	settrainerflag TRAINER_EDWARDO
	settrainerflag TRAINER_HUMBERTO
	settrainerflag TRAINER_DARIUS
	return

MossdeepCity_Gym_SetGymTrainers::
	settrainerflag TRAINER_PRESTON
	settrainerflag TRAINER_VIRGIL
	settrainerflag TRAINER_BLAKE
	settrainerflag TRAINER_HANNAH
	settrainerflag TRAINER_SAMANTHA
	settrainerflag TRAINER_MAURA
	settrainerflag TRAINER_SYLVIA
	settrainerflag TRAINER_NATE
	settrainerflag TRAINER_KATHLEEN
	settrainerflag TRAINER_CLIFFORD
	settrainerflag TRAINER_MACEY
	settrainerflag TRAINER_NICHOLAS
	return

SootopolisCity_Gym_SetGymTrainers::
	settrainerflag TRAINER_ANDREA
	settrainerflag TRAINER_CRISSY
	settrainerflag TRAINER_BRIANNA
	settrainerflag TRAINER_CONNIE
	settrainerflag TRAINER_BRIDGET
	settrainerflag TRAINER_OLIVIA
	settrainerflag TRAINER_TIFFANY
	settrainerflag TRAINER_BETHANY
	settrainerflag TRAINER_ANNIKA
	settrainerflag TRAINER_DAPHNE
	return

EventScript_SetPewterGymTrainers::
	settrainerflag TRAINER_CAMPER_LIAM
	return

EventScript_SetCeruleanGymTrainers::
	settrainerflag TRAINER_PICNICKER_DIANA
	settrainerflag TRAINER_SWIMMER_MALE_LUIS
	return

EventScript_SetVermilionGymTrainers::
	settrainerflag TRAINER_SAILOR_DWAYNE
	settrainerflag TRAINER_ENGINEER_BAILY
	settrainerflag TRAINER_GENTLEMAN_TUCKER
	return

EventScript_SetCeladonGymTrainers::
	settrainerflag TRAINER_LASS_KAY
	settrainerflag TRAINER_LASS_LISA
	settrainerflag TRAINER_PICNICKER_TINA
	settrainerflag TRAINER_BEAUTY_BRIDGET
	settrainerflag TRAINER_BEAUTY_TAMIA
	settrainerflag TRAINER_BEAUTY_LORI
	settrainerflag TRAINER_COOLTRAINER_MARY
	return

EventScript_SetFuchsiaGymTrainers::
	settrainerflag TRAINER_TAMER_PHIL
	settrainerflag TRAINER_TAMER_EDGAR
	settrainerflag TRAINER_JUGGLER_KIRK
	settrainerflag TRAINER_JUGGLER_SHAWN
	settrainerflag TRAINER_JUGGLER_KAYDEN
	settrainerflag TRAINER_JUGGLER_NATE
	return

EventScript_SetSaffronGymTrainers::
	settrainerflag TRAINER_PSYCHIC_JOHAN
	settrainerflag TRAINER_PSYCHIC_TYRON
	settrainerflag TRAINER_PSYCHIC_CAMERON
	settrainerflag TRAINER_PSYCHIC_PRESTON
	settrainerflag TRAINER_CHANNELER_AMANDA
	settrainerflag TRAINER_CHANNELER_STACY
	settrainerflag TRAINER_CHANNELER_TASHA
	return

EventScript_SetCinnabarGymTrainers::
	settrainerflag TRAINER_SUPER_NERD_ERIK
	settrainerflag TRAINER_SUPER_NERD_AVERY
	settrainerflag TRAINER_SUPER_NERD_DEREK
	settrainerflag TRAINER_SUPER_NERD_ZAC
	settrainerflag TRAINER_BURGLAR_QUINN
	settrainerflag TRAINER_BURGLAR_RAMON
	settrainerflag TRAINER_BURGLAR_DUSTY
	return

EventScript_SetViridianGymTrainers::
	settrainerflag TRAINER_TAMER_JASON
	settrainerflag TRAINER_TAMER_COLE
	settrainerflag TRAINER_BLACK_BELT_ATSUSHI
	settrainerflag TRAINER_BLACK_BELT_KIYO
	settrainerflag TRAINER_BLACK_BELT_TAKASHI
	settrainerflag TRAINER_COOLTRAINER_SAMUEL
	settrainerflag TRAINER_COOLTRAINER_YUJI
	settrainerflag TRAINER_COOLTRAINER_WARREN
	return

Common_EventScript_SetGymTrainers_hns::
	switch VAR_0x8008
	case 1, VioletCity_Gym_SetGymTrainers_hns
	case 2, AzaleaTown_Gym_SetGymTrainers_hns
	case 3, GoldenrodCity_Gym_SetGymTrainers_hns
	case 4, EcruteakCity_Gym_SetGymTrainers_hns
	case 5, CianwoodCity_Gym_SetGymTrainers_hns
	case 6, OlivineCity_Gym_SetGymTrainers_hns
	case 7, MahoganyTown_Gym_SetGymTrainers_hns
	case 8, BlackthornCity_Gym_SetGymTrainers_hns
	case 9, PewterCity_Gym_SetGymTrainers_hns
	case 10, CeruleanCity_Gym_SetGymTrainers_hns
	case 11, VermilionCity_Gym_SetGymTrainers_hns
	case 12, CeladonCity_Gym_SetGymTrainers_hns
	case 13, SaffronCity_Gym_SetGymTrainers_hns
	case 14, FuchsiaCity_Gym_SetGymTrainers_hns
	case 15, CinnabarIsland_Gym_SetGymTrainers_hns
	case 16, ViridianCity_Gym_SetGymTrainers_hns
	end

VioletCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_ROD_HNS
	settrainerflag TRAINER_ABE_HNS
	return

AzaleaTown_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_BENNY_HNS
	settrainerflag TRAINER_AL_HNS
	settrainerflag TRAINER_JOSH_HNS
	settrainerflag TRAINER_AMY_AND_MAY_HNS
	return

GoldenrodCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_CARRIE_HNS
	settrainerflag TRAINER_BRIDGET_HNS
	settrainerflag TRAINER_VICTORIA_HNS
	settrainerflag TRAINER_SAMANTHA_HNS
	return

EcruteakCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_JEFFREY_HNS
	settrainerflag TRAINER_PING_HNS
	settrainerflag TRAINER_MARTHA_HNS
	settrainerflag TRAINER_GRACE_HNS
	return

CianwoodCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_YOSHI_HNS
	settrainerflag TRAINER_LAO_HNS
	settrainerflag TRAINER_NOB_HNS
	settrainerflag TRAINER_LUNG_HNS
	return

OlivineCity_Gym_SetGymTrainers_hns::
	return

MahoganyTown_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_ROXANNE_HNS
	settrainerflag TRAINER_RONALD_HNS
	settrainerflag TRAINER_CLARISSA_HNS
	settrainerflag TRAINER_BRAD_HNS
	settrainerflag TRAINER_DOUGLAS_HNS
	return

BlackthornCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_MIKE_HNS
	settrainerflag TRAINER_PAUL_HNS
	settrainerflag TRAINER_LOLA_HNS
	settrainerflag TRAINER_CODY_HNS
	settrainerflag TRAINER_FRAN_HNS
	return

PewterCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_JERRY_HNS
	return

CeruleanCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_DIANA_HNS
	settrainerflag TRAINER_BRIANA_HNS
	settrainerflag TRAINER_PARKER_HNS
	return

VermilionCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_GREGORY_HNS
	settrainerflag TRAINER_VINCENT_HNS
	settrainerflag TRAINER_HORTON_HNS
	return

CeladonCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_MICHELLE_HNS
	settrainerflag TRAINER_TANYA_HNS
	settrainerflag TRAINER_JULIA_HNS
	settrainerflag TRAINER_JO_AND_ZOE_HNS
	return

SaffronCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_REBECCA_HNS
	settrainerflag TRAINER_FRANKLIN_HNS
	settrainerflag TRAINER_DORIS_HNS
	settrainerflag TRAINER_JARED_HNS
	return

FuchsiaCity_Gym_SetGymTrainers_hns::
	settrainerflag TRAINER_ALICE_HNS
	settrainerflag TRAINER_LINDA_HNS
	settrainerflag TRAINER_CINDY_HNS
	settrainerflag TRAINER_BARRY_HNS
	return

CinnabarIsland_Gym_SetGymTrainers_hns::
	return

ViridianCity_Gym_SetGymTrainers_hns::
	return

@ Gym leaders hand out a Mega Stone themed to their GYM along with the badge.
@ Caller sets VAR_0x8004 to the stone's item id. If the bag has no room the stone is skipped, so
@ the badge flow that follows is never interrupted.
@ Before the MEGA RING the badge only holds an unidentified STRANGE STONE (the stone's own 'received' flag stays unset, so
@ the stone is issued for real by Common_EventScript_RevealStrangeStones once Mom hands over the ring).
Common_EventScript_GiveGymMegaStone::
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_GiveStrangeStone
	checkitemspace VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_GiveGymMegaStone_NoRoom
	bufferitemname STR_VAR_1, VAR_0x8004
	msgbox Common_Text_GymMegaStoneFound, MSGBOX_DEFAULT
	call Common_EventScript_MarkMegaStoneReceived
	giveitem VAR_0x8004
	return

Common_EventScript_GiveStrangeStone::
	checkitemspace ITEM_STRANGE_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_GiveStrangeStone_NoRoom
	goto_if_set FLAG_STRANGE_STONE_SEEN, Common_EventScript_GiveStrangeStone_Again
	setflag FLAG_STRANGE_STONE_SEEN
	msgbox Common_Text_StrangeStoneFirst, MSGBOX_DEFAULT
	giveitem ITEM_STRANGE_STONE
	return

Common_EventScript_GiveStrangeStone_Again::
	msgbox Common_Text_StrangeStoneAgain, MSGBOX_DEFAULT
	giveitem ITEM_STRANGE_STONE
	return

Common_EventScript_GiveStrangeStone_NoRoom::
	return

@ Called when the player receives the MEGA RING: every STRANGE STONE turns into the stone its badge was holding.
Common_EventScript_RevealStrangeStones::
	checkitem ITEM_STRANGE_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RevealStrangeStones_End
	msgbox Common_Text_StrangeStonesGlow, MSGBOX_DEFAULT
	closemessage
Common_EventScript_RevealStrangeStones_Remove::
	removeitem ITEM_STRANGE_STONE, 1
	checkitem ITEM_STRANGE_STONE
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_RevealStrangeStones_Remove
	setvar VAR_TEMP_4, 0
	setvar VAR_TEMP_5, 0
	call NewBarkTown_Lab_MegaAssistant_PIDGEOTITE
	call NewBarkTown_Lab_MegaAssistant_SCIZORITE
	call NewBarkTown_Lab_MegaAssistant_KANGASKHANITE
	call NewBarkTown_Lab_MegaAssistant_GENGARITE
	call NewBarkTown_Lab_MegaAssistant_LUCARIONITE
	call NewBarkTown_Lab_MegaAssistant_STEELIXITE
	call NewBarkTown_Lab_MegaAssistant_ABOMASITE
	call NewBarkTown_Lab_MegaAssistant_AERODACTYLITE
	call NewBarkTown_Lab_MegaAssistant_BLASTOISINITE
	call NewBarkTown_Lab_MegaAssistant_AMPHAROSITE
	call NewBarkTown_Lab_MegaAssistant_VENUSAURITE
	call NewBarkTown_Lab_MegaAssistant_ALAKAZITE
	call NewBarkTown_Lab_MegaAssistant_BEEDRILLITE
	call NewBarkTown_Lab_MegaAssistant_CHARIZARDITE_Y
	call NewBarkTown_Lab_MegaAssistant_GARCHOMPITE
	call NewBarkTown_Lab_MegaAssistant_TYRANITARITE
	call NewBarkTown_Lab_MegaAssistant_MEDICHAMITE
	call NewBarkTown_Lab_MegaAssistant_MANECTITE
	call NewBarkTown_Lab_MegaAssistant_CAMERUPTITE
	call NewBarkTown_Lab_MegaAssistant_AUDINITE
	call NewBarkTown_Lab_MegaAssistant_ALTARIANITE
	call NewBarkTown_Lab_MegaAssistant_GARDEVOIRITE
	call NewBarkTown_Lab_MegaAssistant_SWAMPERTITE
	msgbox Common_Text_StrangeStonesRevealed, MSGBOX_DEFAULT
Common_EventScript_RevealStrangeStones_End::
	return

Common_EventScript_GiveGymMegaStone_NoRoom::
	msgbox Common_Text_GymMegaStoneNoRoom, MSGBOX_DEFAULT
	return

Common_Text_StrangeStoneFirst:
	.string "{PLAYER} noticed something odd.\p"
	.string "There is a strange, shiny rock\n"
	.string "encrusted in the BADGE!\p"
	.string "It came loose in {PLAYER}'s hand.\n"
	.string "It hums faintly, as if it is\l"
	.string "waiting for something.$"

Common_Text_StrangeStoneAgain:
	.string "There is another strange, shiny\n"
	.string "rock encrusted in this BADGE!$"

Common_Text_GymMegaStoneFound:
	.string "{PLAYER} found the {STR_VAR_1}\n"
	.string "encrusted in the BADGE!$"

Common_Text_StrangeStonesGlow:
	.string "The STRANGE STONES in {PLAYER}'s BAG\n"
	.string "began to glow!\p"
	.string "Now that the MEGA RING is here,\n"
	.string "they are taking shape...$"

Common_Text_StrangeStonesRevealed:
	.string "The STRANGE STONES have revealed\n"
	.string "their true form: MEGA STONES!$"

Common_Text_GymMegaStone:
	.string "One more thing, {PLAYER}.\p"
	.string "This stone has been kept in the\n"
	.string "care of this GYM.\p"
	.string "I think it belongs with you.$"

Common_Text_GymMegaStoneAfter:
	.string "It carries the spirit of this\n"
	.string "GYM. With a MEGA RING, it may\l"
	.string "answer your bond with a POKéMON.$"

Common_Text_GymMegaStoneNoRoom:
	.string "I wanted to give you a special\n"
	.string "stone, but your BAG is full…\p"
	.string "The assistant at PROF.ELM's LAB\n"
	.string "can give it to you later.$"

@ Sets the 'received' flag for the stone whose item id is in VAR_0x8004.
Common_EventScript_MarkMegaStoneReceived::
	call_if_eq VAR_0x8004, ITEM_PIDGEOTITE, Common_EventScript_MegaStoneFlag_PIDGEOTITE
	call_if_eq VAR_0x8004, ITEM_SCIZORITE, Common_EventScript_MegaStoneFlag_SCIZORITE
	call_if_eq VAR_0x8004, ITEM_KANGASKHANITE, Common_EventScript_MegaStoneFlag_KANGASKHANITE
	call_if_eq VAR_0x8004, ITEM_GENGARITE, Common_EventScript_MegaStoneFlag_GENGARITE
	call_if_eq VAR_0x8004, ITEM_LUCARIONITE, Common_EventScript_MegaStoneFlag_LUCARIONITE
	call_if_eq VAR_0x8004, ITEM_STEELIXITE, Common_EventScript_MegaStoneFlag_STEELIXITE
	call_if_eq VAR_0x8004, ITEM_ABOMASITE, Common_EventScript_MegaStoneFlag_ABOMASITE
	call_if_eq VAR_0x8004, ITEM_AERODACTYLITE, Common_EventScript_MegaStoneFlag_AERODACTYLITE
	call_if_eq VAR_0x8004, ITEM_BLASTOISINITE, Common_EventScript_MegaStoneFlag_BLASTOISINITE
	call_if_eq VAR_0x8004, ITEM_AMPHAROSITE, Common_EventScript_MegaStoneFlag_AMPHAROSITE
	call_if_eq VAR_0x8004, ITEM_VENUSAURITE, Common_EventScript_MegaStoneFlag_VENUSAURITE
	call_if_eq VAR_0x8004, ITEM_ALAKAZITE, Common_EventScript_MegaStoneFlag_ALAKAZITE
	call_if_eq VAR_0x8004, ITEM_BEEDRILLITE, Common_EventScript_MegaStoneFlag_BEEDRILLITE
	call_if_eq VAR_0x8004, ITEM_CHARIZARDITE_Y, Common_EventScript_MegaStoneFlag_CHARIZARDITE_Y
	call_if_eq VAR_0x8004, ITEM_GARCHOMPITE, Common_EventScript_MegaStoneFlag_GARCHOMPITE
	call_if_eq VAR_0x8004, ITEM_TYRANITARITE, Common_EventScript_MegaStoneFlag_TYRANITARITE
	call_if_eq VAR_0x8004, ITEM_MEDICHAMITE, Common_EventScript_MegaStoneFlag_MEDICHAMITE
	call_if_eq VAR_0x8004, ITEM_MANECTITE, Common_EventScript_MegaStoneFlag_MANECTITE
	call_if_eq VAR_0x8004, ITEM_CAMERUPTITE, Common_EventScript_MegaStoneFlag_CAMERUPTITE
	call_if_eq VAR_0x8004, ITEM_AUDINITE, Common_EventScript_MegaStoneFlag_AUDINITE
	call_if_eq VAR_0x8004, ITEM_ALTARIANITE, Common_EventScript_MegaStoneFlag_ALTARIANITE
	call_if_eq VAR_0x8004, ITEM_GARDEVOIRITE, Common_EventScript_MegaStoneFlag_GARDEVOIRITE
	call_if_eq VAR_0x8004, ITEM_SWAMPERTITE, Common_EventScript_MegaStoneFlag_SWAMPERTITE
	return

Common_EventScript_MegaStoneFlag_PIDGEOTITE::
	setflag FLAG_MEGA_STONE_PIDGEOTITE
	return

Common_EventScript_MegaStoneFlag_SCIZORITE::
	setflag FLAG_MEGA_STONE_SCIZORITE
	return

Common_EventScript_MegaStoneFlag_KANGASKHANITE::
	setflag FLAG_MEGA_STONE_KANGASKHANITE
	return

Common_EventScript_MegaStoneFlag_GENGARITE::
	setflag FLAG_MEGA_STONE_GENGARITE
	return

Common_EventScript_MegaStoneFlag_LUCARIONITE::
	setflag FLAG_MEGA_STONE_LUCARIONITE
	return

Common_EventScript_MegaStoneFlag_STEELIXITE::
	setflag FLAG_MEGA_STONE_STEELIXITE
	return

Common_EventScript_MegaStoneFlag_ABOMASITE::
	setflag FLAG_MEGA_STONE_ABOMASITE
	return

Common_EventScript_MegaStoneFlag_AERODACTYLITE::
	setflag FLAG_MEGA_STONE_AERODACTYLITE
	return

Common_EventScript_MegaStoneFlag_BLASTOISINITE::
	setflag FLAG_MEGA_STONE_BLASTOISINITE
	return

Common_EventScript_MegaStoneFlag_AMPHAROSITE::
	setflag FLAG_MEGA_STONE_AMPHAROSITE
	return

Common_EventScript_MegaStoneFlag_VENUSAURITE::
	setflag FLAG_MEGA_STONE_VENUSAURITE
	return

Common_EventScript_MegaStoneFlag_ALAKAZITE::
	setflag FLAG_MEGA_STONE_ALAKAZITE
	return

Common_EventScript_MegaStoneFlag_BEEDRILLITE::
	setflag FLAG_MEGA_STONE_BEEDRILLITE
	return

Common_EventScript_MegaStoneFlag_CHARIZARDITE_Y::
	setflag FLAG_MEGA_STONE_CHARIZARDITE_Y
	return

Common_EventScript_MegaStoneFlag_GARCHOMPITE::
	setflag FLAG_MEGA_STONE_GARCHOMPITE
	return

Common_EventScript_MegaStoneFlag_TYRANITARITE::
	setflag FLAG_MEGA_STONE_TYRANITARITE
	return

Common_EventScript_MegaStoneFlag_MEDICHAMITE::
	setflag FLAG_MEGA_STONE_MEDICHAMITE
	return

Common_EventScript_MegaStoneFlag_MANECTITE::
	setflag FLAG_MEGA_STONE_MANECTITE
	return

Common_EventScript_MegaStoneFlag_CAMERUPTITE::
	setflag FLAG_MEGA_STONE_CAMERUPTITE
	return

Common_EventScript_MegaStoneFlag_AUDINITE::
	setflag FLAG_MEGA_STONE_AUDINITE
	return

Common_EventScript_MegaStoneFlag_ALTARIANITE::
	setflag FLAG_MEGA_STONE_ALTARIANITE
	return

Common_EventScript_MegaStoneFlag_GARDEVOIRITE::
	setflag FLAG_MEGA_STONE_GARDEVOIRITE
	return

Common_EventScript_MegaStoneFlag_SWAMPERTITE::
	setflag FLAG_MEGA_STONE_SWAMPERTITE
	return

