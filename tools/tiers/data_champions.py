# New champion-rotation trainers.
#  - Johto/Kanto rotation: Lance, the partner, Blue, and the other GOLD/SILVER hero (GOLD for a female player,
#    KRIS for a male player). Their ace is the next Johto starter in the cycle after the player's own.
#  - Hoenn rotation: Wallace, Steven, the partner, and the Hoenn rival (BRENDAN / MAY, same gender as the player).

def _mon(*a):
    return tuple(a)

_TOGEKISS = ("Togekiss", "Leftovers", "Serene Grace", "Timid", ["Air Slash", "Aura Sphere", "Roost", "Nasty Plot"], "spec")
_AMPHAROS = ("Ampharos", "Sitrus Berry", "Static", "Modest", ["Thunderbolt", "Dragon Pulse", "Focus Blast", "Power Gem"], "spec")
_SCIZOR = ("Scizor", "Choice Band", "Technician", "Adamant", ["Bullet Punch", "U-turn", "Superpower", "Knock Off"], "phys")
_HERACROSS = ("Heracross", "Choice Scarf", "Moxie", "Jolly", ["Megahorn", "Close Combat", "Knock Off", "Stone Edge"], "phys")
_TYRANITAR = ("Tyranitar", "Leftovers", "Sand Stream", "Adamant", ["Crunch", "Stone Edge", "Earthquake", "Dragon Dance"], "phys")
_AMBIPOM = ("Ambipom", "Silk Scarf", "Technician", "Jolly", ["Fake Out", "Double Hit", "Knock Off", "U-turn"], "phys")
_POLITOED = ("Politoed", "Leftovers", "Drizzle", "Bold", ["Scald", "Ice Beam", "Encore", "Toxic"], "bulk")
_ARCANINE = ("Arcanine", "Life Orb", "Intimidate", "Jolly", ["Flare Blitz", "Extreme Speed", "Close Combat", "Wild Charge"], "phys")
_XATU = ("Xatu", "Sitrus Berry", "Magic Bounce", "Timid", ["Psychic", "Roost", "U-turn", "Heat Wave"], "spec")
_PARASECT = ("Parasect", "Focus Sash", "Dry Skin", "Impish", ["Spore", "Leech Life", "Seed Bomb", "Swords Dance"], "phys")
_MRMIME = ("Mr. Mime", "Light Clay", "Filter", "Timid", ["Psychic", "Dazzling Gleam", "Focus Blast", "Reflect"], "spec")
_HITMONCHAN = ("Hitmonchan", "Life Orb", "Iron Fist", "Jolly", ["Mach Punch", "Drain Punch", "Ice Punch", "Thunder Punch"], "phys")
_LUCARIO = ("Lucario", "Life Orb", "Justified", "Jolly", ["Swords Dance", "Close Combat", "Meteor Mash", "Extreme Speed"], "phys")

ACES = {
 "TYPHLOSION": ("Typhlosion", "Choice Specs", "Blaze", "Timid", ["Eruption", "Focus Blast", "Extrasensory", "Flamethrower"], "spec"),
 "FERALIGATR": ("Feraligatr", "Life Orb", "Sheer Force", "Adamant", ["Waterfall", "Crunch", "Ice Punch", "Dragon Dance"], "phys"),
 "MEGANIUM":   ("Meganium", "Leftovers", "Overgrow", "Bold", ["Giga Drain", "Earthquake", "Leech Seed", "Synthesis"], "bulk"),
}

DIRECT = {}
TEAMS = {}
HEADERS = {}

