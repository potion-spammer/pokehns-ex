@ The Keeper of the Legends (SINJOH RUINS temple). Each realm opens when its region has been cleared again:
@   SINNOH = JOHTO at tier 2, UNOVA = KANTO at tier 2, KALOS = HOENN at tier 2,
@   ALOLA = JOHTO at tier 3, GALAR = KANTO at tier 3, PALDEA = HOENN at tier 3.
@ The Keeper offers every legendary of the realm that is not yet in the POKeDEX as caught, one after another. A legend
@ that faints or flees can be faced again.

LegendHub_EventScript_Keeper::
	lock
	faceplayer
	goto_if_set FLAG_LEGEND_KEEPER_MET, LegendHub_Menu
	msgbox LegendHub_Text_Intro, MSGBOX_DEFAULT
	setflag FLAG_LEGEND_KEEPER_MET

LegendHub_Menu::
	special LegendHub_GiveCaughtGifts
	goto_if_eq VAR_RESULT, 0, LegendHub_NoGifts
	buffernumberstring STR_VAR_1, VAR_RESULT
	playfanfare MUS_OBTAIN_ITEM
	msgbox LegendHub_Text_Gifts, MSGBOX_DEFAULT
	waitfanfare

LegendHub_NoGifts::
	setvar VAR_0x8004, SPECIES_MANAPHY
	special LegendHub_HasCaught
	goto_if_eq VAR_RESULT, FALSE, LegendHub_NoPhione
	goto_if_set FLAG_PHIONE_GIVEN, LegendHub_NoPhione
	givemon SPECIES_PHIONE, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LegendHub_PhioneOk
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LegendHub_PhioneOk
	msgbox LegendHub_Text_NoRoomMon, MSGBOX_DEFAULT
	goto LegendHub_NoPhione

LegendHub_PhioneOk::
	setflag FLAG_PHIONE_GIVEN
	playfanfare MUS_OBTAIN_ITEM
	msgbox LegendHub_Text_Phione, MSGBOX_DEFAULT
	waitfanfare

LegendHub_NoPhione::
	setvar VAR_0x8004, SPECIES_KUBFU
	special LegendHub_HasCaught
	goto_if_eq VAR_RESULT, FALSE, LegendHub_AfterGifts
	goto_if_set FLAG_KUBFU2_GIVEN, LegendHub_AfterGifts
	givemon SPECIES_KUBFU, 70
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LegendHub_KubfuOk
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LegendHub_KubfuOk
	msgbox LegendHub_Text_NoRoomMon, MSGBOX_DEFAULT
	goto LegendHub_AfterGifts

LegendHub_KubfuOk::
	setflag FLAG_KUBFU2_GIVEN
	playfanfare MUS_OBTAIN_ITEM
	msgbox LegendHub_Text_Kubfu, MSGBOX_DEFAULT
	waitfanfare

LegendHub_AfterGifts::
	message LegendHub_Text_WhichRealm
	waitmessage
	multichoice 17, 0, MULTI_LEGEND_REALMS_HNS, FALSE
	switch VAR_RESULT
	case 0, LegendHub_Realm4
	case 1, LegendHub_Realm5
	case 2, LegendHub_Realm6
	case 3, LegendHub_Realm7
	case 4, LegendHub_Realm8
	case 5, LegendHub_Realm9
	case 6, LegendHub_Exit
	case MULTI_B_PRESSED, LegendHub_Exit
	end

LegendHub_Realm4::
	setvar VAR_0x8004, 4
	goto LegendHub_Realm

LegendHub_Realm5::
	setvar VAR_0x8004, 5
	goto LegendHub_Realm

LegendHub_Realm6::
	setvar VAR_0x8004, 6
	goto LegendHub_Realm

LegendHub_Realm7::
	setvar VAR_0x8004, 7
	goto LegendHub_Realm

