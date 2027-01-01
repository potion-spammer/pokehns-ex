#!/usr/bin/env python3
"""Source of truth for the ALOLA vacationers (gym leaders, Elite Four, champions and professors on holiday).
Writes src/data/vip_vacation.h. Edit the table and lines here, then run: python3 tools/vip_vacation.py .
Who shows up and when is decided in src/tourists.c (VipUnlocked): a leader once you have beaten them, the Elite Four
and champions once that region's league is cleared, professors once you have met them.
Each vacationer has a holiday line and two lines about their own life; around them sit shared pools for the holiday,
the islands (shared and per isle) and the weather. The game rotates through all of them."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tourist_lines as TL

# (trainer constant or 0, object graphic, kind LEADER/E4/CHAMP/PROF, region 0 Johto 1 Kanto 2 Hoenn, name,
#  a holiday line, two lines about their own life). The name is put in front of every personal line.
VIPS = [
    ('TRAINER_FALKNER_1_HNS', 'FALKNER_HNS', 'LEADER', 0, 'FALKNER',
     "I finally got a week off from the GYM. The birds can wait.",
     "I'm training my own way now. Father's birds, my own rules.",
     "My PIDGEOTTO still sits on my head when I nap. Every time."),
    ('TRAINER_BUGSY_1_HNS', 'BUGSY_HNS', 'LEADER', 0, 'BUGSY',
     "I'm here to research ALOLA's bugs. It's not a vacation, it's fieldwork!",
     "My notebooks are full of bug data. I'm going to write a book someday.",
     "KURT makes the best BALLS in AZALEA. He says I talk too much about bugs."),
    ('TRAINER_WHITNEY_1_HNS', 'WHITNEY_HNS', 'LEADER', 0, 'WHITNEY',
     "I'm here for the malasadas. Don't tell MILTANK, it gets jealous.",
     "I cried after my first GYM loss. Now I bring MILTANK everywhere.",
     "The GAME CORNER in GOLDENROD is fun, but the beach wins today."),
    ('TRAINER_MORTY_1_HNS', 'MORTY_HNS', 'LEADER', 0, 'MORTY',
     "I saw a ghost on the beach. It was just a sheet. Disappointing.",
     "I'm training to see the future in the mist. Not very good at it yet.",
     "The old tower in ECRUTEAK hums at night. I find it relaxing."),
    ('TRAINER_CHUCK_1_HNS', 'CHUCK_HNS', 'LEADER', 0, 'CHUCK',
     "I trained under a waterfall here. The water was warm. Suspicious!",
     "My wife tells me to relax. So I'm bench-pressing a boulder on the sand.",
     "I punched the sea for an hour. It didn't flinch. Respect."),
    ('TRAINER_JASMINE_1_HNS', 'JASMINE_HNS', 'LEADER', 0, 'JASMINE',
     "The sea is so bright here. My STEELIX keeps squinting.",
     "I'm still shy, but my STEELIX stands up for me.",
     "I miss the lighthouse and AMPHAROS's glow. It's too sunny here to tell."),
    ('TRAINER_PRYCE_1_HNS', 'PRYCE_HNS', 'LEADER', 0, 'PRYCE',
     "These old bones like the warmth. I should have retired here years ago.",
     "I've watched MAHOGANY's snow for sixty years. This is my first palm tree.",
     "My students keep calling me old. I keep beating them."),
    ('TRAINER_CLAIR_1_HNS', 'CLAIR_HNS', 'LEADER', 0, 'CLAIR',
     "Don't look at me like that. Even DRAGON tamers take holidays.",
     "LANCE is my cousin. He acts like the cool one. I let him.",
     "The GYM test in BLACKTHORN is hard on purpose. I'm proud of that."),
    ('TRAINER_WILL_1_HNS', 'WILL_HNS', 'E4', 0, 'WILL',
     "I foresaw this beach. Of course I did. I'm a psychic.",
     "I read minds for a living, and I've never heard a quieter beach.",
     "The ELITE FOUR is a lot of pressure. Here, nobody thinks about me."),
    ('TRAINER_KOGA_1_HNS', 'KOGA_HNS', 'E4', 0, 'KOGA',
     "A ninja on holiday. Nobody will ever guess. ...Not even you. Oh.",
     "My daughter JANINE runs the GYM. I pretend I'm retired.",
     "I taught her everything except how to take a vacation."),
    ('TRAINER_BRUNO_1_HNS', 'BRUNO_HNS', 'E4', 0, 'BRUNO',
     "I do my push-ups on the sand now. Harder, and the view is better.",
     "I've lifted every rock on this beach. Not one was heavy enough.",
     "ONIX and I meditate at dawn. It's the only quiet I get."),
    ('TRAINER_KAREN_1_HNS', 'KAREN_HNS', 'E4', 0, 'KAREN',
     "The sunsets here are acceptable. I will allow it.",
     "People say I'm cold. I call it having standards.",
     "I let my UMBREON nap in the shade. It earned it."),
    ('TRAINER_LANCE_1_HNS', 'LANCE_HNS', 'CHAMP', 0, 'LANCE',
     "A CHAMPION's work never ends, but my DRAGONITE deserves a swim too.",
     "CLAIR texts me every hour. I'm ignoring her.",
     "A champion is supposed to stay calm. I'm calm. Very calm."),
    ('0', 'ELM_HNS', 'PROF', 0, 'PROF. ELM',
     "I'm studying ALOLA's regional forms. What a fascinating island ecosystem!",
     "My assistants are surely swamped back in NEW BARK. I should call. Later.",
     "My students' talents always surprise me. I just point the way."),
    ('TRAINER_BROCK_HNS', 'BROCK_HNS', 'LEADER', 1, 'BROCK',
     "I cooked for the whole beach yesterday. Rock-solid curry!",
     "I wanted to be a breeder once. Now I'm a GYM LEADER who cooks.",
     "PEWTER is quiet. The sea here is louder than I thought."),
    ('TRAINER_MISTY_HNS', 'MISTY_HNS', 'LEADER', 1, 'MISTY',
     "A place with more water than my GYM. I'm thrilled!",
     "My sisters run the GYM while I'm away. It's never tidy afterwards.",
     "I'm going to be the best water trainer. Someday. Probably today."),
    ('TRAINER_LTSURGE_HNS', 'SURGE_HNS', 'LEADER', 1, 'LT. SURGE',
     "Hey kid! The surf's electric here. Try not to fry your board.",
     "I served in a war, kid. A beach is nothing.",
     "My RAICHU's tan is getting better than mine."),
    ('TRAINER_ERIKA_HNS', 'ERIKA_HNS', 'LEADER', 1, 'ERIKA',
     "I pressed some local flowers into my tea book. Lovely.",
     "I almost fell asleep at my own GYM once. I'm not ashamed.",
     "I'm bringing seeds home. The GYM garden will thank me."),
    ('TRAINER_JANINE_HNS', 'JANINE_HNS', 'LEADER', 1, 'JANINE',
     "Dad says a ninja trains on vacation. I ignored him.",
     "Dad says I'm not ready. I say he's never taken a holiday.",
     "My ninja training includes napping. That's what I tell everyone."),
    ('TRAINER_SABRINA_HNS', 'SABRINA_HNS', 'LEADER', 1, 'SABRINA',
     "I sense this whole beach is thinking about lunch.",
     "I used to care only about winning. The beach is teaching me patience.",
     "I don't sense any trouble today. It's unsettling."),
    ('TRAINER_BLAINE_HNS', 'BLAINE_HNS', 'LEADER', 1, 'BLAINE',
     "Hot springs? Ha! I'm a volcano man. Bring on the lava rocks!",
     "CINNABAR feels different these days. These waves remind me of it.",
     "Riddles, heat and maybe some shade. That's all I need."),
    ('TRAINER_BLUE_HNS', 'BLUE_HNS', 'LEADER', 1, 'BLUE',
     "Smell that sea air? Can't beat it. Well, you might. Barely.",
     "Gramps still calls me for everything. My phone's on airplane mode.",
     "Winning isn't enough. It's more fun when a rival does the work."),
    ('TRAINER_ELITE_FOUR_LORELEI', 'LORELEI', 'E4', 1, 'LORELEI',
     "I love the cold, but the tide pools here win me over.",
     "I collect dolls, and now seashells. It's getting out of hand.",
     "Ice types hate sand. My LAPRAS doesn't mind at all."),
    ('TRAINER_ELITE_FOUR_AGATHA', 'AGATHA', 'E4', 1, 'AGATHA',
     "Young people and their beaches! I prefer shade and a good cackle.",
     "OAK and I go back a long way. I've never let him forget it.",
     "My GENGAR is haunting the hotel. The staff adores it."),
    ('TRAINER_BLUE_2_HNS', 'BLUE_HNS', 'CHAMP', 1, 'CHAMPION BLUE',
     "Gramps sent me here for a rest. I'd rather be battling, honestly.",
     "Being champion means waiting for the next challenger. I hate waiting.",
     "GREEN thinks I'm bossy. GREEN is right."),
    ('0', 'PROF_OAK_HNS', 'PROF', 1, 'PROF. OAK',
     "Ah, ALOLA! Such strange and wonderful forms. Splendid!",
     "Fifty years of field notes and I'm still a beginner.",
     "My grandson says I'm too old for the tropics. Ha!"),
    ('TRAINER_ROXANNE_1', 'ROXANNE', 'LEADER', 2, 'ROXANNE',
     "I'm taking notes on ALOLA's rocks. I can't help it!",
     "I'm still a student at heart. Every new rock is a lesson.",
     "RUSTBORO feels so far away. Then again, sand is a rock too."),
    ('TRAINER_BRAWLY_1', 'BRAWLY', 'LEADER', 2, 'BRAWLY',
     "The waves here are huge. I'm surfing until my arms give out!",
     "I trained on DEWFORD's waves. These are bigger. Gorgeous.",
     "Opponents call me relaxed. I call it balance."),
    ('TRAINER_WATTSON_1', 'WATTSON', 'LEADER', 2, 'WATTSON',
     "Wahahaha! The sun! Free power! I love ALOLA already!",
     "My newest invention could power all of ALOLA! If it stopped blowing fuses.",
     "MAUVILLE's GYM is a puzzle I built with love."),
    ('TRAINER_FLANNERY_1', 'FLANNERY', 'LEADER', 2, 'FLANNERY',
     "It's hot, but my GYM is hotter. I feel right at home here!",
     "Grandpa's stories still inspire me. I never stop learning.",
     "LAVARIDGE's springs are hot. The sea here is the opposite. Interesting!"),
    ('TRAINER_NORMAN_1', 'NORMAN', 'LEADER', 2, 'NORMAN',
     "I took the family here once. The kids still talk about it.",
     "Leader by day, father all day. I'm terrible at switching off.",
     "My kid battles better than I do now. Don't tell them."),
    ('TRAINER_WINONA_1', 'WINONA', 'LEADER', 2, 'WINONA',
     "Flying over the islands was a dream. The wind here is gentle.",
     "I'm used to the open sky. The sea wind is new to me.",
     "FORTREE's treehouses are something, but a beach hut is almost better."),
    ('TRAINER_JUAN_1', 'JUAN', 'LEADER', 2, 'JUAN',
     "The water lilies here are so elegant. I approve, most heartily.",
     "I taught WALLACE everything he knows about grace.",
     "SOOTOPOLIS is lovely, but so is a lagoon."),
    ('TRAINER_SIDNEY', 'SIDNEY', 'E4', 2, 'SIDNEY',
     "Vacations are for us wild ones. Rock on!",
     "I used to fight everyone. Now I fight everyone on holiday.",
     "My MIGHTYENA howls at the surf. It's a duet."),
    ('TRAINER_PHOEBE', 'PHOEBE', 'E4', 2, 'PHOEBE',
     "The spirits here hum along with the surf. It's lovely.",
     "Ghost types love islands. They're so sentimental.",
     "My SHUPPET follows me everywhere. It likes the sand."),
    ('TRAINER_GLACIA', 'GLACIA', 'E4', 2, 'GLACIA',
     "It's warm. Too warm. Somebody bring me shaved ice.",
     "I come from the snowy north. I complained, then fell in love with it.",
     "SNORUNT would melt here. I left mine with a sitter."),
    ('TRAINER_DRAKE', 'DRAKE', 'E4', 2, 'DRAKE',
     "I'm a sea captain on leave. ALOLA is the best port I've seen.",
     "I sailed the world for dragons. ALOLA's are rare, but real.",
     "A captain rests his ship on an island like this."),
    ('TRAINER_WALLACE', 'WALLACE', 'CHAMP', 2, 'WALLACE',
     "A splendid stage for a splendid beach day. Don't you agree?",
     "Beauty is a discipline. I practice it daily.",
     "SOOTOPOLIS looks like a painting from above. ALOLA looks like a postcard."),
    ('TRAINER_STEVEN', 'STEVEN', 'CHAMP', 2, 'STEVEN',
     "I've been collecting stones from the shore. A rare find or two!",
     "My father's company keeps asking me to visit. I keep saying next week.",
     "Rocks are stories. I'm reading them on this shore."),
    ('0', 'PROF_BIRCH', 'PROF', 2, 'PROF. BIRCH',
     "I'm here to study wild POKéMON. My family calls it a vacation.",
     "My kids think fieldwork is a hobby. It's my whole life.",
     "A ZIGZAGOON chased me yesterday. I'm still recovering."),
]

VACATION = [
    "ALOLA is paradise! No challengers, no paperwork, just sun and sea.",
    "I could get used to this. Warm sand, cool drinks, friendly rivals.",
    "Everyone here is on holiday. Even the toughest trainers smile!",
    "Don't tell anyone where I am. The GYM can run itself for a week.",
    "I packed three swimsuits and one badge case. Guess which I'm using.",
    "The malasadas here are unreal. I've had six. Don't count.",
    "I keep meeting trainers from other regions. It's a strange little family.",
    "The boat ride over was the longest I've ever taken. Totally worth it.",
]
# Shared island comments, then four per isle (Melemele, Akala, Ula-ula, Poni).
ISLAND_SHARED = [
    "Four islands, four moods. I want to see them all before I go.",
    "Everyone on the ferry was smiling. I'm starting to see why.",
    "The locals are so friendly. They share their food with total strangers.",
    "I heard each isle has a guardian watching over it. I believe it.",
    "The POKéMON here are different from back home. I keep staring at them.",
    "I bought a flower necklace. I'm never taking it off.",
]
ISLAND_EACH = [
    ["MELEMELE has the softest sand I've ever stepped on.",
     "MELEMELE is the friendliest isle. Everyone waves!",
     "I'm told the beach here is where every trip begins.",
     "Something on MELEMELE feels watchful but kind."],
    ["AKALA's forest smells like rain and bugs. I love it.",
     "The cliffs on AKALA are steep. Watch your step, friend.",
     "I found a cave on AKALA that echoes my voice perfectly.",
     "AKALA has the best food stalls. Follow the smell."],
    ["ULA'ULA has snow on its peak. In the tropics! Imagine that.",
     "A haze hangs over ULA'ULA's volcano. Beautiful and a bit scary.",
     "The market on ULA'ULA sells every souvenir you can dream of.",
     "The stars over ULA'ULA are brighter than any I've seen."],
    ["PONI is quiet. The big canyon echoes at night.",
     "The ruins on PONI make me feel very small.",
     "The ocean off PONI feels ancient, like it remembers everything.",
     "I heard the sea glows near PONI on some nights."],
]

RAIN = [
    "Rain in paradise? The malasadas taste better indoors, I say.",
    "A shower! Perfect weather for watching the sea from a porch.",
    "Even the rain is warm here. I might just stay out in it.",
    "The locals say the rain here never lasts. I hope it does, a little.",
    "I forgot my umbrella. Honestly, I'm fine with being wet.",
]
STORM = [
    "That sky looks angry. I'll stay near the POKéMON CENTER today.",
    "Thunder over the sea. Gorgeous, and a little scary.",
    "My ELECTRIC types are thrilled. The rest of us are hiding.",
    "Storm season in the tropics. Nobody warned me. Wow.",
]
CLEAR = [
    "Not a cloud in the sky. This is why I came all this way!",
    "Perfect day. The sea is glittering and nobody is calling me.",
    "I've been in the sun all day. I may be the color of a CHARMELEON.",
    "Look at that sky! I'd pay to have this view back home.",
    "Clear skies all week, they say. I love this place.",
]
CLOUD = [
    "Cloudy, but warm. The sea doesn't care, and neither do I.",
    "A few clouds never hurt a beach day. Want a malasada?",
    "Clouds are good for photos. Everything is so soft and gold.",
    "The clouds might clear by noon. Or not. I'm relaxed.",
]


def cstr(t):
    return 'COMPOUND_STRING("%s")' % TL.wrap(t)


def arr(name, items):
    return 'static const u8 *const %s[] = {\n%s\n};\n' % (name, '\n'.join('    ' + cstr(t) + ',' for t in items))


def main(root):
    with open(os.path.join(root, 'src/data/vip_vacation.h'), 'w') as f:
        f.write('// Generated by tools/vip_vacation.py -- edit that file, not this one.\n')
        f.write('static const struct Vip sVips[] = {\n')
        for tr, gfx, kind, reg, name, vac, l1, l2 in VIPS:
            f.write('    {%s, OBJ_EVENT_GFX_%s, VIP_%s, %d, %s, {%s, %s}},\n' % (
                tr, gfx, kind, reg, cstr(name + ': ' + vac), cstr(name + ': ' + l1), cstr(name + ': ' + l2)))
        f.write('};\n')
        for n, items in (('sVipVacation', VACATION), ('sVipIslandShared', ISLAND_SHARED), ('sVipRain', RAIN),
                         ('sVipStorm', STORM), ('sVipClear', CLEAR), ('sVipCloud', CLOUD)):
            f.write(arr(n, items))
        f.write('static const u8 *const sVipIsland[%d][4] = {\n' % len(ISLAND_EACH))
        for row in ISLAND_EACH:
            f.write('    {%s},\n' % ', '.join(cstr(t) for t in row))
        f.write('};\n')
    print(len(VIPS), 'vacationers')


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else '.')
