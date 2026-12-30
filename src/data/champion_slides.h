// Battle lines for the rotating champions (HnS Extended Legacy), so each one keeps their own personality mid-battle.
// Heart & Soul trainer ids are too large for a full table, so these are looked up by champion in GetHnsChampionSlides().
#define CHAMP_SLIDES_HERO(n) \
{ \
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING(n ": One down! Nice! But my whole team has been training for this!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING(n ": Whoa, that hurt! You always find the weak spot!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING(n ": This is my last one! I'm not giving up this seat without a fight!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING(n ": Hang in there, partner! Just a little bit longer!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_MEGA_EVOLUTION] = COMPOUND_STRING(n ": Okay, okay, time to show you what I've learned!{PAUSE_UNTIL_PRESS}"), \
}
#define CHAMP_SLIDES_PARTNER(n) \
{ \
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING(n ": Good one. I knew you'd come at me hard. That's why I like battling you.{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING(n ": Ha! Right on target. You know my team better than I do.{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING(n ": My last partner. We've come all this way, so give it everything you've got.{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING(n ": Okay, now I'm nervous. Don't let me down, partner!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_MEGA_EVOLUTION] = COMPOUND_STRING(n ": Ready? I've been practicing this for you.{PAUSE_UNTIL_PRESS}"), \
}
#define CHAMP_SLIDES_EXRIVAL(n) \
{ \
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING(n ": Tch! Don't think you've won yet. I'm just getting started!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING(n ": Stop finding my weak spots! It's not fair!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING(n ": My last one. I trained harder than anyone for this. Don't you dare go easy on me!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING(n ": No…NO! Not again! I refuse to lose to you!{PAUSE_UNTIL_PRESS}"), \
    [TRAINER_SLIDE_MEGA_EVOLUTION] = COMPOUND_STRING(n ": I've been saving this one!{PAUSE_UNTIL_PRESS}"), \
}

static const u8 *const sSlidesEthan[TRAINER_SLIDE_COUNT] = CHAMP_SLIDES_HERO("ETHAN");
static const u8 *const sSlidesLyra[TRAINER_SLIDE_COUNT] = CHAMP_SLIDES_HERO("LYRA");
static const u8 *const sSlidesBrendanPartner[TRAINER_SLIDE_COUNT] = CHAMP_SLIDES_PARTNER("BRENDAN");
static const u8 *const sSlidesMayPartner[TRAINER_SLIDE_COUNT] = CHAMP_SLIDES_PARTNER("MAY");
static const u8 *const sSlidesBrendanExRival[TRAINER_SLIDE_COUNT] = CHAMP_SLIDES_EXRIVAL("BRENDAN");
static const u8 *const sSlidesMayExRival[TRAINER_SLIDE_COUNT] = CHAMP_SLIDES_EXRIVAL("MAY");
static const u8 *const sSlidesBlue[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("BLUE: Heh. Don't get cocky. That was just the warm-up.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("BLUE: Lucky hit. Do that again and see what happens.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("BLUE: Smell ya later? Not yet. This is my last one, and it's my best.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("BLUE: Tch! I'm NOT losing to you again…am I?{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_MEGA_EVOLUTION] = COMPOUND_STRING("BLUE: Gramps taught me one thing: finish in style!{PAUSE_UNTIL_PRESS}"),
};
static const u8 *const sSlidesGreen[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("GREEN: Okay, okay! You really are as good as they say!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("GREEN: Ow! Is that how a real trainer plays? Teach me!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("GREEN: Last one. I used to win by cheating. This time it's just me and my team!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("GREEN: I'm having so much fun I almost forgot I'm losing!{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_MEGA_EVOLUTION] = COMPOUND_STRING("GREEN: Let's go, partner! Show them what trust looks like!{PAUSE_UNTIL_PRESS}"),
};
static const u8 *const sSlidesSteven[TRAINER_SLIDE_COUNT] =
{
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_DOWN] = COMPOUND_STRING("STEVEN: Well fought. A single stone does not make a collection.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_PLAYER_LANDS_FIRST_SUPER_EFFECTIVE_HIT] = COMPOUND_STRING("STEVEN: A sharp strike. Like finding the flaw in a diamond.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_SWITCHIN] = COMPOUND_STRING("STEVEN: My final partner. Let us see which of us shines brighter.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_LAST_LOW_HP] = COMPOUND_STRING("STEVEN: Remarkable. Few have brought me this far.{PAUSE_UNTIL_PRESS}"),
    [TRAINER_SLIDE_MEGA_EVOLUTION] = COMPOUND_STRING("STEVEN: Witness the bond between trainer and POKéMON!{PAUSE_UNTIL_PRESS}"),
};

#include "leader_slides.h"

static const u8 *const sSlidesNone[TRAINER_SLIDE_COUNT] = { NULL };

static const u8 *const *GetHnsChampionSlides(u32 trainerId)
{
    switch (Tier_GetBaseTrainerId(trainerId))
    {
    case TRAINER_CHAMPION_GOLD_TYPHLOSION:
    case TRAINER_CHAMPION_GOLD_FERALIGATR:
    case TRAINER_CHAMPION_GOLD_MEGANIUM:
        return sSlidesEthan;
    case TRAINER_CHAMPION_KRIS_TYPHLOSION:
    case TRAINER_CHAMPION_KRIS_FERALIGATR:
    case TRAINER_CHAMPION_KRIS_MEGANIUM:
        return sSlidesLyra;
    case TRAINER_BLUE_2_HNS:
        return sSlidesBlue;
    case TRAINER_CHAMPION_GREEN:
        return sSlidesGreen;
    case TRAINER_PARTNER_CHAMPION_BRENDAN_GRASS:
    case TRAINER_PARTNER_CHAMPION_BRENDAN_FIRE:
    case TRAINER_PARTNER_CHAMPION_BRENDAN_WATER:
        return sSlidesBrendanPartner;
    case TRAINER_PARTNER_CHAMPION_MAY_GRASS:
    case TRAINER_PARTNER_CHAMPION_MAY_FIRE:
    case TRAINER_PARTNER_CHAMPION_MAY_WATER:
        return sSlidesMayPartner;
    case TRAINER_EX_RIVAL_BRENDAN:
        return sSlidesBrendanExRival;
    case TRAINER_EX_RIVAL_MAY:
        return sSlidesMayExRival;
    case TRAINER_STEVEN_HNS:
        return sSlidesSteven;
    default:
    {
        const u8 *const *leader = GetHnsLeaderSlides(Tier_GetBaseTrainerId(trainerId));

        return leader != NULL ? leader : sSlidesNone; // never NULL: callers index the array without checking
    }
    }
}
