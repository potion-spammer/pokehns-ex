#!/usr/bin/env python3
"""Source of truth for the Town Crowds dialogue. Writes src/data/tourist_lines.h and docs/TOWN_CROWDS_TABLES.md.
Fields: category, where it can be heard (J/K/H), tourist origin (J/K/H or -), town key (see TOWN_LIST, or *), gate, weather, text.
Text is wrapped to 36 chars per line, two lines per box."""
import textwrap, sys, os

# Every crowd town: (key, display name, region J/K/H, region map section). The position in this list is the town id.
TOWN_LIST = [
    ('NEW_BARK', 'New Bark', 'J', 'MAPSEC_NEW_BARK_TOWN'), ('CHERRYGROVE', 'Cherrygrove', 'J', 'MAPSEC_CHERRYGROVE_CITY'),
    ('VIOLET', 'Violet', 'J', 'MAPSEC_VIOLET_CITY'), ('AZALEA', 'Azalea', 'J', 'MAPSEC_AZALEA_TOWN'),
    ('GOLDENROD', 'Goldenrod', 'J', 'MAPSEC_GOLDENROD_CITY'), ('ECRUTEAK', 'Ecruteak', 'J', 'MAPSEC_ECRUTEAK_CITY'),
    ('OLIVINE', 'Olivine', 'J', 'MAPSEC_OLIVINE_CITY'), ('CIANWOOD', 'Cianwood', 'J', 'MAPSEC_CIANWOOD_CITY'),
    ('MAHOGANY', 'Mahogany', 'J', 'MAPSEC_MAHOGANY_TOWN'), ('BLACKTHORN', 'Blackthorn', 'J', 'MAPSEC_BLACKTHORN_CITY'),
    ('PALLET', 'Pallet', 'K', 'MAPSEC_PALLET_TOWN'), ('VIRIDIAN', 'Viridian', 'K', 'MAPSEC_VIRIDIAN_CITY'),
    ('PEWTER', 'Pewter', 'K', 'MAPSEC_PEWTER_CITY'), ('CERULEAN', 'Cerulean', 'K', 'MAPSEC_CERULEAN_CITY'),
    ('VERMILION', 'Vermilion', 'K', 'MAPSEC_VERMILION_CITY'), ('LAVENDER', 'Lavender', 'K', 'MAPSEC_LAVENDER_TOWN'),
    ('CELADON', 'Celadon', 'K', 'MAPSEC_CELADON_CITY'), ('FUCHSIA', 'Fuchsia', 'K', 'MAPSEC_FUCHSIA_CITY'),
    ('SAFFRON', 'Saffron', 'K', 'MAPSEC_SAFFRON_CITY'),
    ('OLDALE', 'Oldale', 'H', 'MAPSEC_OLDALE_TOWN'), ('PETALBURG', 'Petalburg', 'H', 'MAPSEC_PETALBURG_CITY'),
    ('RUSTBORO', 'Rustboro', 'H', 'MAPSEC_RUSTBORO_CITY'), ('DEWFORD', 'Dewford', 'H', 'MAPSEC_DEWFORD_TOWN'),
    ('SLATEPORT', 'Slateport', 'H', 'MAPSEC_SLATEPORT_CITY'), ('MAUVILLE', 'Mauville', 'H', 'MAPSEC_MAUVILLE_CITY'),
    ('VERDANTURF', 'Verdanturf', 'H', 'MAPSEC_VERDANTURF_TOWN'), ('FALLARBOR', 'Fallarbor', 'H', 'MAPSEC_FALLARBOR_TOWN'),
    ('LAVARIDGE', 'Lavaridge', 'H', 'MAPSEC_LAVARIDGE_TOWN'), ('FORTREE', 'Fortree', 'H', 'MAPSEC_FORTREE_CITY'),
    ('LILYCOVE', 'Lilycove', 'H', 'MAPSEC_LILYCOVE_CITY'), ('MOSSDEEP', 'Mossdeep', 'H', 'MAPSEC_MOSSDEEP_CITY'),
    ('SOOTOPOLIS', 'Sootopolis', 'H', 'MAPSEC_SOOTOPOLIS_CITY'), ('PACIFIDLOG', 'Pacifidlog', 'H', 'MAPSEC_PACIFIDLOG_TOWN'),
    ('MELEMELE', 'Melemele Isle', 'A', 'MAPSEC_MELEMELE_ISLAND'), ('AKALA', 'Akala Isle', 'A', 'MAPSEC_AKALA_ISLAND'),
    ('ULAULA', 'Ula-ula Isle', 'A', 'MAPSEC_ULAULA_ISLAND'), ('PONI', 'Poni Isle', 'A', 'MAPSEC_PONI_ISLAND'),
]
assert len(TOWN_LIST) <= 40
# Larger cities show five people at once (2-3 tourist trainers, 2-3 passers-by); every other town shows three (1-2 of each).
LARGE_TOWNS = {'VIOLET', 'GOLDENROD', 'ECRUTEAK', 'OLIVINE', 'BLACKTHORN', 'VIRIDIAN', 'CERULEAN', 'VERMILION', 'CELADON',
               'FUCHSIA', 'SAFFRON', 'RUSTBORO', 'SLATEPORT', 'MAUVILLE', 'LILYCOVE', 'MOSSDEEP', 'SOOTOPOLIS'}
