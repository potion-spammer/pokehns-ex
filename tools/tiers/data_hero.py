# The other New Bark hero (ETHAN for a female player, LYRA for a male player) as a friendly rival in KANTO.
# Three scene battles (after the first KANTO badge, around the 12th badge, at the INDIGO PLATEAU), one trainer per ace.
# Ethan: a breeder with baby-POKeMON evolutions. Lyra: a capture specialist.

ACES = {
 "TYPHLOSION": ("Typhlosion", "Choice Specs", "Blaze", "Timid", ["Eruption", "Focus Blast", "Extrasensory", "Flamethrower"], "spec"),
 "FERALIGATR": ("Feraligatr", "Life Orb", "Sheer Force", "Adamant", ["Waterfall", "Crunch", "Ice Punch", "Dragon Dance"], "phys"),
 "MEGANIUM":   ("Meganium", "Leftovers", "Overgrow", "Bold", ["Giga Drain", "Earthquake", "Leech Seed", "Synthesis"], "bulk"),
}

ETHAN = {
 "TOGEKISS":  ("Togekiss", "Leftovers", "Serene Grace", "Timid", ["Air Slash", "Aura Sphere", "Roost", "Nasty Plot"], "spec"),
 "AMBIPOM":   ("Ambipom", "Silk Scarf", "Technician", "Jolly", ["Fake Out", "Double Hit", "Knock Off", "U-turn"], "phys"),
 "POLITOED":  ("Politoed", "Leftovers", "Drizzle", "Bold", ["Scald", "Ice Beam", "Encore", "Toxic"], "bulk"),
 "AMPHAROS":  ("Ampharos", "Sitrus Berry", "Static", "Modest", ["Thunderbolt", "Dragon Pulse", "Focus Blast", "Power Gem"], "spec"),
 "SCIZOR":    ("Scizor", "Choice Band", "Technician", "Adamant", ["Bullet Punch", "U-turn", "Superpower", "Knock Off"], "phys"),
}
LYRA = {
 "ARCANINE":  ("Arcanine", "Life Orb", "Intimidate", "Jolly", ["Flare Blitz", "Extreme Speed", "Close Combat", "Wild Charge"], "phys"),
 "XATU":      ("Xatu", "Sitrus Berry", "Magic Bounce", "Timid", ["Psychic", "Roost", "U-turn", "Heat Wave"], "spec"),
 "PARASECT":  ("Parasect", "Focus Sash", "Dry Skin", "Impish", ["Spore", "Leech Life", "Seed Bomb", "Swords Dance"], "phys"),
 "MRMIME":    ("Mr. Mime", "Light Clay", "Filter", "Timid", ["Psychic", "Dazzling Gleam", "Focus Blast", "Reflect"], "spec"),
 "HITMONCHAN": ("Hitmonchan", "Life Orb", "Iron Fist", "Jolly", ["Mach Punch", "Close Combat", "Ice Punch", "Thunder Punch"], "phys"),
}

SCENES = {
 1: [54, 54, 55, 55, 57],
 2: [62, 62, 63, 63, 64, 65],
 3: [66, 66, 67, 67, 68, 69],
}

DIRECT = {}
TEAMS = {}
HEADERS = {}

for _scene, _lv in SCENES.items():
    for _who, _pic, _gender, _pool in (
        ("ETHAN", "Gold Hns", "Male", [ETHAN["AMBIPOM"], ETHAN["POLITOED"], ETHAN["AMPHAROS"], ETHAN["TOGEKISS"], ETHAN["SCIZOR"]]),
        ("LYRA", "Kris Hns", "Female", [LYRA["ARCANINE"], LYRA["XATU"], LYRA["PARASECT"], LYRA["MRMIME"], LYRA["HITMONCHAN"]]),
    ):
        for _a, _ace in ACES.items():
            key = "HERO_S%d_%s_%s" % (_scene, _who, _a)
            hdr = ["Name: %s" % _who, "Class: Pkmn Trainer 1 Hns", "Pic: %s" % _pic, "Gender: %s" % _gender,
                   "Music: Hg Boy 1", "Double Battle: No", "AI: Smart Trainer / Prediction",
                   "Items: Hyper Potion / Hyper Potion"]
            team = _pool[:len(_lv) - 1] + [_ace]
            DIRECT[key] = (hdr, team, list(_lv))
