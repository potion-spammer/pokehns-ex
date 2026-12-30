# Second teams for the two Johto gyms that can be challenged in either order: JASMINE (steel, Olivine) and PRYCE
# (ice, Mahogany). The teams in data_johto.py are used when that gym is challenged FIRST in a tier; the teams below
# are used when it is challenged SECOND. The game records the order per tier (see src/tiers.c).
#
# Tier 1 teams: (species, item, [4 moves], [level in the leader fight, level in rematch 1, level in rematch 2], rematch_only)
# Tier 2 / 3 teams: same tuples as data_johto.py ((species, item, ability, nature, [4 moves], role)); the last mon is the ace.

ALT = {
 "JASMINE": {
  "gym": "STEEL",
  "t1": [
   ("Forretress", "Sitrus Berry", ["Spikes", "Rapid Spin", "Gyro Ball", "Protect"], [38, 38, 40], False),
   ("Mawile", "", ["Iron Head", "Sucker Punch", "Swords Dance", "Crunch"], [38, 38, 40], False),
   ("Bronzong", "", ["Gyro Ball", "Hypnosis", "Earthquake", "Stealth Rock"], [38, 38, 40], False),
   ("Metang", "Quick Claw", ["Bullet Punch", "Zen Headbutt", "Psychic", "Flash Cannon"], [39, 39, 41], False),
   ("Lairon", "Focus Band", ["Iron Head", "Rock Slide", "Earthquake", "Protect"], [39, 39, 41], False),
  ],
  "t2": [
   ("Ferrothorn", "Leftovers", "Iron Barbs", "Relaxed", ["Power Whip", "Gyro Ball", "Leech Seed", "Stealth Rock"], "bulk"),
   ("Mawile", "Sitrus Berry", "Intimidate", "Adamant", ["Play Rough", "Iron Head", "Swords Dance", "Sucker Punch"], "phys"),
   ("Empoleon", "Assault Vest", "Torrent", "Modest", ["Hydro Pump", "Flash Cannon", "Ice Beam", "Grass Knot"], "spec"),
   ("Aggron", "Rocky Helmet", "Rock Head", "Impish", ["Heavy Slam", "Stone Edge", "Earthquake", "Stealth Rock"], "bulk"),
   ("Lucario", "Life Orb", "Justified", "Jolly", ["Close Combat", "Meteor Mash", "Extreme Speed", "Swords Dance"], "phys"),
   ("Metagross", "Weakness Policy", "Clear Body", "Jolly", ["Meteor Mash", "Zen Headbutt", "Earthquake", "Thunder Punch"], "phys"),
  ],
  "t3": [
   ("Ferrothorn", "Leftovers", "Iron Barbs", "Relaxed", ["Power Whip", "Gyro Ball", "Leech Seed", "Stealth Rock"], "bulk"),
   ("Corviknight", "Leftovers", "Mirror Armor", "Impish", ["Brave Bird", "Roost", "Iron Defense", "U-turn"], "bulk"),
   ("Mawile", "Sitrus Berry", "Intimidate", "Adamant", ["Play Rough", "Iron Head", "Swords Dance", "Sucker Punch"], "phys"),
   ("Empoleon", "Choice Specs", "Torrent", "Modest", ["Hydro Pump", "Flash Cannon", "Ice Beam", "Grass Knot"], "spec"),
   ("Lucario", "Life Orb", "Justified", "Jolly", ["Close Combat", "Meteor Mash", "Extreme Speed", "Swords Dance"], "phys"),
   ("Kartana", "Choice Band", "Beast Boost", "Jolly", ["Leaf Blade", "Sacred Sword", "Smart Strike", "Night Slash"], "phys"),
  ],
 },
 "PRYCE": {
  "gym": "ICE",
  "t1": [
   ("Cloyster", "", ["Icicle Spear", "Rock Blast", "Aurora Beam", "Protect"], [34, 36, 40], False),
   ("Sealeo", "Sitrus Berry", ["Surf", "Ice Beam", "Body Slam", "Rest"], [34, 36, 40], False),
   ("Glalie", "", ["Ice Beam", "Frost Breath", "Earthquake", "Protect"], [35, 36, 40], False),
   ("Lapras", "Quick Claw", ["Ice Beam", "Surf", "Thunderbolt", "Confuse Ray"], [36, 37, 41], False),
   ("Delibird", "", ["Ice Beam", "Aerial Ace", "Rapid Spin", "Present"], [34, 36, 40], True),
  ],
  "t2": [
   ("Beartic", "Choice Band", "Slush Rush", "Adamant", ["Icicle Crash", "Superpower", "Aqua Jet", "Swords Dance"], "phys"),
   ("Mr. Rime", "Leftovers", "Screen Cleaner", "Timid", ["Freeze-Dry", "Psychic", "Focus Blast", "Nasty Plot"], "spec"),
   ("Jynx", "Focus Sash", "Dry Skin", "Timid", ["Ice Beam", "Psyshock", "Focus Blast", "Lovely Kiss"], "spec"),
   ("Glaceon", "Life Orb", "Ice Body", "Modest", ["Ice Beam", "Freeze-Dry", "Shadow Ball", "Wish"], "spec"),
   ("Avalugg", "Leftovers", "Sturdy", "Impish", ["Avalanche", "Recover", "Earthquake", "Rapid Spin"], "bulk"),
   ("Cetitan", "Choice Band", "Slush Rush", "Adamant", ["Icicle Crash", "Earthquake", "Body Slam", "Ice Shard"], "phys"),
  ],
  "t3": [
   ("Beartic", "Choice Band", "Slush Rush", "Adamant", ["Icicle Crash", "Superpower", "Aqua Jet", "Swords Dance"], "phys"),
   ("Mr. Rime", "Leftovers", "Screen Cleaner", "Timid", ["Freeze-Dry", "Psychic", "Focus Blast", "Nasty Plot"], "spec"),
   ("Jynx", "Focus Sash", "Dry Skin", "Timid", ["Ice Beam", "Psyshock", "Focus Blast", "Lovely Kiss"], "spec"),
   ("Glaceon", "Life Orb", "Ice Body", "Modest", ["Ice Beam", "Freeze-Dry", "Shadow Ball", "Wish"], "spec"),
   ("Avalugg", "Leftovers", "Sturdy", "Impish", ["Avalanche", "Recover", "Earthquake", "Rapid Spin"], "bulk"),
   ("Cetitan", "Choice Band", "Slush Rush", "Adamant", ["Icicle Crash", "Earthquake", "Body Slam", "Ice Shard"], "phys"),
  ],
 },
}