TOWNS = {'*': 0xFF}
TOWN_NAMES = {'*': 'any town'}
for _i, (_k, _n, _r, _m) in enumerate(TOWN_LIST):
    TOWNS[_k] = _i
    TOWN_NAMES[_k] = _n
ALIAS = {'O': 'OLIVINE', 'G': 'GOLDENROD', 'V': 'VERMILION', 'L': 'LILYCOVE'}
GATES = ['none', 'hof', 'johto_champ', 'kanto_champ', 'hoenn_champ', 'radio', 'johto_sweep', 'kanto_title',
         'train', 'snorlax', 'truce', 'giovanni', 'lilycove', 'tier2', 'tier3']
GATE_DESC = {'none': 'always', 'hof': 'after any Hall of Fame', 'johto_champ': 'after clearing the Johto E4',
             'kanto_champ': 'after clearing the Kanto E4', 'hoenn_champ': 'after clearing the Hoenn E4',
             'radio': 'Radio Tower freed', 'johto_sweep': 'other hero swept Johto (badge 8)',
             'kanto_title': 'partner took Kanto (badge 10)', 'train': 'Magnet Train fixed',
             'snorlax': 'Vermilion Snorlax moved', 'truce': 'Aqua/Magma truce',
             'giovanni': 'Giovanni defeated', 'lilycove': 'Lilycove reached', 'tier2': 'tier 2 gyms reopened',
             'tier3': 'tier 3 gyms reopened'}
CATS = ['LOCAL', 'EVENT', 'TOURIST', 'CHAMP', 'WEATHER']
L = []
def add(cat, dest, origin, town, gate, weather, text):
    town = ALIAS.get(town, town)
    assert town in TOWNS, town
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

