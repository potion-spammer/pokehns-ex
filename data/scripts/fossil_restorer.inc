@ The Fossil Restorer (SINJOH RUINS temple). Restores the fossils the ALPH lab cannot (Gen 4-6 and Gen 8 fossils).
@ Fossil gifts come with each region clear: tier 2 gives that region's Gen 4/5/6 pair, tier 3 gives Gen 8 fossils.

FossilRestorer_EventScript_Main::
	lock
	faceplayer
	goto_if_set FLAG_FOSSIL_RESTORER_MET, FossilRestorer_Gifts
	msgbox FossilRestorer_Text_Intro, MSGBOX_DEFAULT
	setflag FLAG_FOSSIL_RESTORER_MET

FossilRestorer_Gifts::
	goto_if_set FLAG_FOSSIL_GIFT_J2, FossilRestorer_SkipJ2
	goto_if_unset FLAG_TIER2_CLEAR_JOHTO, FossilRestorer_SkipJ2
	goto FossilRestorer_GiveJ2

FossilRestorer_SkipJ2::
	goto_if_set FLAG_FOSSIL_GIFT_K2, FossilRestorer_SkipK2
	goto_if_unset FLAG_TIER2_CLEAR_KANTO, FossilRestorer_SkipK2
	goto FossilRestorer_GiveK2

FossilRestorer_SkipK2::
	goto_if_set FLAG_FOSSIL_GIFT_H2, FossilRestorer_SkipH2
	goto_if_unset FLAG_TIER2_CLEAR_HOENN, FossilRestorer_SkipH2
	goto FossilRestorer_GiveH2

FossilRestorer_SkipH2::
	goto_if_set FLAG_FOSSIL_GIFT_J3, FossilRestorer_SkipJ3
	goto_if_unset FLAG_TIER3_CLEAR_JOHTO, FossilRestorer_SkipJ3
	goto FossilRestorer_GiveJ3

FossilRestorer_SkipJ3::
	goto_if_set FLAG_FOSSIL_GIFT_K3, FossilRestorer_SkipK3
	goto_if_unset FLAG_TIER3_CLEAR_KANTO, FossilRestorer_SkipK3
	goto FossilRestorer_GiveK3

FossilRestorer_SkipK3::
	goto_if_set FLAG_FOSSIL_GIFT_H3, FossilRestorer_SkipH3
	goto_if_unset FLAG_TIER3_CLEAR_HOENN, FossilRestorer_SkipH3
	goto FossilRestorer_GiveH3

FossilRestorer_SkipH3::
	goto FossilRestorer_Revive

FossilRestorer_GiveJ2::
	msgbox FossilRestorer_Text_Found, MSGBOX_DEFAULT
	checkitemspace ITEM_SKULL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_SKULL_FOSSIL
	checkitemspace ITEM_ARMOR_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_ARMOR_FOSSIL
	playfanfare MUS_OBTAIN_ITEM
	msgbox FossilRestorer_Text_Gave, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_FOSSIL_GIFT_J2
	goto FossilRestorer_Gifts

FossilRestorer_GiveK2::
	msgbox FossilRestorer_Text_Found, MSGBOX_DEFAULT
	checkitemspace ITEM_COVER_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_COVER_FOSSIL
	checkitemspace ITEM_PLUME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_PLUME_FOSSIL
	playfanfare MUS_OBTAIN_ITEM
	msgbox FossilRestorer_Text_Gave, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_FOSSIL_GIFT_K2
	goto FossilRestorer_Gifts

FossilRestorer_GiveH2::
	msgbox FossilRestorer_Text_Found, MSGBOX_DEFAULT
	checkitemspace ITEM_JAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_JAW_FOSSIL
	checkitemspace ITEM_SAIL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_SAIL_FOSSIL
	playfanfare MUS_OBTAIN_ITEM
	msgbox FossilRestorer_Text_Gave, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_FOSSIL_GIFT_H2
	goto FossilRestorer_Gifts

FossilRestorer_GiveJ3::
	msgbox FossilRestorer_Text_Found, MSGBOX_DEFAULT
	checkitemspace ITEM_FOSSILIZED_BIRD
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_BIRD
	checkitemspace ITEM_FOSSILIZED_DRAKE
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_DRAKE
	playfanfare MUS_OBTAIN_ITEM
	msgbox FossilRestorer_Text_Gave, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_FOSSIL_GIFT_J3
	goto FossilRestorer_Gifts

