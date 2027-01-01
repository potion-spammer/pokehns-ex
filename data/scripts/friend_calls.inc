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
	.string "SILVER: I heard you beat the\n"
	.string "strongest trainers again. Of course\l"
	.string "you did.\p"
	.string "I'm not done getting stronger. When\n"
	.string "I am, you'll hear it from me first.\p"
	.string "…Thanks. For not giving up on me.$"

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
	.string "GREEN: {PLAYER}! Quick update. I\n"
	.string "found SILVER. He's alive, he's\l"
	.string "stubborn, and he pretended not to be\l"
	.string "glad to see me.\p"
	.string "That's progress. Thank you for your\n"
	.string "part in it. You're pretty handy, you\l"
	.string "know. Tell nobody I said so.$"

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
	.string "GREEN: Tough trainers everywhere,\n"
	.string "huh? The champions I know are all\l"
	.string "talking about you.\p"
	.string "Come visit PALLET sometime. I'll\n"
	.string "behave. …Mostly. I'll even cook. Try\l"
	.string "not to look so nervous.$"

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
	.string "WALLY: I've been studying type\n"
	.string "match-ups every night. My team is\l"
	.string "getting better all the time.\p"
	.string "When you're back in HOENN, I'd love\n"
	.string "to show you what I've learned.$"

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
	.string "WALLY: I heard the toughest trainers\n"
	.string "in every region have been beaten by\l"
	.string "you.\p"
	.string "I'm not there yet. But I'm going to\n"
	.string "be. Thank you for believing in me,\l"
	.string "{PLAYER}!$"

FriendCall_Partner_0::
	lockall
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, FriendCall_Partner_0_May
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_0_BDirect
	pokenavcall FriendCall_Partner_0_TextBrendan
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_0_May::
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_0_MDirect
	pokenavcall FriendCall_Partner_0_TextMay
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_0_BDirect::
	msgbox FriendCall_Partner_0_TextBrendan, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_0_MDirect::
	msgbox FriendCall_Partner_0_TextMay, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_0_TextMay:
	.string "{PARTNER}: Hi, {PLAYER}. I just wanted\nto hear your voice. It's quiet here\lwithout you.\pNo emergency. Just… come home soon,\nokay?\pI rearranged the living room. Don't\nworry, the lamp stays on your side.$"

FriendCall_Partner_0_TextBrendan:
	.string "{PARTNER}: Hi, {PLAYER}. I just wanted\nto hear your voice. It's quiet here\lwithout you.\pNo emergency. Just… come home soon,\nokay?\pI took the hammock up to the roof. The\nstars are better from here.$"

FriendCall_Partner_1::
	lockall
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, FriendCall_Partner_1_May
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_1_BDirect
	pokenavcall FriendCall_Partner_1_TextBrendan
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_1_May::
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_1_MDirect
	pokenavcall FriendCall_Partner_1_TextMay
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_1_BDirect::
	msgbox FriendCall_Partner_1_TextBrendan, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_1_MDirect::
	msgbox FriendCall_Partner_1_TextMay, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_1_TextMay:
	.string "{PARTNER}: Dad's been asking when you're\nvisiting again. He pretends he isn't\lcurious about the journey. He is.\pI told him all of it. He cried a\nlittle. Don't tell him I said so.\pI ironed Dad's shirts while we talked.\nHe pretended not to notice.$"

FriendCall_Partner_1_TextBrendan:
	.string "{PARTNER}: Dad's been asking when you're\n"
	.string "visiting again. He pretends he isn't\l"
	.string "curious about the journey. He is.\p"
	.string "I told him all of it. He cried a little.\n"
	.string "Don't tell him I said so.\p"
	.string "Dad and I camped up the ridge last\n"
	.string "week. He pretended he wasn't having\l"
	.string "fun.$"

FriendCall_Partner_2::
	lockall
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, FriendCall_Partner_2_May
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_2_BDirect
	pokenavcall FriendCall_Partner_2_TextBrendan
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_2_May::
	goto_if_eq VAR_0x8004, 1, FriendCall_Partner_2_MDirect
	pokenavcall FriendCall_Partner_2_TextMay
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Partner_2_BDirect::
	msgbox FriendCall_Partner_2_TextBrendan, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_2_MDirect::
	msgbox FriendCall_Partner_2_TextMay, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Partner_2_TextMay:
	.string "{PARTNER}: I saw the news. Every region's\nbest, beaten by the same trainer.\pI'm proud of you. And a little\njealous. We should train together\lagain soon.\pI'm rewatching the broadcast. The\nlighting was fine. You were better.$"

FriendCall_Partner_2_TextBrendan:
	.string "{PARTNER}: I saw the news. Every region's\nbest, beaten by the same trainer.\pI'm proud of you. And a little\njealous. We should train together\lagain soon.\pMeet me on the ridge trail soon. Bring\nyour team. Bring snacks.$"