# ---------------- LOCALS: the rest of the towns ----------------
LOCALS = {
 'NEW_BARK': ["The wind in NEW BARK always smells\nlike the sea. I never tire of it.",
              "PROF. ELM's lab is the busiest\nplace in town. Trainers come and go.",
              "It's a small town, but everyone\nhere knows everyone."],
 'CHERRYGROVE': ["CHERRYGROVE is the first stop for\nevery new trainer. I like watching them set off.",
                 "The sea air makes the flowers here\ngrow big and bright.",
                 "Old folks say you can tell a good\ntrainer by how they greet their POKéMON."],
 'VIOLET': ["The SPROUT TOWER sways, but it never\nfalls. I have checked.",
            "Early birds love VIOLET. The POKéMON\nare friendliest at dawn.",
            "The GYM here trains with birds. I\nalways find feathers in the street."],
 'AZALEA': ["AZALEA treats its SLOWPOKE like\nfamily. They're never in a hurry.",
            "KURT's POKé BALLS are the best\naround. Just don't rush him.",
            "The old well is quiet again. I\nlike it better that way."],
 'ECRUTEAK': ["The BURNED TOWER has a few stories.\nNone of them are cheerful.",
              "I came to watch the dancers. The\nKIMONO GIRLS are lovely.",
              "GHOST-type POKéMON are more polite\nthan you would think."],
 'CIANWOOD': ["The sea here is rough, but the folks\nare tougher.",
              "The PHARMACY sells a medicine that\nreally works. Ask for it.",
              "I come to watch the waves crash on\nthe rocks. It's relaxing."],
 'MAHOGANY': ["The shops here sell odd things.\nNever ask where they got them.",
              "The ICE PATH keeps my drinks cold\nall year round.",
              "The old ninja shops are a local\nfavorite. Souvenirs, mostly."],
 'BLACKTHORN': ["BLACKTHORN sits right by the DRAGON'S\nDEN. We're proud, and a bit nervous.",
                "Dragon trainers are all about\ndiscipline. Even the kids are serious.",
                "Mountain winds here are no joke.\nWear a jacket."],
 'PALLET': ["PALLET is small, but a lot of\nchampions started out here.",
            "PROF. OAK's lab is the pride of\nPALLET.",
            "My POKéMON naps on the porch all\nday. It's a quiet town."],
 'VIRIDIAN': ["VIRIDIAN FOREST is just north. I get\nlost in it every time.",
              "Trainers who pass through here are\nalways tough. It must be the forest.",
              "The old POKéMON ACADEMY teaches\nkids how to battle. Looks strict."],
 'PEWTER': ["The MUSEUM here is full of old rock\nsamples and fossils.",
            "BROCK is rock solid. Never skips\na day of training.",
            "The mountain air is clean, and the\nstone stays warm all day."],
 'CERULEAN': ["The waters around CERULEAN are clean\nand bright.",
              "MISTY's water shows are famous.\nBring a towel.",
              "CERULEAN has the best view of the\nbridges at night."],
 'LAVENDER': ["LAVENDER's tower is peaceful, not\nspooky. Mostly.",
              "The soft sounds of the radio carry\nacross the whole town.",
              "I like the quiet here. It helps\nme think."],
 'CELADON': ["The DEPT. STORE here has everything.\nI practically live there.",
             "The GAME CORNER is flashier than my\nwallet can handle.",
             "Everyone in CELADON carries a\nshopping bag. I don't blame them."],
 'FUCHSIA': ["The SAFARI ZONE is a trainer's dream.\nI go every weekend.",
             "KOGA's ninja training is no joke.\nNeither are his quirks.",
             "I like FUCHSIA. It feels like the\nwhole town is on vacation."],
 'SAFFRON': ["SAFFRON is huge, but it still feels\nlike one big family.",
             "The SILPH CO. building towers over\neverything. I get dizzy looking up.",
             "Psychic folks here are friendly,\nonce you get to know them."],
 'OLDALE': ["OLDALE is small, but it is right on\nthe way to everywhere.",
            "The POKéMON MART here is tiny, but\nit stocks all the essentials."],
 'PETALBURG': ["PETALBURG is NORMAN's town. The GYM\nis the pride of the city.",
               "The woods north of here are full\nof bugs and mysteries."],
 'RUSTBORO': ["The DEVON CORP. keeps RUSTBORO busy\nand prosperous.",
              "Stone and iron: that's RUSTBORO.\nEven the trainers are hardy."],
 'DEWFORD': ["DEWFORD is an island town. Everything\narrives by boat.",
             "The surf here is great. Even the\nPOKéMON like it."],
 'SLATEPORT': ["SLATEPORT's market is always crowded.\nI love it.",
               "Ships dock all day. This port\nnever sleeps.",
               "The MUSEUM is worth a visit, if you\nlike ships and science."],
 'MAUVILLE': ["MAUVILLE is the crossroads of HOENN.\nEveryone passes through.",
              "The BIKE SHOP is the heart of\nMAUVILLE. Cyclists love it."],
 'VERDANTURF': ["The air in VERDANTURF is so clean.\nIt fixes any bad day.",
                "The breeze from the tunnel keeps\nthe town cool all summer."],
 'FALLARBOR': ["FALLARBOR is quiet, aside from the\nresearchers.",
               "I swept the ash off my porch\nagain. It gets everywhere."],
 'LAVARIDGE': ["LAVARIDGE's hot springs are great for\ntired POKéMON.",
               "The steam makes the whole town\nsmell like eggs. You get used to it."],
 'FORTREE': ["FORTREE's treehouses sway in the\nwind. You get used to it.",
             "I'm not afraid of heights. Just\nof ladders."],
 'MOSSDEEP': ["The SPACE CENTER launches rockets,\nI swear. The ground shakes.",
              "The sea here is calm, which makes\nthe launches easy."],
 'SOOTOPOLIS': ["SOOTOPOLIS sits inside an old\ncrater. Neat, isn't it?",
                "The CAVE OF ORIGIN is still a\nmystery to most of us."],
 'PACIFIDLOG': ["PACIFIDLOG floats on the waves. I\nnever get seasick, even in storms.",
                "Fishing here is the best. The\nPOKéMON bite all day."],
}
_region_of = {k: r for k, n, r, m in TOWN_LIST}
for _key, _lines in LOCALS.items():
    for _t in _lines:
        add('LOCAL', _region_of[_key], '-', _key, 'none', 'any', _t)