FossilRestorer_GiveK3::
	msgbox FossilRestorer_Text_Found, MSGBOX_DEFAULT
	checkitemspace ITEM_FOSSILIZED_FISH
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_FISH
	checkitemspace ITEM_FOSSILIZED_DINO
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_DINO
	playfanfare MUS_OBTAIN_ITEM
	msgbox FossilRestorer_Text_Gave, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_FOSSIL_GIFT_K3
	goto FossilRestorer_Gifts

FossilRestorer_GiveH3::
	msgbox FossilRestorer_Text_Found, MSGBOX_DEFAULT
	checkitemspace ITEM_FOSSILIZED_BIRD
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_BIRD
	checkitemspace ITEM_FOSSILIZED_FISH
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_FISH
	checkitemspace ITEM_FOSSILIZED_DRAKE
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_DRAKE
	checkitemspace ITEM_FOSSILIZED_DINO
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoRoom
	additem ITEM_FOSSILIZED_DINO
	playfanfare MUS_OBTAIN_ITEM
	msgbox FossilRestorer_Text_Gave, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_FOSSIL_GIFT_H3
	goto FossilRestorer_Gifts

FossilRestorer_NoRoom::
	msgbox FossilRestorer_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

FossilRestorer_Revive::
	checkitem ITEM_SKULL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoS0
	bufferspeciesname STR_VAR_1, SPECIES_CRANIDOS
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoS0

FossilRestorer_NoS0::
	checkitem ITEM_ARMOR_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoS1
	bufferspeciesname STR_VAR_1, SPECIES_SHIELDON
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoS1

FossilRestorer_NoS1::
	checkitem ITEM_COVER_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoS2
	bufferspeciesname STR_VAR_1, SPECIES_TIRTOUGA
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoS2

FossilRestorer_NoS2::
	checkitem ITEM_PLUME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoS3
	bufferspeciesname STR_VAR_1, SPECIES_ARCHEN
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoS3

FossilRestorer_NoS3::
	checkitem ITEM_JAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoS4
	bufferspeciesname STR_VAR_1, SPECIES_TYRUNT
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoS4

FossilRestorer_NoS4::
	checkitem ITEM_SAIL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoS5
	bufferspeciesname STR_VAR_1, SPECIES_AMAURA
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoS5

FossilRestorer_NoS5::
	checkitem ITEM_FOSSILIZED_BIRD
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC0
	checkitem ITEM_FOSSILIZED_DRAKE
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC0
	bufferspeciesname STR_VAR_1, SPECIES_DRACOZOLT
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoC0

FossilRestorer_NoC0::
	checkitem ITEM_FOSSILIZED_BIRD
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC1
	checkitem ITEM_FOSSILIZED_DINO
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC1
	bufferspeciesname STR_VAR_1, SPECIES_ARCTOZOLT
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoC1

FossilRestorer_NoC1::
	checkitem ITEM_FOSSILIZED_FISH
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC2
	checkitem ITEM_FOSSILIZED_DRAKE
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC2
	bufferspeciesname STR_VAR_1, SPECIES_DRACOVISH
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoC2

FossilRestorer_NoC2::
	checkitem ITEM_FOSSILIZED_FISH
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC3
	checkitem ITEM_FOSSILIZED_DINO
	goto_if_eq VAR_RESULT, FALSE, FossilRestorer_NoC3
	bufferspeciesname STR_VAR_1, SPECIES_ARCTOVISH
	msgbox FossilRestorer_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FossilRestorer_DoC3

FossilRestorer_NoC3::
	msgbox FossilRestorer_Text_Nothing, MSGBOX_DEFAULT
	release
	end