@ ---- The other New Bark hero (5th friend-call contact): three lines, gated like the others ----
FriendCall_Hero_0::
	lockall
	call HeroCameo_BufferName
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, FriendCall_Hero_0_E
	goto_if_eq VAR_0x8004, 1, FriendCall_Hero_0_LDirect
	pokenavcall FriendCall_Hero_0_LText
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Hero_0_E::
	goto_if_eq VAR_0x8004, 1, FriendCall_Hero_0_EDirect
	pokenavcall FriendCall_Hero_0_EText
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Hero_0_EDirect::
	msgbox FriendCall_Hero_0_EText, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Hero_0_LDirect::
	msgbox FriendCall_Hero_0_LText, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Hero_0_EText:
	.string "ETHAN: Yo, {PLAYER}! Starter Zone\n"
	.string "report: every starter fed, none\l"
	.string "missing, and one tried to eat my\l"
	.string "goggles.\p"
	.string "I spend a lot of time at LANETTE's\n"
	.string "lab now. For the PC system. Totally\l"
	.string "for the PC system. Stop laughing, I\l"
	.string "can hear it.$"

FriendCall_Hero_0_LText:
	.string "LYRA: {PLAYER}! Starter Zone\n"
	.string "check-in: every starter accounted\l"
	.string "for, and every one of them is a brave\l"
	.string "little thing.\p"
	.string "LANETTE helped me sort them by\n"
	.string "temperament. Also, I heard about\l"
	.string "SOOTOPOLIS. Facing GIOVANNI with a\l"
	.string "legend on each side? That's the\l"
	.string "bravest thing I've ever heard. I mean\l"
	.string "it.$"

FriendCall_Hero_1::
	lockall
	call HeroCameo_BufferName
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, FriendCall_Hero_1_E
	goto_if_eq VAR_0x8004, 1, FriendCall_Hero_1_LDirect
	pokenavcall FriendCall_Hero_1_LText
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Hero_1_E::
	goto_if_eq VAR_0x8004, 1, FriendCall_Hero_1_EDirect
	pokenavcall FriendCall_Hero_1_EText
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Hero_1_EDirect::
	msgbox FriendCall_Hero_1_EText, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Hero_1_LDirect::
	msgbox FriendCall_Hero_1_LText, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Hero_1_EText:
	.string "ETHAN: You cleared the gyms again?\n"
	.string "And they're harder this time? Good. I\l"
	.string "refuse to lose to you, so I'm training\l"
	.string "twice as hard.\p"
	.string "Also I just ate six sandwiches.\n"
	.string "Totally unrelated. Just thought you\l"
	.string "should know.$"

FriendCall_Hero_1_LText:
	.string "LYRA: Round two of the gyms? I saw\n"
	.string "your team on the news. Nerves of\l"
	.string "steel!\p"
	.string "I caught three new species this week\n"
	.string "just trying to keep up. A tip: a\l"
	.string "steady throw beats a fast one. Kick\l"
	.string "it, don't toss it.\p"
	.string "…Don't actually kick it. I'm kidding.$"

FriendCall_Hero_2::
	lockall
	call HeroCameo_BufferName
	call HeroCameo_IsEthan
	goto_if_eq VAR_RESULT, TRUE, FriendCall_Hero_2_E
	goto_if_eq VAR_0x8004, 1, FriendCall_Hero_2_LDirect
	pokenavcall FriendCall_Hero_2_LText
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Hero_2_E::
	goto_if_eq VAR_0x8004, 1, FriendCall_Hero_2_EDirect
	pokenavcall FriendCall_Hero_2_EText
	waitmessage
	delay 30
	goto HeroCall_End

FriendCall_Hero_2_EDirect::
	msgbox FriendCall_Hero_2_EText, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Hero_2_LDirect::
	msgbox FriendCall_Hero_2_LText, MSGBOX_DEFAULT
	goto HeroCall_End

FriendCall_Hero_2_EText:
	.string "ETHAN: Tier three?! You're\n"
	.string "unbelievable. I'd be jealous, but I'm\l"
	.string "busy bragging that I taught you to\l"
	.string "catch.\p"
	.string "Remember? ROUTE 29. You owe me a\n"
	.string "sandwich. Probably several.$"

FriendCall_Hero_2_LText:
	.string "LYRA: You did all three tiers? …I'm\n"
	.string "speechless, and that almost never\l"
	.string "happens.\p"
	.string "I want a rematch, {PLAYER}. A proper\n"
	.string "one. Bring everything you've got.$"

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
	.string "BILL and the PROFESSORS rigged\n"
	.string "ArceOS to keep a recording of the\l"
	.string "fight at SOOTOPOLIS. Every move,\l"
	.string "every team.\p"
	.string "So… do you remember that battle\n"
	.string "against GIOVANNI? Who was fighting\l"
	.string "beside you?\p"
	.string "I can run it again with the team you\n"
	.string "have now. It's only a simulation, so\l"
	.string "nothing counts. No prize money, no\l"
	.string "EXP.\p"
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
