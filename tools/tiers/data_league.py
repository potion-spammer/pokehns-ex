# Elite Four and champions. Tier 2 = Gen 6 or older (5-6 mons, Lv 85-90), tier 3 = up to Gen 9 (6 mons, Lv 100).
# A 4th element gives the base trainer constants explicitly (for trainers whose class is not Elite Four / Champion).

def _partner(who, gen2, gen3, ace2, ace3, flavor2, flavor3):
    """The Hoenn hero champion: shared core, one of three starters as the ace."""
    core2 = [gen2,
        ("Manectric", "Choice Specs", "Lightning Rod", "Timid", ["Thunderbolt", "Flamethrower", "Volt Switch", "Overheat"], "spec"),
        ("Altaria", "Lum Berry", "Natural Cure", "Adamant", ["Dragon Dance", "Dragon Claw", "Roost", "Earthquake"], "phys"),
        ("Flygon", "Life Orb", "Levitate", "Jolly", ["Earthquake", "Outrage", "U-turn", "Dragon Dance"], "phys"),
        flavor2, ace2]
    core3 = [gen3,
        ("Manectric", "Choice Specs", "Lightning Rod", "Timid", ["Thunderbolt", "Flamethrower", "Volt Switch", "Overheat"], "spec"),
        ("Flygon", "Life Orb", "Levitate", "Jolly", ["Earthquake", "Outrage", "U-turn", "Dragon Dance"], "phys"),
        ("Salamence", "Life Orb", "Intimidate", "Jolly", ["Dragon Dance", "Outrage", "Earthquake", "Fire Fang"], "phys"),
        flavor3, ace3]
    return core2, core3

_GARDEVOIR = ("Gardevoir", "Choice Scarf", "Trace", "Timid", ["Moonblast", "Psychic", "Shadow Ball", "Focus Blast"], "spec")
_GALLADE = ("Gallade", "Choice Band", "Justified", "Jolly", ["Sacred Sword", "Psycho Cut", "Night Slash", "Swords Dance"], "phys")
_MILOTIC = ("Milotic", "Leftovers", "Marvel Scale", "Calm", ["Scald", "Recover", "Ice Beam", "Toxic"], "bulk")
_ABSOL = ("Absol", "Life Orb", "Super Luck", "Adamant", ["Swords Dance", "Knock Off", "Play Rough", "Psycho Cut"], "phys")
_BLAZIKEN = ("Blaziken", "Life Orb", "Speed Boost", "Jolly", ["Flare Blitz", "Close Combat", "Swords Dance", "Stone Edge"], "phys")
_SWAMPERT = ("Swampert", "Leftovers", "Torrent", "Adamant", ["Waterfall", "Earthquake", "Ice Punch", "Stealth Rock"], "bulk")
_SCEPTILE = ("Sceptile", "Life Orb", "Overgrow", "Timid", ["Leaf Storm", "Dragon Pulse", "Focus Blast", "Giga Drain"], "spec")

