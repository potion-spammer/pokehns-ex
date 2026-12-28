@ Hoenn HM givers: hand over the HM, or a substitute gift if the player already owns it (HMs come from Johto).

Common_EventScript_GiveHmCut::
	checkitem ITEM_HM_CUT
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveHmCutGift
	giveitem ITEM_HM_CUT
	return

Common_EventScript_GiveHmCutGift::
	giveitem ITEM_MIRACLE_SEED
	return

Common_EventScript_GiveHmRockSmash::
	checkitem ITEM_HM_ROCK_SMASH
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveHmRockSmashGift
	giveitem ITEM_HM_ROCK_SMASH
	return

Common_EventScript_GiveHmRockSmashGift::
	giveitem ITEM_HARD_STONE
	return

Common_EventScript_GiveHmFlash::
	checkitem ITEM_HM_FLASH
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveHmFlashGift
	giveitem ITEM_HM_FLASH
	return

Common_EventScript_GiveHmFlashGift::
	giveitem ITEM_BRIGHT_POWDER
	return

Common_EventScript_GiveHmSurf::
	checkitem ITEM_HM_SURF
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveHmSurfGift
	giveitem ITEM_HM_SURF
	return

Common_EventScript_GiveHmSurfGift::
	giveitem ITEM_MYSTIC_WATER
	return

Common_EventScript_GiveHmStrength::
	checkitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveHmStrengthGift
	giveitem ITEM_HM_STRENGTH
	return

Common_EventScript_GiveHmStrengthGift::
	giveitem ITEM_BLACK_BELT
	return

Common_EventScript_GiveHmFly::
	checkitem ITEM_HM_FLY
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveHmFlyGift
	giveitem ITEM_HM_FLY
	return

Common_EventScript_GiveHmFlyGift::
	giveitem ITEM_SHARP_BEAK
	return

Common_EventScript_GiveHmWaterfall::
	checkitem ITEM_HM_WATERFALL
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveHmWaterfallGift
	giveitem ITEM_HM_WATERFALL
	return

Common_EventScript_GiveHmWaterfallGift::
	giveitem ITEM_SEA_INCENSE
	return
