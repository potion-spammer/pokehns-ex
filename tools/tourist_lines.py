#!/usr/bin/env python3
"""Source of truth for the Town Crowds dialogue. Writes src/data/tourist_lines.h and docs/TOWN_CROWDS_TABLES.md.
Fields: category, where it can be heard (J/K/H), tourist origin (J/K/H or -), town (O/G/V/L or *), gate, weather, text.
Text is wrapped to 36 chars per line, two lines per box."""
import textwrap, sys, os

TOWNS = {'*': 0xFF, 'O': 0, 'G': 1, 'V': 2, 'L': 3}
TOWN_NAMES = {'*': 'any town', 'O': 'Olivine', 'G': 'Goldenrod', 'V': 'Vermilion', 'L': 'Lilycove'}
GATES = ['none', 'hof', 'johto_champ', 'kanto_champ', 'hoenn_champ', 'radio', 'johto_sweep', 'kanto_title',
         'train', 'snorlax', 'truce', 'giovanni', 'lilycove']
GATE_DESC = {'none': 'always', 'hof': 'after any Hall of Fame', 'johto_champ': 'after clearing the Johto E4',
             'kanto_champ': 'after clearing the Kanto E4', 'hoenn_champ': 'after clearing the Hoenn E4',
             'radio': 'Radio Tower freed', 'johto_sweep': 'other hero swept Johto (badge 8)',
             'kanto_title': 'partner took Kanto (badge 10)', 'train': 'Magnet Train fixed',
             'snorlax': 'Vermilion Snorlax moved', 'truce': 'Aqua/Magma truce',
             'giovanni': 'Giovanni defeated', 'lilycove': 'Lilycove reached'}
CATS = ['LOCAL', 'EVENT', 'TOURIST', 'CHAMP', 'WEATHER']
L = []
def add(cat, dest, origin, town, gate, weather, text):
    L.append((cat, dest, origin, town, gate, weather, text))

# ---------------- LOCALS ----------------
for t in ["OLIVINE's lighthouse keeps the whole\ncoast safe. Even the sleepy ones\nstay up for it.",
          "The sailors here can tell the\nweather from the smell of the sea.",
          "Ships come and go all day. I never\nget tired of watching them.",
          "JASMINE trains hard at the GYM.\nShe never complains, not once.",
          "The cafe near the harbor makes the\nbest sailor's stew in JOHTO."]:
    add('LOCAL', 'J', '-', 'O', 'none', 'any', t)
for t in ["GOLDENROD is the biggest city in\nJOHTO. You can get lost in it!",
          "The DEPT. STORE has a sale every\nweek. My wallet never recovers.",
          "I take the underground path when\nthe crowds get too thick up here.",
          "The RADIO TOWER makes the whole\ncity feel important.",
          "WHITNEY's MILTANK is no joke. I\nhave the bruises to prove it."]:
    add('LOCAL', 'J', '-', 'G', 'none', 'any', t)
for t in ["VERMILION is a port town. Half of\nKANTO's cargo comes through here.",
          "LT. SURGE's GYM has a lock puzzle.\nI got stuck in there for an hour!",
          "The FAN CLUB is always packed.\nEveryone loves talking about their\nPOKéMON.",
          "Sailors from all over dock here.\nThe harbor is never quiet."]:
    add('LOCAL', 'K', '-', 'V', 'none', 'any', t)
for t in ["LILYCOVE has a department store\nand a contest hall. We have it all!",
          "I like to watch the ferries pull\ninto the harbor.",
          "The MUSEUM here has some odd\nexhibits. Worth a visit.",
          "Contest fans fill this city every\nweekend. It gets lively!"]:
    add('LOCAL', 'H', '-', 'L', 'none', 'any', t)
# region-wide locals
add('LOCAL', 'J', '-', '*', 'none', 'any', "JOHTO is quiet, but it has plenty of\nhistory in every corner.")
add('LOCAL', 'J', '-', '*', 'none', 'any', "My grandpa says the old towers here\nare older than anyone can count.")
add('LOCAL', 'K', '-', '*', 'none', 'any', "KANTO is busy these days. Trainers\nare coming and going all the time.")
add('LOCAL', 'K', '-', '*', 'none', 'any', "I grew up in KANTO. I would never\nlive anywhere else.")
add('LOCAL', 'H', '-', '*', 'none', 'any', "HOENN's weather is always changing.\nYou get used to it eventually.")
add('LOCAL', 'H', '-', '*', 'none', 'any', "People say HOENN has the most\nPOKéMON in the world. I believe it.")