FossilRestorer_DoS0::
	removeitem ITEM_SKULL_FOSSIL
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CRANIDOS
	givemon SPECIES_CRANIDOS, 20
	bufferspeciesname STR_VAR_2, SPECIES_CRANIDOS
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoS0_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoS0_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoS0_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoS0_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoS1::
	removeitem ITEM_ARMOR_FOSSIL
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_SHIELDON
	givemon SPECIES_SHIELDON, 20
	bufferspeciesname STR_VAR_2, SPECIES_SHIELDON
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoS1_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoS1_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoS1_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoS1_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoS2::
	removeitem ITEM_COVER_FOSSIL
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TIRTOUGA
	givemon SPECIES_TIRTOUGA, 20
	bufferspeciesname STR_VAR_2, SPECIES_TIRTOUGA
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoS2_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoS2_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoS2_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoS2_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoS3::
	removeitem ITEM_PLUME_FOSSIL
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ARCHEN
	givemon SPECIES_ARCHEN, 20
	bufferspeciesname STR_VAR_2, SPECIES_ARCHEN
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoS3_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoS3_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoS3_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoS3_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoS4::
	removeitem ITEM_JAW_FOSSIL
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TYRUNT
	givemon SPECIES_TYRUNT, 20
	bufferspeciesname STR_VAR_2, SPECIES_TYRUNT
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoS4_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoS4_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoS4_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoS4_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoS5::
	removeitem ITEM_SAIL_FOSSIL
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_AMAURA
	givemon SPECIES_AMAURA, 20
	bufferspeciesname STR_VAR_2, SPECIES_AMAURA
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoS5_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoS5_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoS5_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoS5_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoC0::
	removeitem ITEM_FOSSILIZED_BIRD
	removeitem ITEM_FOSSILIZED_DRAKE
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_DRACOZOLT
	givemon SPECIES_DRACOZOLT, 20
	bufferspeciesname STR_VAR_2, SPECIES_DRACOZOLT
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoC0_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoC0_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoC0_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoC0_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoC1::
	removeitem ITEM_FOSSILIZED_BIRD
	removeitem ITEM_FOSSILIZED_DINO
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ARCTOZOLT
	givemon SPECIES_ARCTOZOLT, 20
	bufferspeciesname STR_VAR_2, SPECIES_ARCTOZOLT
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoC1_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoC1_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoC1_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoC1_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoC2::
	removeitem ITEM_FOSSILIZED_FISH
	removeitem ITEM_FOSSILIZED_DRAKE
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_DRACOVISH
	givemon SPECIES_DRACOVISH, 20
	bufferspeciesname STR_VAR_2, SPECIES_DRACOVISH
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoC2_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoC2_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoC2_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoC2_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_DoC3::
	removeitem ITEM_FOSSILIZED_FISH
	removeitem ITEM_FOSSILIZED_DINO
	msgbox FossilRestorer_Text_Working, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ARCTOVISH
	givemon SPECIES_ARCTOVISH, 20
	bufferspeciesname STR_VAR_2, SPECIES_ARCTOVISH
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRestorer_DoC3_Party
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRestorer_DoC3_PC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRestorer_DoC3_Party::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	goto FossilRestorer_Revive

FossilRestorer_DoC3_PC::
	playfanfare MUS_OBTAIN_ITEM
	message FossilRestorer_Text_Received
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto FossilRestorer_Revive

FossilRestorer_Text_Intro:
	.string "I restore the old fossils that the\n"
	.string "ALPH researchers cannot handle.\p"
	.string "Each time you clear a region anew,\n"
	.string "the ruins give up more of them.\p"
	.string "Bring me what you find, and I will\n"
	.string "bring it back to life.$"

FossilRestorer_Text_Found:
	.string "Ah! The ruins have given up new\n"
	.string "fossils since your last visit.$"

FossilRestorer_Text_Gave:
	.string "{PLAYER} received new fossils from\n"
	.string "the RESTORER.$"

FossilRestorer_Text_NoRoom:
	.string "Your BAG is full.\n"
	.string "Make room and come back to me.$"

FossilRestorer_Text_Offer:
	.string "Shall I bring {STR_VAR_1} back to life?$"

FossilRestorer_Text_Working:
	.string "Wonderful! Let me work on it.\p"
	.string "…… …… ……\p"
	.string "It is done!$"

FossilRestorer_Text_Received:
	.string "{PLAYER} received {STR_VAR_2}!$"

FossilRestorer_Text_Nothing:
	.string "Bring me a fossil whenever you find\n"
	.string "one. Two halves make a strange one!$"
