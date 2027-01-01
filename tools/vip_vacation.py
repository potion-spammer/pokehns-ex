#!/usr/bin/env python3
"""Source of truth for the ALOLA vacationers (gym leaders, Elite Four, champions and professors on holiday).
Writes src/data/vip_vacation.h. Edit the table and lines here, then run: python3 tools/vip_vacation.py .
Who shows up and when is decided in src/tourists.c (VipUnlocked): a leader once you have beaten them, the Elite Four
and champions once that region's league is cleared, professors once you have met them."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tourist_lines as TL

# (trainer constant or 0, object graphic, kind LEADER/E4/CHAMP/PROF, region 0 Johto 1 Kanto 2 Hoenn, talk line)
VIPS = [
    ('TRAINER_FALKNER_1_HNS', 'FALKNER_HNS', 'LEADER', 0, "FALKNER: I finally got a week off from the GYM. The birds can wait."),
    ('TRAINER_BUGSY_1_HNS', 'BUGSY_HNS', 'LEADER', 0, "BUGSY: I'm here to research ALOLA's bugs. It's not a vacation, it's fieldwork!"),
    ('TRAINER_WHITNEY_1_HNS', 'WHITNEY_HNS', 'LEADER', 0, "WHITNEY: I'm here for the malasadas. Don't tell MILTANK, it gets jealous."),
    ('TRAINER_MORTY_1_HNS', 'MORTY_HNS', 'LEADER', 0, "MORTY: I saw a ghost on the beach. It was just a sheet. Disappointing."),
    ('TRAINER_CHUCK_1_HNS', 'CHUCK_HNS', 'LEADER', 0, "CHUCK: I trained under a waterfall here. The water was warm. Suspicious!"),
    ('TRAINER_JASMINE_1_HNS', 'JASMINE_HNS', 'LEADER', 0, "JASMINE: The sea is so bright here. My STEELIX keeps squinting."),
    ('TRAINER_PRYCE_1_HNS', 'PRYCE_HNS', 'LEADER', 0, "PRYCE: These old bones like the warmth. I should have retired here years ago."),
    ('TRAINER_CLAIR_1_HNS', 'CLAIR_HNS', 'LEADER', 0, "CLAIR: Don't look at me like that. Even DRAGON tamers take holidays."),
    ('TRAINER_WILL_1_HNS', 'WILL_HNS', 'E4', 0, "WILL: I foresaw this beach. Of course I did. I'm a psychic."),
    ('TRAINER_KOGA_1_HNS', 'KOGA_HNS', 'E4', 0, "KOGA: A ninja on holiday. Nobody will ever guess. ...Not even you. Oh."),
    ('TRAINER_BRUNO_1_HNS', 'BRUNO_HNS', 'E4', 0, "BRUNO: I do my push-ups on the sand now. Harder, and the view is better."),
    ('TRAINER_KAREN_1_HNS', 'KAREN_HNS', 'E4', 0, "KAREN: The sunsets here are acceptable. I will allow it."),
    ('TRAINER_LANCE_1_HNS', 'LANCE_HNS', 'CHAMP', 0, "LANCE: A CHAMPION's work never ends, but my DRAGONITE deserves a swim too."),
    ('0', 'ELM_HNS', 'PROF', 0, "PROF. ELM: I'm studying ALOLA's regional forms. What a fascinating island ecosystem!"),
    ('TRAINER_BROCK_HNS', 'BROCK_HNS', 'LEADER', 1, "BROCK: I cooked for the whole beach yesterday. Rock-solid curry!"),
    ('TRAINER_MISTY_HNS', 'MISTY_HNS', 'LEADER', 1, "MISTY: A place with more water than my GYM. I'm thrilled!"),
    ('TRAINER_LTSURGE_HNS', 'SURGE_HNS', 'LEADER', 1, "LT. SURGE: Hey kid! The surf's electric here. Try not to fry your board."),
    ('TRAINER_ERIKA_HNS', 'ERIKA_HNS', 'LEADER', 1, "ERIKA: I pressed some local flowers into my tea book. Lovely."),
    ('TRAINER_JANINE_HNS', 'JANINE_HNS', 'LEADER', 1, "JANINE: Dad says a ninja trains on vacation. I ignored him."),
    ('TRAINER_SABRINA_HNS', 'SABRINA_HNS', 'LEADER', 1, "SABRINA: I sense this whole beach is thinking about lunch."),
    ('TRAINER_BLAINE_HNS', 'BLAINE_HNS', 'LEADER', 1, "BLAINE: Hot springs? Ha! I'm a volcano man. Bring on the lava rocks!"),
    ('TRAINER_BLUE_HNS', 'BLUE_HNS', 'LEADER', 1, "BLUE: Smell that sea air? Can't beat it. Well, you might. Barely."),
    ('TRAINER_ELITE_FOUR_LORELEI', 'LORELEI', 'E4', 1, "LORELEI: I love the cold, but the tide pools here win me over."),
    ('TRAINER_ELITE_FOUR_AGATHA', 'AGATHA', 'E4', 1, "AGATHA: Young people and their beaches! I prefer shade and a good cackle."),
    ('TRAINER_BLUE_2_HNS', 'BLUE_HNS', 'CHAMP', 1, "CHAMPION BLUE: Gramps sent me here for a rest. I'd rather be battling, honestly."),
    ('0', 'PROF_OAK_HNS', 'PROF', 1, "PROF. OAK: Ah, ALOLA! Such strange and wonderful forms. Splendid!"),
    ('TRAINER_ROXANNE_1', 'ROXANNE', 'LEADER', 2, "ROXANNE: I'm taking notes on ALOLA's rocks. I can't help it!"),
    ('TRAINER_BRAWLY_1', 'BRAWLY', 'LEADER', 2, "BRAWLY: The waves here are huge. I'm surfing until my arms give out!"),
    ('TRAINER_WATTSON_1', 'WATTSON', 'LEADER', 2, "WATTSON: Wahahaha! The sun! Free power! I love ALOLA already!"),
    ('TRAINER_FLANNERY_1', 'FLANNERY', 'LEADER', 2, "FLANNERY: It's hot, but my GYM is hotter. I feel right at home here!"),
    ('TRAINER_NORMAN_1', 'NORMAN', 'LEADER', 2, "NORMAN: I took the family here once. The kids still talk about it."),
    ('TRAINER_WINONA_1', 'WINONA', 'LEADER', 2, "WINONA: Flying over the islands was a dream. The wind here is gentle."),
    ('TRAINER_JUAN_1', 'JUAN', 'LEADER', 2, "JUAN: The water lilies here are so elegant. I approve, most heartily."),
    ('TRAINER_SIDNEY', 'SIDNEY', 'E4', 2, "SIDNEY: Vacations are for us wild ones. Rock on!"),
    ('TRAINER_PHOEBE', 'PHOEBE', 'E4', 2, "PHOEBE: The spirits here hum along with the surf. It's lovely."),
    ('TRAINER_GLACIA', 'GLACIA', 'E4', 2, "GLACIA: It's warm. Too warm. Somebody bring me shaved ice."),
    ('TRAINER_DRAKE', 'DRAKE', 'E4', 2, "DRAKE: I'm a sea captain on leave. ALOLA is the best port I've seen."),
    ('TRAINER_WALLACE', 'WALLACE', 'CHAMP', 2, "WALLACE: A splendid stage for a splendid beach day. Don't you agree?"),
    ('TRAINER_STEVEN', 'STEVEN', 'CHAMP', 2, "STEVEN: I've been collecting stones from the shore. A rare find or two!"),
    ('0', 'PROF_BIRCH', 'PROF', 2, "PROF. BIRCH: I'm here to study wild POKéMON. My family calls it a vacation."),
]

GENERIC = [
    "ALOLA is paradise! No challengers, no paperwork, just sun and sea.",
    "I could get used to this. Warm sand, cool drinks, friendly rivals.",
    "Everyone here is on holiday. Even the toughest trainers smile!",
    "Don't tell anyone where I am. The GYM can run itself for a week.",
]
RAIN = [
    "Rain in paradise? The malasadas taste better indoors, I say.",
    "A shower! Perfect weather for watching the sea from a porch.",
    "Even the rain is warm here. I might just stay out in it.",
]
STORM = [
    "That sky looks angry. I'll stay near the POKéMON CENTER today.",
    "Thunder over the sea. Gorgeous, and a little scary.",
]
CLEAR = [
    "Not a cloud in the sky. This is why I came all this way!",
    "Perfect day. The sea is glittering and nobody is calling me.",
]
CLOUD = [
    "Cloudy, but warm. The sea doesn't care, and neither do I.",
    "A few clouds never hurt a beach day. Want a malasada?",
]

def cstr(t):
    return 'COMPOUND_STRING("%s")' % TL.wrap(t)

def arr(name, items):
    return 'static const u8 *const %s[] = {\n%s\n};\n' % (name, '\n'.join('    ' + cstr(t) + ',' for t in items))

def main(root):
    with open(os.path.join(root, 'src/data/vip_vacation.h'), 'w') as f:
        f.write('// Generated by tools/vip_vacation.py -- edit that file, not this one.\n')
        f.write('static const struct Vip sVips[] = {\n')
        for tr, gfx, kind, reg, text in VIPS:
            f.write('    {%s, OBJ_EVENT_GFX_%s, VIP_%s, %d, %s},\n' % (tr, gfx, kind, reg, cstr(text)))
        f.write('};\n')
        for n, items in (('sVipGeneric', GENERIC), ('sVipRain', RAIN), ('sVipStorm', STORM), ('sVipClear', CLEAR), ('sVipCloud', CLOUD)):
            f.write(arr(n, items))
    print(len(VIPS), 'vacationers')

if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else '.')