# ---------------- EVENTS (gated) ----------------
add('EVENT', 'J', '-', '*', 'radio', 'any', "The RADIO TOWER is back to normal.\nI missed my favorite programs!")
add('EVENT', 'J', '-', '*', 'radio', 'any', "Those strange broadcasts are gone.\nThe radio sounds sweet again.")
add('EVENT', 'JK', '-', '*', 'johto_sweep', 'any', "I heard a trainer swept every GYM in\nJOHTO. Hardly lost a battle!")
add('EVENT', 'JK', '-', '*', 'kanto_title', 'any', "There is a new face at the top of\nKANTO's league. People are buzzing.")
add('EVENT', 'JK', '-', '*', 'train', 'any', "The MAGNET TRAIN runs again!\nJOHTO to KANTO in no time.")
add('EVENT', 'K', '-', '*', 'snorlax', 'any', "That huge SNORLAX finally moved.\nThe road feels wide open now.")
add('EVENT', 'J', '-', '*', 'train', 'any', "More people come through JOHTO since\nthe train started running again.")
add('EVENT', 'H', '-', '*', 'truce', 'any', "TEAM AQUA and TEAM MAGMA stopped\nfighting. The whole coast sighed.")
add('EVENT', 'JKH', '-', '*', 'giovanni', 'any', "They finally stopped GIOVANNI. I\nsleep a lot easier these days.")
add('EVENT', 'K', '-', 'V', 'snorlax', 'any', "The SNORLAX that blocked VERMILION\nwas hauled off. Quiet at last!")

# ---------------- CHAMPION RECOGNITION ----------------
add('CHAMP', 'J', '-', '*', 'johto_champ', 'any', "Wait... you're the one who beat the\nJOHTO LEAGUE! Can I shake your hand?")
add('CHAMP', 'J', '-', '*', 'johto_champ', 'any', "They put your name in the HALL OF\nFAME. My kids talk about it daily.")
add('CHAMP', 'K', '-', '*', 'kanto_champ', 'any', "You cleared the KANTO LEAGUE! The\nwhole town has been talking.")
add('CHAMP', 'K', '-', '*', 'kanto_champ', 'any', "I saw you on the news. Champion\nmaterial, no doubt about it!")
add('CHAMP', 'H', '-', '*', 'hoenn_champ', 'any', "Aren't you the new HOENN CHAMPION?\nThe whole coast is proud of you.")
add('CHAMP', 'H', '-', '*', 'hoenn_champ', 'any', "I watched your final battle from the\ncrowd. My heart is still racing!")
add('CHAMP', 'JKH', '-', '*', 'hof', 'any', "Some trainers have been to the HALL\nOF FAME more than once. Amazing.")

# ---------------- WEATHER ----------------
add('WEATHER', 'JKH', '-', '*', 'none', 'rain', "Rain again... At least the POKéMON\nseem to enjoy it.")
add('WEATHER', 'JKH', '-', '*', 'none', 'rain', "Don't forget your umbrella. I\nlearned that the hard way.")
add('WEATHER', 'JKH', '-', '*', 'none', 'clear', "What a beautiful day for a walk!\nEven my POKéMON are smiling.")
add('WEATHER', 'JKH', '-', '*', 'none', 'clear', "Sunny skies! It is a good day to\nbe a trainer.")
add('WEATHER', 'H', '-', '*', 'none', 'rain', "Rain is a blessing in HOENN. Plants\nand POKéMON both love it.")

# ---------------- TOURISTS: from HOENN (heard in JOHTO / KANTO) ----------------
for t in ["I came on the new cruise from\nHOENN. JOHTO is so calm!",
          "In HOENN we have sea and sun.\nHere you have towers and history.",
          "I never saw so many old temples\nback home in HOENN."]:
    add('TOURIST', 'J', 'H', '*', 'none', 'any', t)
add('TOURIST', 'J', 'H', 'O', 'none', 'any', "The ferry from HOENN docks right\nhere in OLIVINE. What a lovely port!")
add('TOURIST', 'J', 'H', 'O', 'none', 'any', "I came to see the OLIVINE lighthouse.\nWe do not have one like it at home.")
add('TOURIST', 'J', 'H', 'G', 'none', 'any', "GOLDENROD is bigger than any city\nin HOENN! I got lost twice already.")
add('TOURIST', 'J', 'H', 'G', 'none', 'any', "Our DEPT. STORE in LILYCOVE is big,\nbut yours has seven floors!")
add('TOURIST', 'K', 'H', '*', 'none', 'any', "HOENN to KANTO by sea and rail!\nTravel has never been this easy.")
add('TOURIST', 'K', 'H', '*', 'none', 'any', "People in KANTO walk so fast! In\nHOENN we take our time.")
add('TOURIST', 'K', 'H', 'V', 'none', 'any', "VERMILION has a lovely port. It\nreminds me of SLATEPORT back home.")
add('TOURIST', 'K', 'H', 'V', 'none', 'any', "I came all the way from HOENN to\nsee the VERMILION GYM. Shocking!")

# ---------------- TOURISTS: from KANTO (heard in JOHTO / HOENN) ----------------
for t in ["KANTO and JOHTO are so close now.\nI visit every weekend!",
          "I took the MAGNET TRAIN from KANTO.\nIt was smooth as silk.",
          "JOHTO is so peaceful compared to\nthe bustle back in KANTO."]:
    add('TOURIST', 'J', 'K', '*', 'none', 'any', t)