for _who, _pic, _gender, _mug in (("GOLD", "Gold Hns", "Male", "Yellow"), ("KRIS", "Kris Hns", "Female", "Pink")):
    for _a, _ace in ACES.items():
        key = "CHAMPION_%s_%s" % (_who, _a)
        hdr = ["Name: %s" % {"GOLD": "ETHAN", "KRIS": "LYRA"}[_who], "Class: Champion Hns", "Pic: %s" % _pic, "Gender: %s" % _gender,
               "Music: Hg Champion", "Double Battle: No", "AI: Smart Trainer / Prediction",
               "Items: Full Restore / Full Restore", "Mugshot: %s" % _mug]
        if _who == "GOLD":      # Ethan: breeder with baby-POKeMON evolutions
            t1 = [_TOGEKISS, _AMPHAROS, _SCIZOR, _AMBIPOM, _POLITOED, _ace]
            t2 = [_AMPHAROS, _TOGEKISS, _AMBIPOM, _SCIZOR, _POLITOED, _ace]
            t3 = [_TOGEKISS, _AMPHAROS, _AMBIPOM, _SCIZOR, _POLITOED, _ace]
        else:                   # Lyra: capture specialist
            t1 = [_ARCANINE, _XATU, _MRMIME, _PARASECT, _HITMONCHAN, _ace]
            t2 = [_XATU, _ARCANINE, _PARASECT, _MRMIME, _HITMONCHAN, _ace]
            t3 = [_ARCANINE, _XATU, _MRMIME, _PARASECT, _HITMONCHAN, _ace]
        DIRECT[key] = (hdr, t1, [70, 70, 71, 71, 72, 74])
        TEAMS[key] = ({"GOLD": "ETHAN", "KRIS": "LYRA"}[_who], t2, t3, ["TRAINER_" + key])

# Blue as a rotating champion: reuses his stronger rematch trainer (TRAINER_BLUE_2_HNS) as the tier 1 team.
TEAMS["BLUE_CHAMP"] = ("BLUE", [
   ("Pidgeot", "Sharp Beak", "Keen Eye", "Timid", ["Hurricane", "Heat Wave", "Roost", "U-turn"], "spec"),
   ("Alakazam", "Focus Sash", "Magic Guard", "Timid", ["Psychic", "Shadow Ball", "Focus Blast", "Dazzling Gleam"], "spec"),
   ("Rhyperior", "Life Orb", "Solid Rock", "Adamant", ["Earthquake", "Stone Edge", "Megahorn", "Rock Polish"], "bulk"),
   ("Exeggutor", "Sitrus Berry", "Harvest", "Modest", ["Giga Drain", "Psychic", "Sleep Powder", "Substitute"], "spec"),
   ("Arcanine", "Life Orb", "Intimidate", "Jolly", ["Flare Blitz", "Extreme Speed", "Close Combat", "Wild Charge"], "phys"),
   ("Blastoise", "White Herb", "Torrent", "Modest", ["Shell Smash", "Hydro Pump", "Ice Beam", "Aura Sphere"], "spec"),
 ], [
   ("Pidgeot", "Sharp Beak", "Keen Eye", "Timid", ["Hurricane", "Heat Wave", "Roost", "U-turn"], "spec"),
   ("Alakazam", "Focus Sash", "Magic Guard", "Timid", ["Psychic", "Shadow Ball", "Focus Blast", "Dazzling Gleam"], "spec"),
   ("Exeggutor-Alola", "Life Orb", "Frisk", "Modest", ["Draco Meteor", "Flamethrower", "Giga Drain", "Dragon Pulse"], "spec"),
   ("Rhyperior", "Life Orb", "Solid Rock", "Adamant", ["Earthquake", "Stone Edge", "Megahorn", "Rock Polish"], "bulk"),
   ("Arcanine", "Life Orb", "Intimidate", "Jolly", ["Flare Blitz", "Extreme Speed", "Close Combat", "Wild Charge"], "phys"),
   ("Blastoise", "White Herb", "Torrent", "Modest", ["Shell Smash", "Hydro Pump", "Ice Beam", "Aura Sphere"], "spec"),
 ], ["TRAINER_BLUE_2_HNS"])
HEADERS["BLUE_CHAMP"] = {"Class": "Champion Hns", "Music": "Hg Champion"}

