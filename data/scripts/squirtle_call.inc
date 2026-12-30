@ A one-time joke call from the SQUIRTLE that STEVEN registered as the DIVE RIDE (see TrySquirtleCall in src/tiers.c).
@ It only speaks SQUIRTLE, and a question mark pops up over the player instead of the usual exclamation mark.

SquirtleCall::
	lockall
	goto_if_eq VAR_0x8004, 1, SquirtleCall_Direct
	pokenavcall SquirtleCall_Text
	waitmessage
	delay 30
	goto SquirtleCall_Confused

SquirtleCall_Direct::
	msgbox SquirtleCall_Text, MSGBOX_DEFAULT
	closemessage
SquirtleCall_Confused::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_QuestionMark
	waitmovement 0
	delay 20
	goto HeroCall_End

SquirtleCall_Text:
	.string "SQUIRTLE: Squirtle! Squirtle,\n"
	.string "squirtle squirtle…\p"
	.string "Squirtle? Squirtle squirtle\n"
	.string "SQUIRTLE! Squirtle!\p"
	.string "…Squirtle.$"