add('TOURIST', 'J', 'K', 'O', 'none', 'any', "In KANTO we only dream of a port\nlike OLIVINE's. The view is great!")
add('TOURIST', 'J', 'K', 'G', 'none', 'any', "GOLDENROD is like a second home\nsince the train opened. Shopping!")
add('TOURIST', 'H', 'K', '*', 'none', 'any', "I came from KANTO on the SS ANNE.\nHOENN is warm and gorgeous!")
add('TOURIST', 'H', 'K', '*', 'none', 'any', "KANTO is crowded. HOENN lets me\nbreathe a bit.")
add('TOURIST', 'H', 'K', 'L', 'none', 'any', "LILYCOVE is my favorite stop so far.\nThat harbor is wonderful!")
add('TOURIST', 'H', 'K', 'L', 'none', 'any', "I want to see a POKéMON CONTEST here.\nWe do not have them in KANTO.")

# ---------------- TOURISTS: from JOHTO (heard in KANTO / HOENN) ----------------
for t in ["I take the MAGNET TRAIN to work\nevery day. It is so convenient!",
          "JOHTO is quiet, but KANTO is full\nof energy. I love both.",
          "I came to KANTO for the shopping.\nThe train made it so easy!"]:
    add('TOURIST', 'K', 'J', '*', 'none', 'any', t)
add('TOURIST', 'K', 'J', 'V', 'none', 'any', "VERMILION's GYM is famous even in\nJOHTO. I had to challenge it.")
add('TOURIST', 'K', 'J', 'V', 'none', 'any', "The ships here are so big! In JOHTO\nwe only have little ferries.")
add('TOURIST', 'H', 'J', '*', 'none', 'any', "JOHTO to HOENN in a day! The world\nis getting smaller.")
add('TOURIST', 'H', 'J', '*', 'none', 'any', "Back in JOHTO it is all old towers.\nHere it is beaches and sunshine!")
add('TOURIST', 'H', 'J', 'L', 'none', 'any', "LILYCOVE's market is something else.\nWe do not have anything like it!")
add('TOURIST', 'H', 'J', 'L', 'none', 'any', "I came for the CONTEST HALL. The\nstage is glorious.")

def wrap(s):
    out = []
    for para in s.split('\n'):
        pass
    lines = []
    for para in s.split('\n'):
        lines.append(para)
    # re-wrap whole text greedily to 36 columns, two lines per box
    words = ' '.join(lines).split()
    rows, cur = [], ''
    for w in words:
        if len(cur) + len(w) + (1 if cur else 0) > 36:
            rows.append(cur); cur = w
        else:
            cur = (cur + ' ' + w) if cur else w
    rows.append(cur)
    res = ''
    for i, r in enumerate(rows):
        if i == 0: res = r
        elif i % 2 == 1: res += '\\n' + r
        else: res += '\\p' + r
    return res

def dest_mask(d):
    return ' | '.join(['TOURIST_DEST_J' if 'J' in d else '', 'TOURIST_DEST_K' if 'K' in d else '', 'TOURIST_DEST_H' if 'H' in d else '']).strip(' |').replace('  ', ' ')

def main(root):
    with open(os.path.join(root, 'src/data/tourist_lines.h'), 'w') as f:
        f.write('// Generated by tools/tourist_lines.py -- edit that file, not this one.\n')
        for c, d, o, t, g, w, text in L:
            parts = [d_ for d_ in [('TOURIST_DEST_J' if 'J' in d else ''), ('TOURIST_DEST_K' if 'K' in d else ''), ('TOURIST_DEST_H' if 'H' in d else '')] if d_]
            f.write('    {TOURIST_CAT_%s, %s, %s, %s, TOURIST_GATE_%s, TOURIST_WEATHER_%s, COMPOUND_STRING("%s")},\n' % (
                c, ' | '.join(parts), {'-': 'TOURIST_ORIGIN_NONE', 'J': 'TOURIST_ORIGIN_J', 'K': 'TOURIST_ORIGIN_K', 'H': 'TOURIST_ORIGIN_H'}[o],
                '0xFF' if t == '*' else str(TOWNS[t]), g.upper(), w.upper(), wrap(text)))
    os.makedirs(os.path.join(root, 'docs'), exist_ok=True)
    with open(os.path.join(root, 'docs/TOWN_CROWDS_TABLES.md'), 'w') as f:
        f.write('# Town Crowds: dialogue tables\n\nGenerated from `tools/tourist_lines.py`. Edit the lines there, then run `python3 tools/tourist_lines.py`.\n\n')
        for c in CATS:
            f.write('## %s\n\n| Heard in | From | Town | When | Weather | Line |\n|---|---|---|---|---|---|\n' % c.title())
            for cc, d, o, t, g, w, text in L:
                if cc != c: continue
                f.write('| %s | %s | %s | %s | %s | %s |\n' % (d, {'-': '-', 'J': 'Johto', 'K': 'Kanto', 'H': 'Hoenn'}[o], TOWN_NAMES[t], GATE_DESC[g], w, text.replace('\n', ' ')))
            f.write('\n')
    print(len(L), 'lines')

if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else '.')