TEAMS = {
 "WILL": ("WILL", [
   ("Jynx", "Focus Sash", "Dry Skin", "Timid", ["Ice Beam", "Psychic", "Lovely Kiss", "Focus Blast"], "spec"),
   ("Grumpig", "Leftovers", "Thick Fat", "Calm", ["Psychic", "Focus Blast", "Shadow Ball", "Thunder Wave"], "bulk"),
   ("Slowking", "Leftovers", "Regenerator", "Bold", ["Scald", "Psychic", "Slack Off", "Toxic"], "bulk"),
   ("Gothitelle", "Choice Specs", "Shadow Tag", "Modest", ["Psychic", "Shadow Ball", "Thunderbolt", "Trick"], "spec"),
   ("Xatu", "Leftovers", "Magic Bounce", "Timid", ["Psychic", "Heat Wave", "Roost", "Thunder Wave"], "bulk"),
 ], [
   ("Jynx", "Focus Sash", "Dry Skin", "Timid", ["Ice Beam", "Psychic", "Lovely Kiss", "Focus Blast"], "spec"),
   ("Grumpig", "Leftovers", "Thick Fat", "Calm", ["Psychic", "Focus Blast", "Shadow Ball", "Thunder Wave"], "bulk"),
   ("Slowking-Galar", "Black Sludge", "Regenerator", "Bold", ["Sludge Bomb", "Psyshock", "Slack Off", "Fire Blast"], "bulk"),
   ("Farigiraf", "Choice Specs", "Armor Tail", "Modest", ["Psychic", "Hyper Voice", "Shadow Ball", "Nasty Plot"], "spec"),
   ("Gardevoir", "Choice Scarf", "Trace", "Timid", ["Moonblast", "Psychic", "Shadow Ball", "Focus Blast"], "spec"),
   ("Xatu", "Leftovers", "Magic Bounce", "Timid", ["Psychic", "Heat Wave", "Roost", "Thunder Wave"], "bulk"),
 ]),
 "BRUNO": ("BRUNO", [
   ("Hitmonlee", "Choice Band", "Unburden", "Jolly", ["High Jump Kick", "Knock Off", "Mach Punch", "Stone Edge"], "phys"),
   ("Hitmonchan", "Life Orb", "Iron Fist", "Adamant", ["Mach Punch", "Ice Punch", "Thunder Punch", "Bullet Punch"], "phys"),
   ("Heracross", "Flame Orb", "Guts", "Adamant", ["Facade", "Megahorn", "Close Combat", "Earthquake"], "phys"),
   ("Hariyama", "Assault Vest", "Thick Fat", "Adamant", ["Close Combat", "Knock Off", "Bullet Punch", "Ice Punch"], "bulk"),
   ("Steelix", "Leftovers", "Rock Head", "Impish", ["Heavy Slam", "Earthquake", "Stealth Rock", "Roar"], "bulk"),
   ("Machamp", "Life Orb", "No Guard", "Adamant", ["Dynamic Punch", "Stone Edge", "Ice Punch", "Bullet Punch"], "phys"),
 ], [
   ("Hitmonlee", "Choice Band", "Unburden", "Jolly", ["High Jump Kick", "Knock Off", "Mach Punch", "Stone Edge"], "phys"),
   ("Hitmonchan", "Life Orb", "Iron Fist", "Adamant", ["Mach Punch", "Ice Punch", "Thunder Punch", "Bullet Punch"], "phys"),
   ("Tauros-Paldea-Blaze", "Choice Band", "Intimidate", "Jolly", ["Raging Bull", "Close Combat", "Earthquake", "Stone Edge"], "phys"),
   ("Hariyama", "Assault Vest", "Thick Fat", "Adamant", ["Close Combat", "Knock Off", "Bullet Punch", "Ice Punch"], "bulk"),
   ("Steelix", "Leftovers", "Rock Head", "Impish", ["Heavy Slam", "Earthquake", "Stealth Rock", "Roar"], "bulk"),
   ("Machamp", "Life Orb", "No Guard", "Adamant", ["Dynamic Punch", "Stone Edge", "Ice Punch", "Bullet Punch"], "phys"),
 ]),
 "KAREN": ("KAREN", [
   ("Absol", "Life Orb", "Super Luck", "Adamant", ["Swords Dance", "Knock Off", "Play Rough", "Psycho Cut"], "phys"),
   ("Krookodile", "Choice Band", "Intimidate", "Adamant", ["Earthquake", "Crunch", "Gunk Shot", "Stone Edge"], "phys"),
   ("Bisharp", "Life Orb", "Defiant", "Adamant", ["Sucker Punch", "Knock Off", "Iron Head", "Swords Dance"], "phys"),
   ("Umbreon", "Leftovers", "Synchronize", "Calm", ["Foul Play", "Wish", "Protect", "Toxic"], "bulk"),
   ("Tyranitar", "Leftovers", "Sand Stream", "Adamant", ["Crunch", "Stone Edge", "Earthquake", "Dragon Dance"], "phys"),
   ("Houndoom", "Choice Specs", "Flash Fire", "Timid", ["Flamethrower", "Dark Pulse", "Sludge Bomb", "Nasty Plot"], "spec"),
 ], [
   ("Umbreon", "Leftovers", "Synchronize", "Calm", ["Foul Play", "Wish", "Protect", "Toxic"], "bulk"),
   ("Persian-Alola", "Silk Scarf", "Fur Coat", "Jolly", ["Knock Off", "Fake Out", "Taunt", "Parting Shot"], "phys"),
   ("Grimmsnarl", "Light Clay", "Prankster", "Impish", ["Spirit Break", "Thunder Wave", "Reflect", "Light Screen"], "bulk"),
   ("Kingambit", "Assault Vest", "Supreme Overlord", "Adamant", ["Kowtow Cleave", "Sucker Punch", "Iron Head", "Low Kick"], "bulk"),
   ("Tyranitar", "Leftovers", "Sand Stream", "Adamant", ["Crunch", "Stone Edge", "Earthquake", "Dragon Dance"], "phys"),
   ("Houndoom", "Choice Specs", "Flash Fire", "Timid", ["Flamethrower", "Dark Pulse", "Sludge Bomb", "Nasty Plot"], "spec"),
 ]),
 "KOGA": ("KOGA", [
   ("Qwilfish", "Black Sludge", "Intimidate", "Impish", ["Waterfall", "Gunk Shot", "Spikes", "Thunder Wave"], "bulk"),
   ("Ariados", "Focus Sash", "Sniper", "Jolly", ["Toxic Spikes", "Sticky Web", "Megahorn", "Poison Jab"], "phys"),
   ("Dragalge", "Black Sludge", "Adaptability", "Modest", ["Draco Meteor", "Sludge Bomb", "Focus Blast", "Toxic Spikes"], "spec"),
   ("Nidoking", "Life Orb", "Sheer Force", "Modest", ["Sludge Wave", "Earth Power", "Ice Beam", "Thunderbolt"], "spec"),
   ("Crobat", "Choice Band", "Inner Focus", "Jolly", ["Brave Bird", "Cross Poison", "U-turn", "Taunt"], "phys"),
   ("Venomoth", "Leftovers", "Tinted Lens", "Timid", ["Bug Buzz", "Sludge Bomb", "Quiver Dance", "Sleep Powder"], "spec"),
 ], [
   ("Overqwil", "Rocky Helmet", "Intimidate", "Adamant", ["Barb Barrage", "Crunch", "Swords Dance", "Throat Chop"], "phys"),
   ("Clodsire", "Black Sludge", "Water Absorb", "Impish", ["Earthquake", "Toxic Spikes", "Recover", "Poison Jab"], "bulk"),
   ("Ariados", "Focus Sash", "Sniper", "Jolly", ["Toxic Spikes", "Sticky Web", "Megahorn", "Poison Jab"], "phys"),
   ("Dragalge", "Black Sludge", "Adaptability", "Modest", ["Draco Meteor", "Sludge Bomb", "Focus Blast", "Toxic Spikes"], "spec"),
   ("Nidoking", "Life Orb", "Sheer Force", "Modest", ["Sludge Wave", "Earth Power", "Ice Beam", "Thunderbolt"], "spec"),
   ("Crobat", "Choice Band", "Inner Focus", "Jolly", ["Brave Bird", "Cross Poison", "U-turn", "Taunt"], "phys"),
 ]),
 "LANCE": ("LANCE", [
   ("Gyarados", "Lum Berry", "Intimidate", "Jolly", ["Dragon Dance", "Waterfall", "Earthquake", "Stone Edge"], "phys"),
   ("Charizard", "Choice Specs", "Solar Power", "Timid", ["Fire Blast", "Air Slash", "Dragon Pulse", "Focus Blast"], "spec"),
   ("Aerodactyl", "Focus Sash", "Unnerve", "Jolly", ["Stone Edge", "Earthquake", "Taunt", "Aerial Ace"], "phys"),
   ("Flygon", "Life Orb", "Levitate", "Jolly", ["Earthquake", "Outrage", "U-turn", "Dragon Dance"], "phys"),
   ("Salamence", "Life Orb", "Intimidate", "Jolly", ["Dragon Dance", "Outrage", "Earthquake", "Fire Fang"], "phys"),
   ("Dragonite", "Weakness Policy", "Multiscale", "Adamant", ["Dragon Dance", "Extreme Speed", "Outrage", "Earthquake"], "phys"),
 ], [
   ("Gyarados", "Lum Berry", "Intimidate", "Jolly", ["Dragon Dance", "Waterfall", "Earthquake", "Stone Edge"], "phys"),
   ("Charizard", "Choice Specs", "Solar Power", "Timid", ["Fire Blast", "Air Slash", "Dragon Pulse", "Focus Blast"], "spec"),
   ("Aerodactyl", "Focus Sash", "Unnerve", "Jolly", ["Stone Edge", "Earthquake", "Taunt", "Aerial Ace"], "phys"),
   ("Salamence", "Life Orb", "Intimidate", "Jolly", ["Dragon Dance", "Outrage", "Earthquake", "Fire Fang"], "phys"),
   ("Haxorus", "Choice Band", "Mold Breaker", "Jolly", ["Outrage", "Earthquake", "Poison Jab", "Close Combat"], "phys"),
   ("Dragonite", "Weakness Policy", "Multiscale", "Adamant", ["Dragon Dance", "Extreme Speed", "Outrage", "Earthquake"], "phys"),
 ]),
 "STEVEN": ("STEVEN", [
   ("Skarmory", "Rocky Helmet", "Sturdy", "Impish", ["Brave Bird", "Spikes", "Roost", "Iron Head"], "bulk"),
   ("Cradily", "Leftovers", "Storm Drain", "Bold", ["Giga Drain", "Stone Edge", "Recover", "Toxic"], "bulk"),
   ("Claydol", "Leftovers", "Levitate", "Bold", ["Earth Power", "Psychic", "Stealth Rock", "Rapid Spin"], "bulk"),
   ("Armaldo", "Life Orb", "Battle Armor", "Adamant", ["X-Scissor", "Stone Edge", "Swords Dance", "Earthquake"], "phys"),
   ("Aggron", "Choice Band", "Heavy Metal", "Adamant", ["Heavy Slam", "Earthquake", "Head Smash", "Ice Punch"], "phys"),
   ("Metagross", "Choice Band", "Clear Body", "Jolly", ["Meteor Mash", "Zen Headbutt", "Earthquake", "Bullet Punch"], "phys"),
 ], [
   ("Skarmory", "Rocky Helmet", "Sturdy", "Impish", ["Brave Bird", "Spikes", "Roost", "Iron Head"], "bulk"),
   ("Claydol", "Leftovers", "Levitate", "Bold", ["Earth Power", "Psychic", "Stealth Rock", "Rapid Spin"], "bulk"),
   ("Aggron", "Choice Band", "Heavy Metal", "Adamant", ["Heavy Slam", "Earthquake", "Head Smash", "Ice Punch"], "phys"),
   ("Kleavor", "Choice Band", "Sharpness", "Jolly", ["Stone Axe", "X-Scissor", "Close Combat", "U-turn"], "phys"),
   ("Cradily", "Leftovers", "Storm Drain", "Bold", ["Giga Drain", "Stone Edge", "Recover", "Toxic"], "bulk"),
   ("Metagross", "Choice Band", "Clear Body", "Jolly", ["Meteor Mash", "Zen Headbutt", "Earthquake", "Bullet Punch"], "phys"),
 ], ["TRAINER_STEVEN_HNS"]),
 "SIDNEY": ("SIDNEY", [
   ("Cacturne", "Focus Sash", "Water Absorb", "Naive", ["Seed Bomb", "Sucker Punch", "Drain Punch", "Spikes"], "phys"),
   ("Shiftry", "Life Orb", "Chlorophyll", "Jolly", ["Leaf Blade", "Sucker Punch", "Knock Off", "Swords Dance"], "phys"),
   ("Zoroark", "Life Orb", "Illusion", "Timid", ["Night Daze", "Flamethrower", "Focus Blast", "Nasty Plot"], "spec"),
   ("Crawdaunt", "Life Orb", "Adaptability", "Adamant", ["Crabhammer", "Knock Off", "Aqua Jet", "Swords Dance"], "phys"),
   ("Sharpedo", "Focus Sash", "Speed Boost", "Jolly", ["Waterfall", "Crunch", "Protect", "Ice Fang"], "phys"),
   ("Absol", "Life Orb", "Super Luck", "Adamant", ["Swords Dance", "Knock Off", "Play Rough", "Psycho Cut"], "phys"),
 ], [
   ("Cacturne", "Focus Sash", "Water Absorb", "Naive", ["Seed Bomb", "Sucker Punch", "Drain Punch", "Spikes"], "phys"),
   ("Shiftry", "Life Orb", "Chlorophyll", "Jolly", ["Leaf Blade", "Sucker Punch", "Knock Off", "Swords Dance"], "phys"),
   ("Zoroark", "Life Orb", "Illusion", "Timid", ["Night Daze", "Flamethrower", "Focus Blast", "Nasty Plot"], "spec"),
   ("Mabosstiff", "Choice Band", "Intimidate", "Adamant", ["Wild Charge", "Crunch", "Play Rough", "Psychic Fangs"], "phys"),
   ("Sharpedo", "Focus Sash", "Speed Boost", "Jolly", ["Waterfall", "Crunch", "Protect", "Ice Fang"], "phys"),
   ("Absol", "Life Orb", "Super Luck", "Adamant", ["Swords Dance", "Knock Off", "Play Rough", "Psycho Cut"], "phys"),
 ]),
 "PHOEBE": ("PHOEBE", [
   ("Sableye", "Leftovers", "Prankster", "Calm", ["Will-O-Wisp", "Recover", "Knock Off", "Foul Play"], "bulk"),
   ("Spiritomb", "Leftovers", "Pressure", "Impish", ["Foul Play", "Pursuit", "Shadow Sneak", "Sucker Punch"], "bulk"),
   ("Jellicent", "Leftovers", "Water Absorb", "Bold", ["Scald", "Shadow Ball", "Recover", "Will-O-Wisp"], "bulk"),
   ("Drifblim", "Sitrus Berry", "Unburden", "Timid", ["Shadow Ball", "Hurricane", "Will-O-Wisp", "Strength Sap"], "spec"),
   ("Trevenant", "Life Orb", "Harvest", "Adamant", ["Wood Hammer", "Shadow Claw", "Horn Leech", "Trick Room"], "phys"),
   ("Dusknoir", "Leftovers", "Frisk", "Impish", ["Shadow Sneak", "Earthquake", "Will-O-Wisp", "Pain Split"], "bulk"),
 ], [
   ("Mimikyu", "Life Orb", "Disguise", "Jolly", ["Play Rough", "Shadow Sneak", "Swords Dance", "Shadow Claw"], "phys"),
   ("Sinistcha", "Leftovers", "Hospitality", "Bold", ["Matcha Gotcha", "Shadow Ball", "Rest", "Calm Mind"], "bulk"),
   ("Polteageist", "Focus Sash", "Cursed Body", "Timid", ["Shadow Ball", "Strength Sap", "Giga Drain", "Shell Smash"], "spec"),
   ("Spiritomb", "Leftovers", "Pressure", "Impish", ["Foul Play", "Pursuit", "Shadow Sneak", "Sucker Punch"], "bulk"),
   ("Banette", "Life Orb", "Frisk", "Adamant", ["Shadow Claw", "Knock Off", "Gunk Shot", "Swords Dance"], "phys"),
   ("Dusknoir", "Leftovers", "Frisk", "Impish", ["Shadow Sneak", "Earthquake", "Will-O-Wisp", "Pain Split"], "bulk"),
 ]),
 "GLACIA": ("GLACIA", [
   ("Glalie", "Focus Sash", "Moody", "Jolly", ["Freeze-Dry", "Earthquake", "Explosion", "Spikes"], "phys"),
   ("Froslass", "Leftovers", "Cursed Body", "Timid", ["Ice Beam", "Shadow Ball", "Spikes", "Destiny Bond"], "spec"),
   ("Beartic", "Choice Band", "Slush Rush", "Adamant", ["Icicle Crash", "Superpower", "Aqua Jet", "Swords Dance"], "phys"),
   ("Vanilluxe", "Life Orb", "Snow Warning", "Modest", ["Blizzard", "Freeze-Dry", "Flash Cannon", "Explosion"], "spec"),
   ("Avalugg", "Leftovers", "Sturdy", "Impish", ["Avalanche", "Earthquake", "Recover", "Rapid Spin"], "bulk"),
   ("Walrein", "Sitrus Berry", "Thick Fat", "Calm", ["Surf", "Ice Beam", "Protect", "Toxic"], "bulk"),
 ], [
   ("Glalie", "Focus Sash", "Moody", "Jolly", ["Freeze-Dry", "Earthquake", "Explosion", "Spikes"], "phys"),
   ("Froslass", "Leftovers", "Cursed Body", "Timid", ["Ice Beam", "Shadow Ball", "Spikes", "Destiny Bond"], "spec"),
   ("Cetitan", "Choice Band", "Slush Rush", "Adamant", ["Ice Shard", "Icicle Crash", "Earthquake", "Belly Drum"], "phys"),
   ("Frosmoth", "Life Orb", "Ice Scales", "Timid", ["Ice Beam", "Quiver Dance", "Bug Buzz", "Hurricane"], "spec"),
   ("Glaceon", "Leftovers", "Ice Body", "Bold", ["Ice Beam", "Freeze-Dry", "Wish", "Protect"], "bulk"),
   ("Walrein", "Sitrus Berry", "Thick Fat", "Calm", ["Surf", "Ice Beam", "Protect", "Toxic"], "bulk"),
 ]),
 "DRAKE": ("DRAKE", [
   ("Altaria", "Lum Berry", "Natural Cure", "Adamant", ["Dragon Dance", "Dragon Claw", "Roost", "Earthquake"], "phys"),
   ("Kingdra", "King's Rock", "Sniper", "Modest", ["Draco Meteor", "Hydro Pump", "Ice Beam", "Dragon Pulse"], "spec"),
   ("Flygon", "Life Orb", "Levitate", "Jolly", ["Earthquake", "Outrage", "U-turn", "Dragon Dance"], "phys"),
   ("Noivern", "Life Orb", "Frisk", "Timid", ["Draco Meteor", "Hurricane", "Flamethrower", "Roost"], "spec"),
   ("Goodra", "Assault Vest", "Sap Sipper", "Modest", ["Draco Meteor", "Fire Blast", "Sludge Bomb", "Thunderbolt"], "bulk"),
   ("Salamence", "Life Orb", "Intimidate", "Jolly", ["Dragon Dance", "Outrage", "Earthquake", "Fire Fang"], "phys"),
 ], [
   ("Altaria", "Lum Berry", "Natural Cure", "Adamant", ["Dragon Dance", "Dragon Claw", "Roost", "Earthquake"], "phys"),
   ("Kingdra", "King's Rock", "Sniper", "Modest", ["Draco Meteor", "Hydro Pump", "Ice Beam", "Dragon Pulse"], "spec"),
   ("Flygon", "Life Orb", "Levitate", "Jolly", ["Earthquake", "Outrage", "U-turn", "Dragon Dance"], "phys"),
   ("Drampa", "Choice Specs", "Berserk", "Modest", ["Draco Meteor", "Hyper Voice", "Fire Blast", "Roost"], "spec"),
   ("Hydreigon", "Choice Specs", "Levitate", "Timid", ["Draco Meteor", "Dark Pulse", "Flamethrower", "Earth Power"], "spec"),
   ("Salamence", "Life Orb", "Intimidate", "Jolly", ["Dragon Dance", "Outrage", "Earthquake", "Fire Fang"], "phys"),
 ]),
 "WALLACE": ("WALLACE", [
   ("Wailord", "Sitrus Berry", "Pressure", "Modest", ["Hydro Pump", "Ice Beam", "Water Spout", "Rest"], "bulk"),
   ("Tentacruel", "Black Sludge", "Clear Body", "Bold", ["Sludge Bomb", "Surf", "Toxic Spikes", "Rapid Spin"], "bulk"),
   ("Ludicolo", "Life Orb", "Swift Swim", "Modest", ["Hydro Pump", "Giga Drain", "Ice Beam", "Rain Dance"], "spec"),
   ("Whiscash", "Leftovers", "Oblivious", "Adamant", ["Earthquake", "Waterfall", "Dragon Dance", "Stone Edge"], "phys"),
   ("Gyarados", "Lum Berry", "Intimidate", "Jolly", ["Dragon Dance", "Waterfall", "Earthquake", "Stone Edge"], "phys"),
   ("Milotic", "Leftovers", "Marvel Scale", "Calm", ["Scald", "Recover", "Ice Beam", "Toxic"], "bulk"),
 ], [
   ("Wailord", "Sitrus Berry", "Pressure", "Modest", ["Hydro Pump", "Ice Beam", "Water Spout", "Rest"], "bulk"),
   ("Tentacruel", "Black Sludge", "Clear Body", "Bold", ["Sludge Bomb", "Surf", "Toxic Spikes", "Rapid Spin"], "bulk"),
   ("Ludicolo", "Life Orb", "Swift Swim", "Modest", ["Hydro Pump", "Giga Drain", "Ice Beam", "Rain Dance"], "spec"),
   ("Palafin", "Choice Band", "Zero to Hero", "Adamant", ["Jet Punch", "Close Combat", "Flip Turn", "Wave Crash"], "phys"),
   ("Gyarados", "Lum Berry", "Intimidate", "Jolly", ["Dragon Dance", "Waterfall", "Earthquake", "Stone Edge"], "phys"),
   ("Milotic", "Leftovers", "Marvel Scale", "Calm", ["Scald", "Recover", "Ice Beam", "Toxic"], "bulk"),
 ]),
}

for _w, _g2, _g3, _m2, _m3 in (("MAY", _GARDEVOIR, _GARDEVOIR, _MILOTIC, _MILOTIC), ("BRENDAN", _GALLADE, _GALLADE, _ABSOL, _ABSOL)):
    for _s, _ace in (("FIRE", _BLAZIKEN), ("WATER", _SWAMPERT), ("GRASS", _SCEPTILE)):
        _t2, _t3 = _partner(_w, _g2, _g3, _ace, _ace, _m2, _m3)
        TEAMS["PARTNER_%s_%s" % (_w, _s)] = (_w, _t2, _t3, ["TRAINER_PARTNER_CHAMPION_%s_%s" % (_w, _s)])
