@ Post-story friend calls (SILVER, GREEN, WALLY, partner). Capped on purpose: a step cooldown between calls, one call per
@ turn, and only 3 lines per contact, each heard once. See FriendCall_TryTrigger in src/tiers.c.

FriendCall_Silver_0::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Silver_0_Direct
	pokenavcall FriendCall_Silver_0_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Silver_0_Direct::
	msgbox FriendCall_Silver_0_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Silver_0_Text:
	.string "SILVER: …It's me. Don't read into it.\pI'm not calling to chat. I just wanted\nto say your name is the only one\lI remembered to save. That's all.$"

FriendCall_Silver_1::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Silver_1_Direct
	pokenavcall FriendCall_Silver_1_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Silver_1_Direct::
	msgbox FriendCall_Silver_1_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Silver_1_Text:
	.string "SILVER: I've been training. Alone, but\nnot as alone as before. GREEN keeps\lturning up and leaving food.\p…Don't tell her I said that.$"

FriendCall_Silver_2::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Silver_2_Direct
	pokenavcall FriendCall_Silver_2_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Silver_2_Direct::
	msgbox FriendCall_Silver_2_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Silver_2_Text:
	.string "SILVER: I heard you beat the strongest\ntrainers again. Of course you did.\pI'm not done getting stronger. When I\nam, you'll hear it from me first.\p…Thanks. For not giving up on me.$"

FriendCall_Green_0::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Green_0_Direct
	pokenavcall FriendCall_Green_0_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Green_0_Direct::
	msgbox FriendCall_Green_0_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Green_0_Text:
	.string "GREEN: {PLAYER}! Quick update. I found\nSILVER. He's alive, he's stubborn, and\lhe pretended not to be glad to see me.\pThat's progress. Thank you for your\npart in it.$"

FriendCall_Green_1::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Green_1_Direct
	pokenavcall FriendCall_Green_1_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Green_1_Direct::
	msgbox FriendCall_Green_1_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Green_1_Text:
	.string "GREEN: Guess what. SILVER ate a whole\nmeal in front of me today. Nobody\lpanic.\pI may have also hidden a Whoopee\nCushion in his bag. Old habits.$"

FriendCall_Green_2::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Green_2_Direct
	pokenavcall FriendCall_Green_2_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Green_2_Direct::
	msgbox FriendCall_Green_2_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Green_2_Text:
	.string "GREEN: Tough trainers everywhere, huh?\nThe champions I know are all talking\labout you.\pCome visit PALLET sometime. I'll behave.\n…Mostly.$"

FriendCall_Wally_0::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Wally_0_Direct
	pokenavcall FriendCall_Wally_0_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Wally_0_Direct::
	msgbox FriendCall_Wally_0_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Wally_0_Text:
	.string "WALLY: {PLAYER}! It's WALLY! I've been\nwalking all over VERDANTURF with my\lPOKéMON every morning.\pI feel so much stronger. I wanted you\nto be the first to know.$"

FriendCall_Wally_1::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Wally_1_Direct
	pokenavcall FriendCall_Wally_1_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Wally_1_Direct::
	msgbox FriendCall_Wally_1_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Wally_1_Text:
	.string "WALLY: I've been studying type match-ups\nevery night. My team is getting better\lall the time.\pWhen you're back in HOENN, I'd love to\nshow you what I've learned.$"

FriendCall_Wally_2::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Wally_2_Direct
	pokenavcall FriendCall_Wally_2_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Wally_2_Direct::
	msgbox FriendCall_Wally_2_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Wally_2_Text:
	.string "WALLY: I heard the toughest trainers\nin every region have been beaten by you.\pI'm not there yet. But I'm going to be.\nThank you for believing in me, {PLAYER}!$"

FriendCall_Partner_0::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_0_Direct
	pokenavcall FriendCall_Partner_0_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_0_Direct::
	msgbox FriendCall_Partner_0_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_0_Text:
	.string "{PARTNER}: Hi, {PLAYER}. I just wanted\nto hear your voice. It's quiet here\lwithout you.\pNo emergency. Just… come home soon,\nokay?$"

FriendCall_Partner_1::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_1_Direct
	pokenavcall FriendCall_Partner_1_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_1_Direct::
	msgbox FriendCall_Partner_1_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_1_Text:
	.string "{PARTNER}: Dad's been asking when you're\nvisiting again. He pretends he isn't\lcurious about the journey. He is.\pI told him all of it. He cried a\nlittle. Don't tell him I said so.$"

FriendCall_Partner_2::
	lockall
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_2_Direct
	pokenavcall FriendCall_Partner_2_Text
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_2_Direct::
	msgbox FriendCall_Partner_2_Text, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_2_Text:
	.string "{PARTNER}: I saw the news. Every region's\nbest, beaten by the same trainer.\pI'm proud of you. And a little\njealous. We should train together\lagain soon.$"

