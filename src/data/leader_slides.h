// Battle lines for the named leaders, Elite Four, rivals and villains (HnS Extended Legacy).
// Four lines each: first of their POKéMON down, first super-effective hit, last POKéMON out, last POKéMON low on HP.
// Looked up by base trainer id in GetHnsLeaderSlides(), so every tier's team of a trainer shares the same lines.
static const u8 *const sLeaderSlides_FALKNER[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("FALKNER: Not bad! But my bird POKéMON haven't even spread their wings yet!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("FALKNER: Ngh! You found a gap in my guard. My father taught me better than that!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("FALKNER: My final bird! I'll show you the pride of the VIOLET GYM!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("FALKNER: I can't fall now! The honor of the VIOLET GYM rides on this!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_BUGSY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("BUGSY: Fascinating! My first specimen fell so fast. Let me adjust my notes!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("BUGSY: Interesting! A direct hit on a weakness. I'll add that to my research!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("BUGSY: My last subject! My data says I can't lose with bug POKéMON, but data changes!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("BUGSY: No, no, this contradicts my entire hypothesis! Hold on, I need to write this down!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_WHITNEY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("WHITNEY: Hey! That was so mean! My POKéMON is super tough, you know!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("WHITNEY: Waaah! That really hurt! You're so mean!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("WHITNEY: This is my last one! I'm not crying! Okay, maybe a little!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("WHITNEY: Waaah! Stop it! I'm not giving up! Sniff!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_MORTY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("MORTY: I see. You can see what hides in the shadows.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("MORTY: Hm! Spirit and shadow flicker. You struck true.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("MORTY: My final ghost. I have seen the future, and it is a close one.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("MORTY: The shadows are fading, but my training has never been in vain!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_CHUCK[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("CHUCK: WHAT?! You took down my POKéMON?! Impressive! But that was nothing!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("CHUCK: GWAAAH! That one hurt! Do it again, I dare you!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("CHUCK: My last POKéMON! My waterfall training was only the warm-up!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("CHUCK: HAH! You think this stops me?! The waterfall never stops, and neither do I!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_JASMINE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("JASMINE: …Oh. That one was my friend. You're so strong.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("JASMINE: Ah! I'm sorry… that was a really good move.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("JASMINE: This is my last one… I'll try to be strong too.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("JASMINE: Um… I don't want to lose… but you're so strong…{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_PRYCE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("PRYCE: Hoho! You have spirit! Even a frozen heart thaws now and then.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("PRYCE: Ooh, that was sharp. Old bones, but I felt it!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("PRYCE: My last partner has weathered fifty winters. Treat it with respect.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("PRYCE: Ahh, the frost bites. But I have faced harsher winters than this.{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_CLAIR[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("CLAIR: Huh? You think that's an accomplishment? I'm a dragon master!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("CLAIR: Tch! A lucky strike! Don't let it go to your head!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("CLAIR: You made me use my last POKéMON? Fine. You'll regret it!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("CLAIR: I can't lose to you! LANCE is watching… I won't disappoint him!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_WILL[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("WILL: Interesting. You didn't flinch. I expected as much.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("WILL: A clean hit. Do you see it coming, or do you simply trust them?{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("WILL: My last partner. I have trained across the world, and this is where I prove it.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("WILL: I wonder if humans were once POKéMON who evolved to guide them. Your bond makes me think so.{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_KOGA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("KOGA: Fuhahaha! Be wary. Defeating my first means nothing to a ninja.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("KOGA: Nngh! A hit! But a ninja always has another trick.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("KOGA: My final move. The art of ninjutsu lies in the unseen strike!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("KOGA: Fuhah! Cornered! But a ninja's greatest weapon is surprise!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_BRUNO[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("BRUNO: HOO HAH! You are strong! But my muscles aren't tired yet!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("BRUNO: OOF! That was a good one! Hoo hah! Again!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("BRUNO: My last POKéMON! Let's finish this with fighting spirit!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("BRUNO: HOO HAH! Pain is just weakness leaving the body! Keep going!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_KAREN[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("KAREN: Strong POKéMON. Weak POKéMON. That is only the selfish perception of people.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("KAREN: Hm. A decent strike. I like your style.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("KAREN: My last. I chose dark POKéMON because they are misunderstood. Show me you understand.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("KAREN: …You are better than I thought. A pleasant surprise.{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_LANCE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("LANCE: Not bad. You are a worthy opponent.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("LANCE: A fine strike! My dragons are tested, but not yet beaten.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("LANCE: My final dragon. Show me what a true trainer's bond looks like!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("LANCE: Magnificent! Even if I fall, I will hold nothing back!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_BROCK[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("BROCK: Not bad. My POKéMON are solid as rock, and you made a dent.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("BROCK: Ooh, that was a good hit. But I'm still standing like a boulder!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("BROCK: This is my last one. I raised these POKéMON with care, and I won't give up!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("BROCK: Don't worry about me. My rock-hard determination isn't crumbling yet!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_MISTY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("MISTY: Not bad! But I'm just getting started! Water POKéMON never quit!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("MISTY: Hey! That hurt! You're tougher than you look!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("MISTY: Last one! I'm a water trainer, and I never back down!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("MISTY: No way! I can't lose now! I'm going to be the best water POKéMON master!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_SURGE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("LT. SURGE: Hey kid! Not bad for a rookie! But that was nothing!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("LT. SURGE: Ouch! That's a shocking hit, kid!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("LT. SURGE: My last soldier! We've fought wars together! Give me everything you've got!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("LT. SURGE: Hah! That's the spirit, kid! You're a real soldier!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_ERIKA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("ERIKA: Oh my… you defeated one. I was just admiring the flowers.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("ERIKA: Oh! That was rather forceful. I'm awake now.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("ERIKA: My last POKéMON. Please be careful not to trample the garden.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("ERIKA: Oh dear… the flowers are wilting. But I won't give up.{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_JANINE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("JANINE: Ha! You're pretty good! But I'm a ninja, so one hit won't beat me!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("JANINE: Ouch! A ninja isn't supposed to get hit! Take that back!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("JANINE: My final move! I'm a ninja, so watch this!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("JANINE: No way! I can't lose! Papa will never let me hear the end of it!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_SABRINA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("SABRINA: I foresaw this. It changes nothing.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("SABRINA: …Hm. You're stronger than my visions showed.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("SABRINA: My last. I saw how this ends. Let's see if I was wrong.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("SABRINA: …I did not foresee this. Interesting.{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_BLAINE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("BLAINE: Hah! You burned me! But I'm still hot, kid!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("BLAINE: Ooh! A scorching hit! But I'm still fired up!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("BLAINE: Last one! The fire's burning bright! Get ready to be toasted!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("BLAINE: Hah! You turned up the heat! But a volcano doesn't go out that easy!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_BLUEGYM[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("BLUE: Hmph. Beginner's luck. Don't think I'm done.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("BLUE: Heh. Lucky hit. Do that again and I'll be impressed.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("BLUE: My last one. Don't think you've won. I'm BLUE, and I don't lose!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("BLUE: What?! I can't lose to you again! Not now!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_RED[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("RED: …{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("RED: …!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("RED: ……………{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("RED: ……!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_LORELEI[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("LORELEI: Hm. You're stronger than you look. But my ice won't melt that easily.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("LORELEI: A sharp hit. My heart is colder than that, though.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("LORELEI: My last. I won't lose my cool, even if I'm losing.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("LORELEI: …I'm not cold enough to hide how impressed I am.{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_AGATHA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("AGATHA: Hee hee! You've got spirit, kid! I'll enjoy breaking it!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("AGATHA: Ack! You're a rude one. I like it!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("AGATHA: My last one! I've been battling longer than you've been alive, kid!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("AGATHA: Hee hee… you remind me of a young trainer I once knew…{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_SILVER[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("SILVER: Tch. Lucky hit. Don't think that makes you strong.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("SILVER: …Whatever. One hit isn't a win.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("SILVER: I won't lose! I'll be the strongest and prove them all wrong!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("SILVER: No! I refuse to be weak! I won't lose to you again!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_GIOVANNI[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("GIOVANNI: Hmph. You have talent, child. It will not last.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("GIOVANNI: A decent strike. It only delays the inevitable.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("GIOVANNI: My final POKéMON. For my ambitions, I will not fall!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("GIOVANNI: Impossible… I built an empire on strength. A child cannot break me!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_ARCHER[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("ARCHER: Hmph. You're stronger than you look. But GIOVANNI's will isn't so easily broken.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("ARCHER: Tch. A lucky strike. TEAM ROCKET will rise again.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("ARCHER: I won't fail GIOVANNI. This is my last POKéMON, and you won't beat it.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("ARCHER: …No. I can't let TEAM ROCKET fall…{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_PROTON[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("PROTON: Hmph! Getting cocky? I'm just warming up.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("PROTON: Ha! Is that all? You'll regret that.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("PROTON: My last one! Prepare yourself. I'll make you cry!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("PROTON: What?! Impossible! I'm an executive of TEAM ROCKET!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_PETREL[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("PETREL: Hee hee! Nice one! But was that my real one? Or was it?{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("PETREL: Ouch! Okay, okay, that one actually hurt!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("PETREL: Last one. I swear I'm not lying this time!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("PETREL: Heh… you've seen through me. Don't tell GIOVANNI!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_ARIANA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("ARIANA: How rude! That one was a favorite. You'll pay for that!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("ARIANA: Tch! You'll regret scratching my beautiful POKéMON.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("ARIANA: My last one! Don't underestimate an executive of TEAM ROCKET!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("ARIANA: No! I'm not going to lose to a child like you!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_ROXANNE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("ROXANNE: I see. You've studied your matchups. That's impressive.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("ROXANNE: Ah! A textbook hit. I should have predicted it.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("ROXANNE: My final POKéMON. I'll apply everything I've learned!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("ROXANNE: I haven't studied this. I'll have to learn from it!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_BRAWLY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("BRAWLY: Whoa! That wave was big! But I can still ride it!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("BRAWLY: Gnarly! You really hit me with that one!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("BRAWLY: Last one, dude! Time to catch the big wave!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("BRAWLY: Whoa, I'm wiping out! But I'm not done riding yet!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_WATTSON[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("WATTSON: Wahahahah! You're electric! But my voltage is only beginning!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("WATTSON: Wahahah! A shocking turn of events! Zzzt!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("WATTSON: My last invention! Wahahahah! Let's see if you can handle the surge!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("WATTSON: Wahahahah! I'm running low on volts! But I won't be shut down!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_FLANNERY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("FLANNERY: Whoa! You're good! But I'm not giving up! I have to prove myself!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("FLANNERY: Ow! Hot! I mean, that hurt! No wait, I mean…!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("FLANNERY: My last POKéMON! I mustn't lose my grandfather's gym!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("FLANNERY: No! I can't lose! I have to be a leader worthy of my grandfather!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_NORMAN[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("NORMAN: Good. You fight with a clear mind.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("NORMAN: A strong strike. You're the kind of trainer my kid talks about.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("NORMAN: My final POKéMON. I'm a father first, but a gym leader always.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("NORMAN: You've pushed me to the edge. I'm proud of you, and I won't hold back.{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_WINONA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("WINONA: Ahh. Beautiful. But my birds still dance in the sky.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("WINONA: A strong strike! My POKéMON and I will soar again!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("WINONA: My final bird. We fly as one. Watch us!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("WINONA: Even as I fall, we will never lose our grace!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_TATELIZA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("TATE & LIZA: TATE: Whoa! LIZA: You beat one! TATE: But we're just getting started!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("TATE & LIZA: LIZA: Ow! TATE: That hurt! LIZA: But we feel stronger!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("TATE & LIZA: TATE: This is our last POKéMON! LIZA: We fight as one!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("TATE & LIZA: LIZA: We can't lose! TATE: Not when we fight together!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_JUAN[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("JUAN: Marvelous! A graceful move! But my POKéMON still have more to show.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("JUAN: Ah, a strike as graceful as a wave! Well done!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("JUAN: My last POKéMON, my final performance. Let us make it beautiful.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("JUAN: How elegant! Even in loss, the art is magnificent!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_SIDNEY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("SIDNEY: Heh! I like that look in your eyes! Keep it up!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("SIDNEY: Yeah! That's what I'm talking about! Hit me again!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("SIDNEY: My last POKéMON! Time to rock this house!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("SIDNEY: Haha! This is a blast! Don't hold back!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_PHOEBE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("PHOEBE: Oh! You got one! My ghosts are having fun!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("PHOEBE: Eep! That tickled! The spirits are shocked!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("PHOEBE: My last ghost! I trained on MT. PYRE for this!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("PHOEBE: Oh no… my POKéMON are fading… but I'm still happy!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_GLACIA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("GLACIA: Hmph. Defeating one POKéMON isn't impressive.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("GLACIA: That wasn't bad… for someone about to lose.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("GLACIA: My last. I've traveled far to find someone who can heat my blood. Prove you can.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("GLACIA: At last, someone who can warm my blood! Ha ha!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_DRAKE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("DRAKE: Ahoy! A good strike! But a sailor never sinks!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("DRAKE: Yo ho! That hit like a storm! Hah!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("DRAKE: My final dragon! Let's see if you can weather this storm!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("DRAKE: Ha ha! A storm indeed! But a captain never abandons ship!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_WALLACE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("WALLACE: Marvelous! Your POKéMON dance beautifully!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("WALLACE: Ooh! A superbly elegant strike! Magnificent!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("WALLACE: My final POKéMON! Let me show you the art of an elegant battle!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("WALLACE: How beautiful! Even in defeat, the art is glorious!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_ARCHIE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("ARCHIE: Hmph! You've got guts! But I won't back down!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("ARCHIE: Gah! You hit hard! But TEAM AQUA's will is stronger!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("ARCHIE: My last POKéMON! For the sea, I will not lose!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("ARCHIE: The sea… I can't lose now! The ocean's will is mine!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_MAXIE[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("MAXIE: Hmph. You are a persistent nuisance. It changes nothing.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("MAXIE: Tch. You are better than I calculated.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("MAXIE: My last. Every plan has contingencies. This is mine.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("MAXIE: No… my calculations cannot be wrong!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_SHELLY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("SHELLY: Ugh! You're so annoying! Fine, one down.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("SHELLY: Ow! You're such a pest! I'll make you regret that!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("SHELLY: My last one. I'm not going to lose to a kid like you!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("SHELLY: No way! This is so unfair! ARCHIE's going to be furious!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_MATT[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("MATT: Hah! You're good! But I'm tougher than I look!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("MATT: Gwah! That stung! But I can take it!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("MATT: My last! I'll make a splash in your face!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("MATT: Gwaaah! No! TEAM AQUA can't lose!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_TABITHA[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("TABITHA: Hehehe! You're stronger than you look! But it's not enough!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("TABITHA: Ouch! Okay, that stung. But I'm still smiling, hehehe!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("TABITHA: My last POKéMON! Hehehe, ready to burn?{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("TABITHA: Hehe… no… this isn't happening! MAXIE is going to be furious!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const sLeaderSlides_WALLY[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("WALLY: I did it! I mean, it's not over yet! I'm still learning!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("WALLY: Ow! That was a great hit! You're so strong!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("WALLY: This is my last one. I've practiced so hard to get here!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("WALLY: I can't give up now, not after everything! Please hold on!{PAUSE_UNTIL_PRESS}"),
};

static const u8 *const *GetHnsLeaderSlides(u32 baseTrainerId)
{
    switch (baseTrainerId)
    {
    case TRAINER_FALKNER_1_HNS:
    case TRAINER_FALKNER_2_HNS:
    case TRAINER_FALKNER_POSTOBC_HNS:
        return sLeaderSlides_FALKNER;
    case TRAINER_BUGSY_1_HNS:
    case TRAINER_BUGSY_2_HNS:
    case TRAINER_BUGSY_POSTOBC_HNS:
        return sLeaderSlides_BUGSY;
    case TRAINER_WHITNEY_1_HNS:
    case TRAINER_WHITNEY_2_HNS:
    case TRAINER_WHITNEY_POSTOBC_HNS:
        return sLeaderSlides_WHITNEY;
    case TRAINER_MORTY_1_HNS:
    case TRAINER_MORTY_2_HNS:
    case TRAINER_MORTY_POSTOBC_HNS:
        return sLeaderSlides_MORTY;
    case TRAINER_CHUCK_1_2_HNS:
    case TRAINER_CHUCK_1_3_HNS:
    case TRAINER_CHUCK_1_HNS:
    case TRAINER_CHUCK_2_HNS:
    case TRAINER_CHUCK_POSTOBC_HNS:
        return sLeaderSlides_CHUCK;
    case TRAINER_JASMINE_1_2_HNS:
    case TRAINER_JASMINE_1_3_HNS:
    case TRAINER_JASMINE_1_HNS:
    case TRAINER_JASMINE_2_HNS:
    case TRAINER_JASMINE_POSTOBC_HNS:
        return sLeaderSlides_JASMINE;
    case TRAINER_PRYCE_1_2_HNS:
    case TRAINER_PRYCE_1_3_HNS:
    case TRAINER_PRYCE_1_HNS:
    case TRAINER_PRYCE_2_HNS:
    case TRAINER_PRYCE_POSTOBC_HNS:
        return sLeaderSlides_PRYCE;
    case TRAINER_CLAIR_1_HNS:
    case TRAINER_CLAIR_2_HNS:
    case TRAINER_CLAIR_3_HNS:
    case TRAINER_CLAIR_POSTOBC_HNS:
        return sLeaderSlides_CLAIR;
    case TRAINER_WILL_1_HNS:
    case TRAINER_WILL_2_HNS:
    case TRAINER_WILL_POSTOBC_HNS:
        return sLeaderSlides_WILL;
    case TRAINER_KOGA_1_HNS:
    case TRAINER_KOGA_2_HNS:
    case TRAINER_KOGA_POSTOBC_HNS:
        return sLeaderSlides_KOGA;
    case TRAINER_BRUNO_1_HNS:
    case TRAINER_BRUNO_2_HNS:
    case TRAINER_BRUNO_POSTOBC_HNS:
        return sLeaderSlides_BRUNO;
    case TRAINER_KAREN_1_HNS:
    case TRAINER_KAREN_2_HNS:
    case TRAINER_KAREN_POSTOBC_HNS:
        return sLeaderSlides_KAREN;
    case TRAINER_LANCE_1_HNS:
    case TRAINER_LANCE_2_HNS:
    case TRAINER_LANCE_3_HNS:
    case TRAINER_LANCE_POSTOBC_HNS:
        return sLeaderSlides_LANCE;
    case TRAINER_BROCK_HNS:
    case TRAINER_BROCK_POSTOBC_HNS:
        return sLeaderSlides_BROCK;
    case TRAINER_MISTY_HNS:
    case TRAINER_MISTY_POSTOBC_HNS:
        return sLeaderSlides_MISTY;
    case TRAINER_LTSURGE_HNS:
    case TRAINER_LTSURGE_POSTOBC_HNS:
        return sLeaderSlides_SURGE;
    case TRAINER_ERIKA_HNS:
    case TRAINER_ERIKA_POSTOBC_HNS:
        return sLeaderSlides_ERIKA;
    case TRAINER_JANINE_HNS:
    case TRAINER_JANINE_POSTOBC_HNS:
        return sLeaderSlides_JANINE;
    case TRAINER_SABRINA_HNS:
    case TRAINER_SABRINA_POSTOBC_HNS:
        return sLeaderSlides_SABRINA;
    case TRAINER_BLAINE_HNS:
    case TRAINER_BLAINE_POSTOBC_HNS:
        return sLeaderSlides_BLAINE;
    case TRAINER_BLUE_HNS:
    case TRAINER_BLUE_POSTOBC_HNS:
        return sLeaderSlides_BLUEGYM;
    case TRAINER_RED_HNS:
    case TRAINER_RED_POSTOBC_HNS:
        return sLeaderSlides_RED;
    case TRAINER_SWAP_LORELEI:
        return sLeaderSlides_LORELEI;
    case TRAINER_SWAP_AGATHA:
        return sLeaderSlides_AGATHA;
    case TRAINER_RIVAL_CHIKORITA_1_HNS:
    case TRAINER_RIVAL_CHIKORITA_2_HNS:
    case TRAINER_RIVAL_CHIKORITA_3_HNS:
    case TRAINER_RIVAL_CHIKORITA_4_HNS:
    case TRAINER_RIVAL_CHIKORITA_5_HNS:
    case TRAINER_RIVAL_CHIKORITA_6_HNS:
    case TRAINER_RIVAL_CHIKORITA_7_HNS:
    case TRAINER_RIVAL_CYNDAQUIL_1_HNS:
    case TRAINER_RIVAL_CYNDAQUIL_2_HNS:
    case TRAINER_RIVAL_CYNDAQUIL_3_HNS:
    case TRAINER_RIVAL_CYNDAQUIL_4_HNS:
    case TRAINER_RIVAL_CYNDAQUIL_5_HNS:
    case TRAINER_RIVAL_CYNDAQUIL_6_HNS:
    case TRAINER_RIVAL_CYNDAQUIL_7_HNS:
    case TRAINER_RIVAL_TOTODILE_1_HNS:
    case TRAINER_RIVAL_TOTODILE_2_HNS:
    case TRAINER_RIVAL_TOTODILE_3_HNS:
    case TRAINER_RIVAL_TOTODILE_4_HNS:
    case TRAINER_RIVAL_TOTODILE_5_HNS:
    case TRAINER_RIVAL_TOTODILE_6_HNS:
    case TRAINER_RIVAL_TOTODILE_7_HNS:
        return sLeaderSlides_SILVER;
    case TRAINER_GIOVANNI_FINAL_1:
    case TRAINER_GIOVANNI_FINAL_2:
    case TRAINER_GIOVANNI_HNS:
        return sLeaderSlides_GIOVANNI;
    case TRAINER_ARCHER_1_HNS:
    case TRAINER_ARCHER_4_HNS:
    case TRAINER_ARCHER_5_HNS:
    case TRAINER_ARCHER_FINAL:
    case TRAINER_ARCHER_HNS:
        return sLeaderSlides_ARCHER;
    case TRAINER_PROTON_1_HNS:
    case TRAINER_PROTON_2_HNS:
        return sLeaderSlides_PROTON;
    case TRAINER_PETREL_1_HNS:
    case TRAINER_PETREL_2_HNS:
        return sLeaderSlides_PETREL;
    case TRAINER_ARIANA_1_HNS:
    case TRAINER_ARIANA_2_HNS:
    case TRAINER_ARIANA_FINAL:
        return sLeaderSlides_ARIANA;
    case TRAINER_ROXANNE_1:
    case TRAINER_ROXANNE_2:
    case TRAINER_ROXANNE_3:
    case TRAINER_ROXANNE_4:
    case TRAINER_ROXANNE_5:
    case TRAINER_ROXANNE_HNS:
        return sLeaderSlides_ROXANNE;
    case TRAINER_BRAWLY_1:
    case TRAINER_BRAWLY_2:
    case TRAINER_BRAWLY_3:
    case TRAINER_BRAWLY_4:
    case TRAINER_BRAWLY_5:
        return sLeaderSlides_BRAWLY;
    case TRAINER_WATTSON_1:
    case TRAINER_WATTSON_2:
    case TRAINER_WATTSON_3:
    case TRAINER_WATTSON_4:
    case TRAINER_WATTSON_5:
        return sLeaderSlides_WATTSON;
    case TRAINER_FLANNERY_1:
    case TRAINER_FLANNERY_2:
    case TRAINER_FLANNERY_3:
    case TRAINER_FLANNERY_4:
    case TRAINER_FLANNERY_5:
        return sLeaderSlides_FLANNERY;
    case TRAINER_NORMAN_1:
    case TRAINER_NORMAN_2:
    case TRAINER_NORMAN_3:
    case TRAINER_NORMAN_4:
    case TRAINER_NORMAN_5:
    case TRAINER_NORMAN_HNS:
        return sLeaderSlides_NORMAN;
    case TRAINER_WINONA_1:
    case TRAINER_WINONA_2:
    case TRAINER_WINONA_3:
    case TRAINER_WINONA_4:
    case TRAINER_WINONA_5:
        return sLeaderSlides_WINONA;
    case TRAINER_TATE_AND_LIZA_1:
    case TRAINER_TATE_AND_LIZA_2:
    case TRAINER_TATE_AND_LIZA_3:
    case TRAINER_TATE_AND_LIZA_4:
    case TRAINER_TATE_AND_LIZA_5:
        return sLeaderSlides_TATELIZA;
    case TRAINER_JUAN_1:
    case TRAINER_JUAN_2:
    case TRAINER_JUAN_3:
    case TRAINER_JUAN_4:
    case TRAINER_JUAN_5:
        return sLeaderSlides_JUAN;
    case TRAINER_SIDNEY:
    case TRAINER_SIDNEY_HNS:
        return sLeaderSlides_SIDNEY;
    case TRAINER_PHOEBE:
        return sLeaderSlides_PHOEBE;
    case TRAINER_GLACIA:
        return sLeaderSlides_GLACIA;
    case TRAINER_DRAKE:
        return sLeaderSlides_DRAKE;
    case TRAINER_WALLACE:
        return sLeaderSlides_WALLACE;
    case TRAINER_ARCHIE:
        return sLeaderSlides_ARCHIE;
    case TRAINER_MAXIE_MAGMA_HIDEOUT:
    case TRAINER_MAXIE_MOSSDEEP:
    case TRAINER_MAXIE_MT_CHIMNEY:
        return sLeaderSlides_MAXIE;
    case TRAINER_SHELLY_SEAFLOOR_CAVERN:
    case TRAINER_SHELLY_WEATHER_INSTITUTE:
        return sLeaderSlides_SHELLY;
    case TRAINER_MATT:
        return sLeaderSlides_MATT;
    case TRAINER_TABITHA_MAGMA_HIDEOUT:
    case TRAINER_TABITHA_MOSSDEEP:
    case TRAINER_TABITHA_MT_CHIMNEY:
        return sLeaderSlides_TABITHA;
    case TRAINER_WALLY_MAUVILLE:
    case TRAINER_WALLY_VR_1:
    case TRAINER_WALLY_VR_2:
    case TRAINER_WALLY_VR_3:
    case TRAINER_WALLY_VR_4:
    case TRAINER_WALLY_VR_5:
        return sLeaderSlides_WALLY;
    default:
        return NULL;
    }
}