LegendHub_Realm8::
	setvar VAR_0x8004, 8
	goto LegendHub_Realm

LegendHub_Realm9::
	setvar VAR_0x8004, 9
	goto LegendHub_Realm

LegendHub_Realm::
	special LegendHub_IsGenUnlocked
	goto_if_eq VAR_RESULT, TRUE, LegendHub_RealmOpen
	goto_if_eq VAR_0x8004, 4, LegendHub_Sealed4
	goto_if_eq VAR_0x8004, 5, LegendHub_Sealed5
	goto_if_eq VAR_0x8004, 6, LegendHub_Sealed6
	goto_if_eq VAR_0x8004, 7, LegendHub_Sealed7
	goto_if_eq VAR_0x8004, 8, LegendHub_Sealed8
	goto LegendHub_Sealed9

LegendHub_Sealed4::
	msgbox LegendHub_Text_Sealed4, MSGBOX_DEFAULT
	goto LegendHub_Menu

LegendHub_Sealed5::
	msgbox LegendHub_Text_Sealed5, MSGBOX_DEFAULT
	goto LegendHub_Menu

LegendHub_Sealed6::
	msgbox LegendHub_Text_Sealed6, MSGBOX_DEFAULT
	goto LegendHub_Menu

LegendHub_Sealed7::
	msgbox LegendHub_Text_Sealed7, MSGBOX_DEFAULT
	goto LegendHub_Menu

LegendHub_Sealed8::
	msgbox LegendHub_Text_Sealed8, MSGBOX_DEFAULT
	goto LegendHub_Menu

LegendHub_Sealed9::
	msgbox LegendHub_Text_Sealed9, MSGBOX_DEFAULT
	goto LegendHub_Menu

LegendHub_RealmOpen::
	setvar VAR_0x8005, 0
	setvar VAR_0x8009, 0

LegendHub_Next::
	special LegendHub_NextUncaught
	copyvar VAR_0x8006, VAR_RESULT
	goto_if_eq VAR_0x8006, SPECIES_NONE, LegendHub_AllMet
	bufferspeciesname STR_VAR_1, VAR_0x8006
	msgbox LegendHub_Text_Stirs, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LegendHub_Face
	addvar VAR_0x8009, 1
	goto_if_lt VAR_0x8009, 4, LegendHub_Next
	msgbox LegendHub_Text_SeekNoMore, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LegendHub_Menu
	setvar VAR_0x8009, 0
	goto LegendHub_Next

LegendHub_AllMet::
	msgbox LegendHub_Text_AllMet, MSGBOX_DEFAULT
	goto LegendHub_Menu

LegendHub_Face::
	msgbox LegendHub_Text_Face, MSGBOX_DEFAULT
	closemessage
	special LegendHub_PrepareBattle
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, LegendHub_Caught
	msgbox LegendHub_Text_Faded, MSGBOX_DEFAULT
	release
	end

LegendHub_Caught::
	msgbox LegendHub_Text_Caught, MSGBOX_DEFAULT
	release
	end

LegendHub_Exit::
	msgbox LegendHub_Text_Farewell, MSGBOX_DEFAULT
	release
	end

LegendHub_Text_Intro:
	.string "I am the KEEPER OF THE LEGENDS.\p"
	.string "Far beyond JOHTO, KANTO and HOENN,\n"
	.string "other lands keep their own great\l"
	.string "POKéMON. Their paths open to those\l"
	.string "who have proven themselves in every\l"
	.string "GYM, again and again.\p"
	.string "Prove it, and I will call them to\n"
	.string "this temple for you.$"

LegendHub_Text_WhichRealm:
	.string "Whose legends do you wish to face?$"

LegendHub_Text_Sealed4:
	.string "The path to SINNOH is still sealed.\p"
	.string "Defeat all eight JOHTO GYM LEADERS\n"
	.string "again, when the gyms reopen.$"

