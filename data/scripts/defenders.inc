@ Former TEAM AQUA and TEAM MAGMA grunts now guard the HOENN towns (one or two per town), with ARCHIE and MAXIE keeping the
@ harbor (SLATEPORT) and the roads (MAUVILLE). They appear once the truce at the Space Center is done and say different
@ things before and after the finale. All of them share FLAG_HIDE_HOENN_DEFENDERS, which Defenders_Sync (called from each
@ town's OnTransition) clears after FLAG_HOENN_TRUCE_DONE. Placement was picked from the map collision data.
Defenders_Sync::
	goto_if_set FLAG_HOENN_TRUCE_DONE, Defenders_Sync_Show
	setflag FLAG_HIDE_HOENN_DEFENDERS
	return

Defenders_Sync_Show::
	clearflag FLAG_HIDE_HOENN_DEFENDERS
	return

Defender_Oldale1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Oldale1_After
	msgbox Defender_Oldale1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Oldale1_After::
	msgbox Defender_Oldale1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Petalburg1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Petalburg1_After
	msgbox Defender_Petalburg1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Petalburg1_After::
	msgbox Defender_Petalburg1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Rustboro1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Rustboro1_After
	msgbox Defender_Rustboro1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Rustboro1_After::
	msgbox Defender_Rustboro1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Dewford1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Dewford1_After
	msgbox Defender_Dewford1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Dewford1_After::
	msgbox Defender_Dewford1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Slateport1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Slateport1_After
	msgbox Defender_Slateport1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Slateport1_After::
	msgbox Defender_Slateport1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Mauville1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Mauville1_After
	msgbox Defender_Mauville1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Mauville1_After::
	msgbox Defender_Mauville1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Verdanturf1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Verdanturf1_After
	msgbox Defender_Verdanturf1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Verdanturf1_After::
	msgbox Defender_Verdanturf1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Fallarbor1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Fallarbor1_After
	msgbox Defender_Fallarbor1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Fallarbor1_After::
	msgbox Defender_Fallarbor1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Lavaridge1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Lavaridge1_After
	msgbox Defender_Lavaridge1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Lavaridge1_After::
	msgbox Defender_Lavaridge1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Lavaridge2::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Lavaridge2_After
	msgbox Defender_Lavaridge2_Before, MSGBOX_DEFAULT
	release
	end

Defender_Lavaridge2_After::
	msgbox Defender_Lavaridge2_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Fortree1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Fortree1_After
	msgbox Defender_Fortree1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Fortree1_After::
	msgbox Defender_Fortree1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Lilycove1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Lilycove1_After
	msgbox Defender_Lilycove1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Lilycove1_After::
	msgbox Defender_Lilycove1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Lilycove2::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Lilycove2_After
	msgbox Defender_Lilycove2_Before, MSGBOX_DEFAULT
	release
	end

Defender_Lilycove2_After::
	msgbox Defender_Lilycove2_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Mossdeep1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Mossdeep1_After
	msgbox Defender_Mossdeep1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Mossdeep1_After::
	msgbox Defender_Mossdeep1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Sootopolis1::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Sootopolis1_After
	msgbox Defender_Sootopolis1_Before, MSGBOX_DEFAULT
	release
	end

Defender_Sootopolis1_After::
	msgbox Defender_Sootopolis1_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Archie::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Archie_After
	msgbox Defender_Archie_Before, MSGBOX_DEFAULT
	release
	end

Defender_Archie_After::
	msgbox Defender_Archie_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Maxie::
	lock
	faceplayer
	goto_if_set FLAG_GIOVANNI_FINAL_DONE, Defender_Maxie_After
	msgbox Defender_Maxie_Before, MSGBOX_DEFAULT
	release
	end

Defender_Maxie_After::
	msgbox Defender_Maxie_AfterText, MSGBOX_DEFAULT
	release
	end

Defender_Oldale1_Before:
	.string "TEAM MAGMA: Don't worry, I'm not\n"
	.string "here to cause trouble anymore.\p"
	.string "MAXIE sent us to look after the\n"
	.string "towns. People give me funny looks,\l"
	.string "but I guess that's fair.$"

Defender_Oldale1_AfterText:
	.string "TEAM MAGMA: A lady brought me\n"
	.string "berries this morning. Berries! For\l"
	.string "me!\p"
	.string "Maybe doing right by people is not\n"
	.string "so bad after all.\p"
	.string "That GREEN lady in the police coat\n"
	.string "says good work could clear my record.\l"
	.string "She writes everything down.$"

Defender_Petalburg1_Before:
	.string "TEAM MAGMA: I'm on watch for any\n"
	.string "of GIOVANNI's people near the gym.\p"
	.string "Kids keep daring each other to ask\n"
	.string "if I bite. I don't. Not anymore.$"

Defender_Petalburg1_AfterText:
	.string "TEAM MAGMA: NORMAN even nodded at\n"
	.string "me yesterday. That's more than I\l"
	.string "expected.\p"
	.string "It's a long road, but it's a\n"
	.string "start.$"

Defender_Rustboro1_Before:
	.string "TEAM MAGMA: I used to steal things\n"
	.string "from this town. Now I help guard\l"
	.string "it.\p"
	.string "The shopkeepers watch me like a\n"
	.string "hawk. I can't blame them.$"

Defender_Rustboro1_AfterText:
	.string "TEAM MAGMA: The DEVON staff asked\n"
	.string "me to carry boxes today. They paid\l"
	.string "me, too!\p"
	.string "Honest work feels strange, but\n"
	.string "good.$"

Defender_Dewford1_Before:
	.string "TEAM AQUA: The island folk keep\n"
	.string "their distance. I'd do the same.\p"
	.string "But ARCHIE asked us to protect the\n"
	.string "harbor, so here I am.$"

Defender_Dewford1_AfterText:
	.string "TEAM AQUA: An old fisherman shared\n"
	.string "his lunch with me.\p"
	.string "He said the sea doesn't care who\n"
	.string "you used to be, only who you are\l"
	.string "now.$"

Defender_Slateport1_Before:
	.string "TEAM AQUA: ARCHIE has us on harbor\n"
	.string "duty. No more stealing from the\l"
	.string "museum, I promise.\p"
	.string "People hurry past me. Fair enough.$"

Defender_Slateport1_AfterText:
	.string "TEAM AQUA: The market sellers\n"
	.string "started giving me samples.\l"
	.string "Samples!\p"
	.string "The captain said I was alright. I\n"
	.string "nearly cried.\p"
	.string "GREEN's people come by to check our\n"
	.string "paperwork. Strict, but fair.$"

Defender_Mauville1_Before:
	.string "TEAM MAGMA: MAXIE says the roads\n"
	.string "belong to us now. As guards, I\l"
	.string "mean.\p"
	.string "The folks at the GAME CORNER still\n"
	.string "give me a wide berth.$"

Defender_Mauville1_AfterText:
	.string "TEAM MAGMA: A kid asked to take a\n"
	.string "picture with me. His mom said no,\l"
	.string "but she smiled.\p"
	.string "I'll take it. GREEN says smiles\n"
	.string "count toward the record.$"

Defender_Verdanturf1_Before:
	.string "TEAM MAGMA: This town is so quiet.\n"
	.string "I used to think quiet meant\l"
	.string "boring.\p"
	.string "Now it feels like something worth\n"
	.string "protecting.$"

Defender_Verdanturf1_AfterText:
	.string "TEAM MAGMA: The villagers told me\n"
	.string "the breeze here is the best in\l"
	.string "HOENN.\p"
	.string "I believe them.$"

Defender_Fallarbor1_Before:
	.string "TEAM MAGMA: We came through here\n"
	.string "once for the METEORITE. I'm not\l"
	.string "proud of that.\p"
	.string "Now I keep the roads safe for\n"
	.string "travelers.$"

Defender_Fallarbor1_AfterText:
	.string "TEAM MAGMA: The professor thanked\n"
	.string "me for stopping a thief.\p"
	.string "A real thief! I recognized the\n"
	.string "look, you know.$"

Defender_Lavaridge1_Before:
	.string "TEAM MAGMA: The hot springs are\n"
	.string "nice, but I can't use them in\l"
	.string "uniform.\p"
	.string "People here are polite, but I can\n"
	.string "feel the stares.$"

Defender_Lavaridge1_AfterText:
	.string "TEAM MAGMA: The innkeeper let me\n"
	.string "soak my feet for free.\p"
	.string "First kindness I've had from\n"
	.string "strangers in years.$"

Defender_Lavaridge2_Before:
	.string "TEAM MAGMA: We used to dig up the\n"
	.string "MT. CHIMNEY crater, and now we\l"
	.string "watch over its town.\p"
	.string "MAXIE says honest work is slower\n"
	.string "than schemes, but it lasts.$"

Defender_Lavaridge2_AfterText:
	.string "TEAM MAGMA: My mom heard I'm\n"
	.string "helping this town. She cried on\l"
	.string "the phone.\p"
	.string "Good tears, she said.$"

Defender_Fortree1_Before:
	.string "TEAM AQUA: It's strange to guard a\n"
	.string "city in the trees when I've spent\l"
	.string "my life on the sea.\p"
	.string "The locals seem unsure of me.$"

Defender_Fortree1_AfterText:
	.string "TEAM AQUA: A kid let me walk\n"
	.string "across the rope bridge first.\p"
	.string "He said it was an honor. I'm still\n"
	.string "thinking about that.$"

Defender_Lilycove1_Before:
	.string "TEAM AQUA: ARCHIE's crew is\n"
	.string "holding the harbor, and I'm proud\l"
	.string "to be part of it.\p"
	.string "People still cross the street when\n"
	.string "they see my uniform.$"

Defender_Lilycove1_AfterText:
	.string "TEAM AQUA: A boy asked me how to\n"
	.string "tie a sailor's knot. I showed him.\p"
	.string "It's good to be useful for once.$"

Defender_Lilycove2_Before:
	.string "TEAM AQUA: We used to hide our\n"
	.string "base around here. Now I check the\l"
	.string "docks for trouble instead.\p"
	.string "Funny how the view looks better\n"
	.string "when you're not hiding.$"

Defender_Lilycove2_AfterText:
	.string "TEAM AQUA: The DEPARTMENT STORE\n"
	.string "clerk waved at me today.\p"
	.string "I almost looked behind me to see\n"
	.string "who she meant.$"

Defender_Mossdeep1_Before:
	.string "TEAM AQUA: The Space Center is the\n"
	.string "most important place in HOENN\l"
	.string "right now.\p"
	.string "I'm doing my part, even if the\n"
	.string "researchers eye me warily.$"

Defender_Mossdeep1_AfterText:
	.string "TEAM AQUA: A scientist handed me a\n"
	.string "cup of tea and said thanks for the\l"
	.string "help.\p"
	.string "Tea! Not even a tip. Just thanks.$"

Defender_Sootopolis1_Before:
	.string "TEAM AQUA: This city has seen the\n"
	.string "worst we could do. I try to\l"
	.string "remember that when I look people\l"
	.string "in the eye.\p"
	.string "They deserve our best now.$"

Defender_Sootopolis1_AfterText:
	.string "TEAM AQUA: WALLACE shook my hand\n"
	.string "today. He didn't have to.\p"
	.string "I'll remember that for a very long\n"
	.string "time.$"

Defender_Archie_Before:
	.string "ARCHIE: Harbor watch! Ha! Me, the\n"
	.string "great ARCHIE, standing guard with\l"
	.string "a notebook.\p"
	.string "MAXIE says his roads are safer\n"
	.string "than my harbor. Ridiculous. His\l"
	.string "people get lost crossing a bridge.$"

Defender_Archie_AfterText:
	.string "ARCHIE: We did it, kid. The sea is\n"
	.string "safe, and so is the land.\p"
	.string "Don't tell MAXIE I said it, but\n"
	.string "his roads were almost as well kept\l"
	.string "as my harbor.\p"
	.string "And that GREEN lass was true to her\n"
	.string "word. The paperwork came through. My\l"
	.string "crew's record starts clean. Aye.$"

Defender_Maxie_Before:
	.string "MAXIE: I am holding the roads.\n"
	.string "Every sign has been checked, every\l"
	.string "route patrolled.\p"
	.string "ARCHIE says his harbor is more\n"
	.string "secure. I heard his ships ran into\l"
	.string "each other during the last drill.$"

Defender_Maxie_AfterText:
	.string "MAXIE: HOENN stands because\n"
	.string "everyone chose to stand together.\p"
	.string "ARCHIE and I still disagree about\n"
	.string "most things. But we agree on this.\p"
	.string "GREEN honored her side of the deal.\n"
	.string "My people answer to the\l"
	.string "INTERNATIONAL POLICE now. I find I\l"
	.string "do not mind.$"