# The Hoenn rival (the other Emerald hero, same gender as the player).
for _who, _ace in (("BRENDAN", ("Swampert", "Leftovers", "Torrent", "Adamant", ["Waterfall", "Earthquake", "Ice Punch", "Stealth Rock"], "bulk")),
                   ("MAY", ("Blaziken", "Life Orb", "Speed Boost", "Jolly", ["Flare Blitz", "Close Combat", "Swords Dance", "Stone Edge"], "phys"))):
    _t2 = [
       ("Pelipper", "Damp Rock", "Drizzle", "Modest", ["Hurricane", "Hydro Pump", "U-turn", "Roost"], "spec"),
       ("Magcargo", "Leftovers", "Flame Body", "Bold", ["Lava Plume", "Recover", "Stealth Rock", "Earth Power"], "bulk"),
       ("Ludicolo", "Life Orb", "Swift Swim", "Modest", ["Hydro Pump", "Giga Drain", "Ice Beam", "Rain Dance"], "spec"),
       ("Sceptile", "Life Orb", "Overgrow", "Timid", ["Leaf Storm", "Dragon Pulse", "Focus Blast", "Giga Drain"], "spec"),
       _ace]
    _t3 = [
       ("Pelipper", "Damp Rock", "Drizzle", "Modest", ["Hurricane", "Hydro Pump", "U-turn", "Roost"], "spec"),
       ("Magcargo", "Leftovers", "Flame Body", "Bold", ["Lava Plume", "Recover", "Stealth Rock", "Earth Power"], "bulk"),
       ("Ludicolo", "Life Orb", "Swift Swim", "Modest", ["Hydro Pump", "Giga Drain", "Ice Beam", "Rain Dance"], "spec"),
       ("Breloom", "Focus Sash", "Technician", "Jolly", ["Mach Punch", "Seed Bomb", "Spore", "Rock Tomb"], "phys"),
       ("Sceptile", "Life Orb", "Overgrow", "Timid", ["Leaf Storm", "Dragon Pulse", "Focus Blast", "Giga Drain"], "spec"),
       _ace]
    TEAMS["EXRIVAL_" + _who] = (_who, _t2, _t3, ["TRAINER_EX_RIVAL_" + _who])
    HEADERS["EXRIVAL_" + _who] = {"Class": "Champion Hns", "Music": "Hg Champion", "AI": "Basic Trainer"}


# GREEN (the FRLG girl, Pokemon Adventures counterpart, "reformed" Gold/Silver-era personality). Joins the Johto/Kanto rotation
# after BLUE. Her team follows the manga: Blasty (Mega Blastoise, ace), Ditty (Ditto), Clefy (Clefable), Nido (Nidoqueen),
# Jiggly (Wigglytuff), Granbull and Abra (Alakazam).
_G_WIGGLY = ("Wigglytuff", "Sitrus Berry", "Competitive", "Modest", ["Dazzling Gleam", "Fire Blast", "Ice Beam", "Wish"], "spec")
_G_GRANBULL = ("Granbull", "Life Orb", "Intimidate", "Adamant", ["Play Rough", "Crunch", "Earthquake", "Close Combat"], "phys")
_G_NIDOQUEEN = ("Nidoqueen", "Life Orb", "Sheer Force", "Modest", ["Earth Power", "Sludge Wave", "Ice Beam", "Focus Blast"], "spec")
_G_CLEFABLE = ("Clefable", "Leftovers", "Magic Guard", "Bold", ["Moonblast", "Calm Mind", "Soft-Boiled", "Metronome"], "bulk")
_G_DITTO = ("Ditto", "Choice Scarf", "Imposter", "Jolly", ["Transform"], "bulk")
_G_ALAKAZAM = ("Alakazam", "Focus Sash", "Magic Guard", "Timid", ["Psychic", "Shadow Ball", "Focus Blast", "Dazzling Gleam"], "spec")
_G_BLASTOISE = ("Blastoise", "Blastoisinite", "Torrent", "Modest", ["Hydro Cannon", "Aura Sphere", "Dark Pulse", "Ice Beam"], "spec")
_G_HDR = ["Name: GREEN", "Class: Champion Hns", "Pic: Leaf", "Gender: Female", "Music: Hg Champion", "Double Battle: No",
          "AI: Smart Trainer / Prediction", "Items: Full Restore / Full Restore", "Mugshot: Green"]
DIRECT["CHAMPION_GREEN"] = (_G_HDR, [_G_WIGGLY, _G_GRANBULL, _G_NIDOQUEEN, _G_CLEFABLE, _G_DITTO, _G_BLASTOISE], [70, 70, 71, 71, 72, 74])
TEAMS["CHAMPION_GREEN"] = ("GREEN",
    [_G_GRANBULL, _G_ALAKAZAM, _G_NIDOQUEEN, _G_CLEFABLE, _G_DITTO, _G_BLASTOISE],
    [_G_WIGGLY, _G_ALAKAZAM, _G_NIDOQUEEN, _G_CLEFABLE, _G_DITTO, _G_BLASTOISE], ["TRAINER_CHAMPION_GREEN"])