LegendHub_Text_Sealed5:
	.string "The path to UNOVA is still sealed.\p"
	.string "Defeat all eight KANTO GYM LEADERS\n"
	.string "again, when the gyms reopen.$"

LegendHub_Text_Sealed6:
	.string "The path to KALOS is still sealed.\p"
	.string "Defeat all eight HOENN GYM LEADERS\n"
	.string "again, when the gyms reopen.$"

LegendHub_Text_Sealed7:
	.string "The path to ALOLA is still sealed.\p"
	.string "Defeat all eight JOHTO GYM LEADERS\n"
	.string "again, once the gyms reopen for\l"
	.string "the third time.$"

LegendHub_Text_Sealed8:
	.string "The path to GALAR is still sealed.\p"
	.string "Defeat all eight KANTO GYM LEADERS\n"
	.string "again, once the gyms reopen for\l"
	.string "the third time.$"

LegendHub_Text_Sealed9:
	.string "The path to PALDEA is still sealed.\p"
	.string "Defeat all eight HOENN GYM LEADERS\n"
	.string "again, once the gyms reopen for\l"
	.string "the third time.$"

LegendHub_Text_Stirs:
	.string "A presence stirs in the temple…\n"
	.string "{STR_VAR_1}!\p"
	.string "Do you wish to face it?$"

LegendHub_Text_SeekNoMore:
	.string "Do you wish to rest from the search\n"
	.string "for now?$"

LegendHub_Text_AllMet:
	.string "You have already met every legend\n"
	.string "of this land.$"

LegendHub_Text_Face:
	.string "The temple trembles as the\n"
	.string "presence answers the call!$"

LegendHub_Text_Faded:
	.string "The presence has faded. It will\n"
	.string "return if you call it again.$"

LegendHub_Text_Caught:
	.string "A legend now walks beside you.\n"
	.string "May your bond be worthy of it.$"

LegendHub_Text_Farewell:
	.string "Return whenever you wish to face\n"
	.string "the legends of other lands.$"

LegendHub_Text_Gifts:
	.string "The KEEPER presses {STR_VAR_1} sacred\n"
	.string "relic(s) into your hands.\p"
	.string "Treasures bound to the legends you\n"
	.string "have met. Use them wisely.$"

LegendHub_Text_Phione:
	.string "A tiny PHIONE drifts out of the\n"
	.string "temple mist and joins you.\p"
	.string "The offspring of the sea\n"
	.string "wanderer you befriended.$"

LegendHub_Text_Kubfu:
	.string "A second KUBFU trains in the shadows.\p"
	.string "One may follow the Tower of Darkness,\n"
	.string "the other the Tower of Waters.\p"
	.string "Choose a different path for each.$"

LegendHub_Text_NoRoomMon:
	.string "You have no room for another\n"
	.string "POKéMON. Come back to me later.$"


@ One capture per legendary. A scripted encounter sets VAR_0x8004 to its species, then
@   specialvar VAR_RESULT, LegendOwned
@   goto_if_eq VAR_RESULT, TRUE, LegendGuard_EventScript_Owned
@ so a species that is already in the player's POKéDEX as caught (from any region) can't be met a second time.
LegendGuard_EventScript_Owned::
	msgbox LegendGuard_Text_Owned, MSGBOX_DEFAULT
	releaseall
	end

LegendGuard_Text_Owned:
	.string "…\p"
	.string "The presence here feels faint, like\n"
	.string "an echo. You already carry the real\l"
	.string "thing with you.$"

@ Story legendaries can't be met before their story beat. Scripts jump here when the beat hasn't happened yet.
LegendGuard_EventScript_NotYet::
	msgbox LegendGuard_Text_NotYet, MSGBOX_DEFAULT
	releaseall
	end

LegendGuard_Text_NotYet:
	.string "…\p"
	.string "Nothing answers. Whatever lives here\n"
	.string "isn't ready to be found yet.$"