# a few more region-wide locals so neighbouring towns do not repeat themselves
add('LOCAL', 'J', '-', '*', 'none', 'any', "The POKéMON here are calm. I think it\nis the old stone and the quiet air.")
add('LOCAL', 'J', '-', '*', 'none', 'any', "When I was young, the whole region\nwas one long walk. Now it is a world.")
add('LOCAL', 'K', '-', '*', 'none', 'any', "Every town in KANTO has its own\nsmell. I can tell where I am blind.")
add('LOCAL', 'K', '-', '*', 'none', 'any', "Stories about the old days are\neverywhere in KANTO. Ask anyone.")
add('LOCAL', 'H', '-', '*', 'none', 'any', "The tides come early in HOENN. The\nfishermen swear by them.")
add('LOCAL', 'H', '-', '*', 'none', 'any', "HOENN grows on you. Even when it\nrains for a week.")

# ---------------- EVENTS: the tiers ----------------
add('EVENT', 'JKH', '-', '*', 'tier2', 'any', "I heard the GYMS reopened with new\nteams. Even the leaders are nervous.")
add('EVENT', 'JKH', '-', '*', 'tier2', 'any', "The GYM LEADERS are training again.\nNo one is taking it easy this time.")
add('EVENT', 'JKH', '-', '*', 'tier3', 'any', "The strongest trainers in the world\nhave come to the GYMS. It's thrilling!")

# ---------------- WEATHER: the rare snow front ----------------
add('WEATHER', 'JK', '-', '*', 'none', 'snow', "Snow?! In this weather?! My POKéMON\nare freaking out, in a good way.")
add('WEATHER', 'JKH', '-', '*', 'none', 'snow', "That's hail mixed in with the snow.\nKeep your team close and warm!")
add('WEATHER', 'JK', '-', '*', 'none', 'snow', "I've lived here my whole life and\nI've never seen it snow like this.")
add('WEATHER', 'H', '-', '*', 'none', 'snow', "Snow in HOENN?! I must be dreaming.\nQuick, take a photo!")
add('WEATHER', 'H', '-', '*', 'none', 'snow', "Snow falling over the palm trees.\nI'll never forget this.")

# ---------------- TOURISTS: town-specific extras ----------------
add('TOURIST', 'J', 'H', 'ECRUTEAK', 'none', 'any', "The KIMONO GIRLS' dance is nothing\nlike our CONTESTS. It's beautiful.")
add('TOURIST', 'J', 'H', 'VIOLET', 'none', 'any', "I climbed the SPROUT TOWER. I'm\nstill dizzy, but the view was worth it.")
add('TOURIST', 'J', 'K', 'ECRUTEAK', 'none', 'any', "The BELL TOWER is the oldest thing I\nhave ever seen. Kind of spooky!")
add('TOURIST', 'J', 'K', 'BLACKTHORN', 'none', 'any', "I came all the way from KANTO to see\nthe DRAGON TAMERS' hometown.")
add('TOURIST', 'K', 'J', 'CELADON', 'none', 'any', "CELADON's DEPT. STORE is nuts! My\nbag is already full.")
add('TOURIST', 'K', 'J', 'SAFFRON', 'none', 'any', "The MAGNET TRAIN stops right here in\nSAFFRON. What a convenient trip!")
add('TOURIST', 'K', 'H', 'CERULEAN', 'none', 'any', "CERULEAN's bridges are lovely. In\nHOENN we have more beaches.")
add('TOURIST', 'K', 'H', 'LAVENDER', 'none', 'any', "LAVENDER TOWN is so calm. HOENN is\nmuch louder, believe me.")
add('TOURIST', 'H', 'J', 'RUSTBORO', 'none', 'any', "The stone buildings here remind me\nof the old towers back in JOHTO.")
add('TOURIST', 'H', 'J', 'SLATEPORT', 'none', 'any', "Our ports are small compared to\nSLATEPORT. It's impressive!")
add('TOURIST', 'H', 'K', 'MAUVILLE', 'none', 'any', "MAUVILLE is a busy crossroads! It\nreminds me of CELADON CITY.")
add('TOURIST', 'H', 'K', 'MOSSDEEP', 'none', 'any', "I came to see the SPACE CENTER. We\nonly have the SILPH CO. back home.")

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
    with open(os.path.join(root, 'src/data/tourist_towns.h'), 'w') as f:
        f.write('// Generated by tools/tourist_lines.py -- edit that file, not this one. The row index is the town id.\n')
        for k, n, r, m in TOWN_LIST:
            f.write('    {%s, %d, %d}, // %s\n' % (m, {'J': 0, 'K': 1, 'H': 2, 'A': 3}[r], 1 if k in LARGE_TOWNS else 0, n))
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
