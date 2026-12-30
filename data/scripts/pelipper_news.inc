@ PELIPPER POST: world news delivered like a POKéZON package (a PELIPPER drops in, you read a one-line headline,
@ it flies off). Triggers live in News_TryTrigger (src/mom_savings.c).

PelipperNews_EventScript_1::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_1, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_1
	releaseall
	end

PelipperNews_EventScript_2::
	lockall
	call HeroCameo_BufferName
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_2, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_2
	releaseall
	end

PelipperNews_EventScript_3::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_3, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_3
	releaseall
	end

PelipperNews_EventScript_4::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_4, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_4
	releaseall
	end

PelipperNews_EventScript_5::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_5, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_5
	releaseall
	end

PelipperNews_EventScript_6::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_6, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_6
	releaseall
	end

PelipperNews_EventScript_7::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_7, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_7
	releaseall
	end

PelipperNews_Text_1:
	.string "PELIPPER POST: EXTRA! EXTRA!\n"
	.string "GOLDENROD RADIO ROCKET CRASH!\p"
	.string "TEAM ROCKET BEATEN BACK! A YOUNG\nTRAINER SAVED THE RADIO TOWER.$"

PelipperNews_Text_2:
	.string "PELIPPER POST\n"
	.string "{STR_VAR_2}, JOHTO'S GYM SWEEPER!\p"
	.string "WILL {STR_VAR_2} TAKE ON THE ELITE\nFOUR??? THE LEAGUE HOLDS ITS BREATH.$"

PelipperNews_Text_3:
	.string "PELIPPER POST\n"
	.string "HOENN HERO TURNED KANTO LEAGUE\nCHAMPION!\p"
	.string "{PARTNER} OF PETALBURG ADDS ANOTHER\nTITLE. WHO IS NEXT?$"

PelipperNews_Text_4:
	.string "PELIPPER POST\n"
	.string "JOHTO-KANTO TRAIN RUNNING!\p"
	.string "COMMUTERS REJOICE. VISITORS FROM\nHOENN AND KANTO FILL THE TOWNS.$"

PelipperNews_Text_5:
	.string "PELIPPER POST\n"
	.string "SLEEPING GIANT STIRS!\p"
	.string "THE SNORLAX BLOCKING THE ROAD NEAR\nVERMILION HAS FINALLY MOVED.$"

PelipperNews_Text_6:
	.string "PELIPPER POST: EXTRA! EXTRA!\n"
	.string "AQUA AND MAGMA: A TRUCE?!\p"
	.string "ARCHIE AND MAXIE SHAKE HANDS IN\nMOSSDEEP. EXPERTS ARE STUNNED.$"

PelipperNews_Text_7:
	.string "PELIPPER POST: EXTRA! EXTRA!\n"
	.string "ROCKET'S BOSS FALLS!\p"
	.string "THE BOSS OF TEAM ROCKET HAS BEEN\nBEATEN. THE REGIONS BREATHE EASY.$"

PelipperNews_EventScript_8::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_8, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_8
	releaseall
	end

PelipperNews_EventScript_9::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_9, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_9
	releaseall
	end

PelipperNews_Text_8:
	.string "PELIPPER POST\n"
	.string "HOENN-JOHTO CRUISES OPEN!\p"
	.string "FIRST PORT OF CALL: OLIVINE CITY.$"

PelipperNews_Text_9:
	.string "PELIPPER POST\n"
	.string "SS ANNE EXPANDS ITS ROUTE!\p"
	.string "HOENN IS NOW A PORT OF CALL. EVERY\nREGION WELCOMES VISITORS.$"

PelipperNews_EventScript_10::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_10, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_10
	releaseall
	end

PelipperNews_EventScript_11::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_11, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_11
	releaseall
	end

PelipperNews_EventScript_12::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_12, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_12
	releaseall
	end

PelipperNews_EventScript_13::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_13, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_13
	releaseall
	end

PelipperNews_EventScript_14::
	lockall
	special StartNewsDeliveryAnim
	waitstate
	msgbox PelipperNews_Text_14, MSGBOX_DEFAULT
	special FinishMomDeliveryAnim
	waitstate
	setflag FLAG_PELIPPER_NEWS_14
	releaseall
	end

PelipperNews_Text_10:
	.string "PELIPPER POST\n"
	.string "A NEW CHAMPION FOR JOHTO!\p"
	.string "{PLAYER} IS IN THE HALL OF FAME.\nFANS FLOCK TO EVERY TOWN.$"

PelipperNews_Text_11:
	.string "PELIPPER POST\n"
	.string "KANTO CROWNS A NEW CHAMPION!\p"
	.string "{PLAYER} WINS OVER THE LEAGUE.\nTOWNS BUZZ WITH VISITORS.$"

PelipperNews_Text_12:
	.string "PELIPPER POST: EXTRA! EXTRA!\n"
	.string "ONE CHAMPION, THREE REGIONS!\p"
	.string "{PLAYER} HAS TAKEN HOENN TOO.\nTOURISTS ARE ON THE MOVE.$"

PelipperNews_Text_13:
	.string "PELIPPER POST\n"
	.string "THE GYMS REOPEN WITH NEW TEAMS!\p"
	.string "LEADERS HAVE BEEN TRAINING HARD.\nTRAINERS HEAD BACK TO THE GYMS.$"

PelipperNews_Text_14:
	.string "PELIPPER POST\n"
	.string "THE STRONGEST TRAINERS ARRIVE!\p"
	.string "TOWNS FILL UP AS CHALLENGERS FROM\nEVERY REGION TAKE ON THE GYMS.$"
