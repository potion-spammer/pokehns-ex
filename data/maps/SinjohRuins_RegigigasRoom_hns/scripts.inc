SinjohRuins_RegigigasRoom_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SinjohRuins_RegigigasRoom_OnTransition
	.byte 0

@ REGIGIGAS only wakes once REGIROCK, REGICE and REGISTEEL (the HOENN trio) have all been caught.
SinjohRuins_RegigigasRoom_OnTransition:
	setflag FLAG_HIDE_SINJOHRUINS_REGIGIGAS
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	specialvar VAR_RESULT, LegendOwned
	goto_if_eq VAR_RESULT, TRUE, SinjohRuins_RegigigasRoom_TransitionDone
	setvar VAR_0x8004, SPECIES_REGIROCK
	specialvar VAR_RESULT, LegendOwned
	goto_if_eq VAR_RESULT, FALSE, SinjohRuins_RegigigasRoom_TransitionDone
	setvar VAR_0x8004, SPECIES_REGICE
	specialvar VAR_RESULT, LegendOwned
	goto_if_eq VAR_RESULT, FALSE, SinjohRuins_RegigigasRoom_TransitionDone
	setvar VAR_0x8004, SPECIES_REGISTEEL
	specialvar VAR_RESULT, LegendOwned
	goto_if_eq VAR_RESULT, FALSE, SinjohRuins_RegigigasRoom_TransitionDone
	clearflag FLAG_HIDE_SINJOHRUINS_REGIGIGAS
SinjohRuins_RegigigasRoom_TransitionDone::
	end

SinjohRuins_RegigigasRoom_EventScript_Regigigas::
	lock
	faceplayer
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_REGIGIGAS, 80
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SinjohRuins_RegigigasRoom_EventScript_RegigigasRan
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SINJOHRUINS_REGIGIGAS
	setflag FLAG_HIDE_SINJOHRUINS_REGIGIGAS
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SinjohRuins_RegigigasRoom_EventScript_RegigigasRan::
	release
	end