@ ---- PokeGear registration when you meet someone in person (the call-based registration in scrcmd.c is the fallback) ----
PokeGear_RegisterHero::
	goto_if_unset FLAG_ADDED_MATCH_CALL_TO_POKENAV, PokeGear_RegisterReturn
	goto_if_set FLAG_POKEGEAR_HERO, PokeGear_RegisterReturn
	call HeroCameo_BufferName
	setflag FLAG_POKEGEAR_HERO
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox PokeGear_Text_RegisteredHero, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	return

PokeGear_RegisterGreen::
	goto_if_unset FLAG_ADDED_MATCH_CALL_TO_POKENAV, PokeGear_RegisterReturn
	goto_if_set FLAG_POKEGEAR_GREEN, PokeGear_RegisterReturn
	setflag FLAG_POKEGEAR_GREEN
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox PokeGear_Text_RegisteredGreen, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	return

PokeGear_RegisterReturn::
	return

PokeGear_Text_RegisteredHero:
	.string "Registered {STR_VAR_2} in the\n"
	.string "POKéGEAR.$"

PokeGear_Text_RegisteredGreen:
	.string "Registered GREEN in the\n"
	.string "POKéGEAR.$"

@ ---- GREEN's replay of the Sootopolis battle: offered when you talk to her on FARAWAY ISLAND after the finale ----
@ ArceOS kept a recording: your current team against Giovanni's finale teams, his levels shifted up to yours.
@ Nothing counts (no EXP, no prize money, no whiteout) and it can be replayed as often as you like.
GreenReplayCall::
	@ (no lockall: called from Green's NPC script)
	getpartysize
	goto_if_lt VAR_RESULT, 2, GreenReplayCall_NeedTwo
	goto_if_set FLAG_GREEN_REPLAY_INTRO, GreenReplayCall_Short
	setflag FLAG_GREEN_REPLAY_INTRO
	msgbox GreenReplayCall_Text_Intro, MSGBOX_YESNO
	goto GreenReplayCall_Answer

GreenReplayCall_Short::
	msgbox GreenReplayCall_Text_Short, MSGBOX_YESNO

GreenReplayCall_Answer::
	goto_if_eq VAR_RESULT, NO, GreenReplayCall_No
	msgbox GreenReplayCall_Text_Go, MSGBOX_DEFAULT
	closemessage
	call FinalBattle_Replay
	goto_if_eq VAR_TEMP_F, 1, GreenReplayCall_Won
	msgbox GreenReplayCall_Text_Lost, MSGBOX_YESNO
	goto GreenReplayCall_Again

GreenReplayCall_Won::
	msgbox GreenReplayCall_Text_Won, MSGBOX_YESNO

GreenReplayCall_Again::
	goto_if_eq VAR_RESULT, YES, GreenReplayCall_Answer_Go
	msgbox GreenReplayCall_Text_Bye, MSGBOX_DEFAULT
	releaseall
	end

GreenReplayCall_Answer_Go::
	msgbox GreenReplayCall_Text_Go, MSGBOX_DEFAULT
	closemessage
	call FinalBattle_Replay
	goto_if_eq VAR_TEMP_F, 1, GreenReplayCall_Won
	msgbox GreenReplayCall_Text_Lost, MSGBOX_YESNO
	goto GreenReplayCall_Again

GreenReplayCall_No::
	msgbox GreenReplayCall_Text_No, MSGBOX_DEFAULT
	releaseall
	end

GreenReplayCall_NeedTwo::
	msgbox GreenReplayCall_Text_NeedTwo, MSGBOX_DEFAULT
	releaseall
	end

GreenReplayCall_Text_Intro:
	.string "GREEN: Got a minute?\p"
	.string "BILL and the PROFESSORS rigged ArceOS\n"
	.string "to keep a recording of the fight at\l"
	.string "SOOTOPOLIS. Every move, every team.\p"
	.string "So… do you remember that battle\n"
	.string "against GIOVANNI? Who was fighting\l"
	.string "beside you?\p"
	.string "I can run it again with the team you\n"
	.string "have now. It's only a simulation, so\l"
	.string "nothing counts. No prize money, no EXP.\p"
	.string "Up for it?$"

GreenReplayCall_Text_Short:
	.string "GREEN: ArceOS still has the\n"
	.string "SOOTOPOLIS fight saved.\p"
	.string "Want to run it again with your\n"
	.string "current team? Nothing counts: no\l"
	.string "money, no EXP.$"

GreenReplayCall_Text_Go:
	.string "GREEN: Loading the recording…$"

GreenReplayCall_Text_Won:
	.string "GREEN: Huh. That was quite the battle.\p"
	.string "Want to run it again?$"

GreenReplayCall_Text_Lost:
	.string "GREEN: Hmm. I don't think that's how\n"
	.string "it went down.\p"
	.string "Want to run it again?$"

GreenReplayCall_Text_Bye:
	.string "GREEN: Okay, shutting it down. Any\n"
	.string "time you want another go, just ask.$"

GreenReplayCall_Text_No:
	.string "GREEN: No worries. The recording\n"
	.string "isn't going anywhere.$"

GreenReplayCall_Text_NeedTwo:
	.string "GREEN: Oh, the simulation needs at\n"
	.string "least two POKéMON on your team.\p"
	.string "Come back with a bigger team!$"
