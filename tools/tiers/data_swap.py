# AGATHA and LORELEI as stand-ins for Elite Four seats on repeat League runs (see gen_elite_swap.py).
# DIRECT = tier 1 team (fought directly by the swap scripts); TEAMS = the tier 2 / tier 3 versions mapped from it.
# Each mon: (species, item, ability, nature, [4 moves], role)

_HDR_AGATHA = ["Name: AGATHA", "Class: Elite Four", "Pic: Elite Four Agatha Frlg", "Gender: Female", "Music: Elite Four",
               "Items: Full Restore / Full Restore", "Double Battle: No", "AI: Basic Trainer", "Mugshot: Purple"]
_HDR_LORELEI = ["Name: LORELEI", "Class: Elite Four", "Pic: Elite Four Lorelei Frlg", "Gender: Female", "Music: Elite Four",
                "Items: Full Restore / Full Restore", "Double Battle: No", "AI: Basic Trainer", "Mugshot: Blue"]

DIRECT = {
 "SWAP_AGATHA": (_HDR_AGATHA, [
   ("Gengar", "Black Sludge", "Cursed Body", "Timid", ["Shadow Ball", "Sludge Bomb", "Thunderbolt", "Destiny Bond"], "spec"),
   ("Crobat", "Sitrus Berry", "Inner Focus", "Jolly", ["Cross Poison", "Brave Bird", "Taunt", "Toxic"], "phys"),
   ("Arbok", "Leftovers", "Intimidate", "Adamant", ["Gunk Shot", "Earthquake", "Glare", "Sucker Punch"], "phys"),
   ("Banette", "Life Orb", "Insomnia", "Adamant", ["Shadow Claw", "Knock Off", "Will-O-Wisp", "Gunk Shot"], "phys"),
   ("Dusknoir", "Leftovers", "Pressure", "Impish", ["Shadow Sneak", "Pain Split", "Will-O-Wisp", "Earthquake"], "bulk"),
 ], [50, 50, 51, 52, 54]),
 "SWAP_LORELEI": (_HDR_LORELEI, [
   ("Dewgong", "Leftovers", "Thick Fat", "Calm", ["Surf", "Ice Beam", "Rest", "Sleep Talk"], "bulk"),
   ("Jynx", "Sitrus Berry", "Dry Skin", "Timid", ["Ice Beam", "Psychic", "Lovely Kiss", "Nasty Plot"], "spec"),
   ("Cloyster", "Focus Sash", "Skill Link", "Jolly", ["Icicle Spear", "Rock Blast", "Shell Smash", "Hydro Pump"], "phys"),
   ("Slowbro", "Leftovers", "Regenerator", "Bold", ["Surf", "Psychic", "Slack Off", "Thunder Wave"], "bulk"),
   ("Lapras", "Life Orb", "Water Absorb", "Modest", ["Surf", "Ice Beam", "Thunderbolt", "Perish Song"], "spec"),
 ], [50, 50, 51, 52, 54]),
}

TEAMS = {
 "SWAP_AGATHA": ("AGATHA", [
   ("Gengar", "Black Sludge", "Cursed Body", "Timid", ["Shadow Ball", "Sludge Bomb", "Focus Blast", "Destiny Bond"], "spec"),
   ("Crobat", "Sitrus Berry", "Inner Focus", "Jolly", ["Cross Poison", "Brave Bird", "Taunt", "Toxic"], "phys"),
   ("Mismagius", "Spell Tag", "Levitate", "Timid", ["Shadow Ball", "Dazzling Gleam", "Nasty Plot", "Thunderbolt"], "spec"),
   ("Toxicroak", "Black Sludge", "Dry Skin", "Adamant", ["Drain Punch", "Gunk Shot", "Sucker Punch", "Swords Dance"], "phys"),
   ("Dusknoir", "Leftovers", "Pressure", "Impish", ["Shadow Sneak", "Pain Split", "Will-O-Wisp", "Earthquake"], "bulk"),
 ], [
   ("Gengar", "Focus Sash", "Cursed Body", "Timid", ["Shadow Ball", "Sludge Wave", "Focus Blast", "Destiny Bond"], "spec"),
   ("Crobat", "Heavy-Duty Boots", "Infiltrator", "Jolly", ["Cross Poison", "Brave Bird", "Defog", "Roost"], "phys"),
   ("Gholdengo", "Air Balloon", "Good as Gold", "Timid", ["Make It Rain", "Shadow Ball", "Nasty Plot", "Trick"], "spec"),
   ("Toxapex", "Black Sludge", "Regenerator", "Bold", ["Toxic Spikes", "Recover", "Scald", "Haze"], "bulk"),
   ("Dusknoir", "Leftovers", "Pressure", "Impish", ["Shadow Sneak", "Pain Split", "Will-O-Wisp", "Earthquake"], "bulk"),
   ("Dragapult", "Choice Specs", "Infiltrator", "Timid", ["Shadow Ball", "Draco Meteor", "Flamethrower", "U-turn"], "spec"),
 ], ["TRAINER_SWAP_AGATHA"]),
 "SWAP_LORELEI": ("LORELEI", [
   ("Lapras", "Life Orb", "Water Absorb", "Modest", ["Surf", "Ice Beam", "Thunderbolt", "Freeze-Dry"], "spec"),
   ("Jynx", "Sitrus Berry", "Dry Skin", "Timid", ["Ice Beam", "Psychic", "Lovely Kiss", "Nasty Plot"], "spec"),
   ("Cloyster", "Focus Sash", "Skill Link", "Jolly", ["Icicle Spear", "Rock Blast", "Shell Smash", "Hydro Pump"], "phys"),
   ("Weavile", "Choice Band", "Pressure", "Jolly", ["Triple Axel", "Knock Off", "Ice Shard", "Low Kick"], "phys"),
   ("Mamoswine", "Leftovers", "Thick Fat", "Adamant", ["Icicle Crash", "Earthquake", "Ice Shard", "Stealth Rock"], "phys"),
 ], [
   ("Lapras", "Leftovers", "Water Absorb", "Modest", ["Surf", "Freeze-Dry", "Thunderbolt", "Rest"], "spec"),
   ("Jynx", "Focus Sash", "Dry Skin", "Timid", ["Ice Beam", "Psychic", "Lovely Kiss", "Nasty Plot"], "spec"),
   ("Cloyster", "Focus Sash", "Skill Link", "Jolly", ["Icicle Spear", "Rock Blast", "Shell Smash", "Hydro Pump"], "phys"),
   ("Weavile", "Choice Band", "Pressure", "Jolly", ["Triple Axel", "Knock Off", "Ice Shard", "Low Kick"], "phys"),
   ("Baxcalibur", "Loaded Dice", "Thermal Exchange", "Adamant", ["Glaive Rush", "Icicle Crash", "Earthquake", "Swords Dance"], "phys"),
   ("Glaceon", "Choice Specs", "Ice Body", "Modest", ["Ice Beam", "Freeze-Dry", "Shadow Ball", "Mud Shot"], "spec"),
 ], ["TRAINER_SWAP_LORELEI"]),
}
