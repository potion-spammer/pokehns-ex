#!/usr/bin/env python3
"""Generates the tiered (rematch round 2 / round 3) trainer teams.

Inputs : tools/tiers/data_*.py  (hand-written leader / E4 teams, see data_johto.py)
         src/data/trainers_hns.party (the base trainers, used to copy name/class/pic/music)
         data/maps/<gym>/scripts.inc (to find each gym's trainers for the reset table)
Outputs: src/data/trainers_tier.party        (new trainer entries)
         include/constants/opponents_tier.h  (ids 1519 and up)
         src/data/tier_tables.h              (base id -> tier ids, region leaders, reset list)

Run from the repo root:  python3 tools/tiers/gen_tiers.py
"""
import glob, importlib.util, os, random, re, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
FIRST_ID = 1519

T2_LEVELS = [85, 86, 87, 88, 89, 90]
T3_LEVELS = [100] * 6

# EV spreads by role. Tier 2 gets about half of the tier 3 investment.
ROLES = {
    "phys": (4, 252, 0, 0, 0, 252),
    "spec": (4, 0, 0, 252, 0, 252),
    "bulk": (252, 0, 128, 0, 128, 0),
    "mix":  (4, 128, 0, 128, 0, 248),
}

GYMS = {
    "johto": ["VioletCity_Gym_hns", "AzaleaTown_Gym_hns", "GoldenrodCity_Gym_hns", "EcruteakCity_Gym_hns",
              "CianwoodGym_hns", "OlivineCity_Gym_hns", "MahoganyTown_Gym_hns", "BlackthornCity_Gym_hns"],
    "kanto": ["PewterCity_Gym_hns", "CeruleanCity_Gym_hns", "VermilionCity_Gym_hns", "CeladonCity_Gym_hns",
              "FuchsiaCity_Gym_hns", "SaffronCity_Gym_hns", "SeafoamIslands_Gym_hns", "ViridianCity_Gym_hns"],
    "hoenn": ["RustboroCity_Gym", "DewfordTown_Gym", "MauvilleCity_Gym", "LavaridgeTown_Gym_1F",
              "LavaridgeTown_Gym_B1F", "PetalburgCity_Gym", "FortreeCity_Gym", "MossdeepCity_Gym",
              "SootopolisCity_Gym_1F", "SootopolisCity_Gym_B1F"],
}


# gym map -> the leader whose theme its trainers follow
GYM_LEADER = {
    "VioletCity_Gym_hns": "FALKNER", "AzaleaTown_Gym_hns": "BUGSY", "GoldenrodCity_Gym_hns": "WHITNEY",
    "EcruteakCity_Gym_hns": "MORTY", "CianwoodGym_hns": "CHUCK", "OlivineCity_Gym_hns": "JASMINE",
    "MahoganyTown_Gym_hns": "PRYCE", "BlackthornCity_Gym_hns": "CLAIR",
    "PewterCity_Gym_hns": "BROCK", "CeruleanCity_Gym_hns": "MISTY", "VermilionCity_Gym_hns": "LTSURGE",
    "CeladonCity_Gym_hns": "ERIKA", "FuchsiaCity_Gym_hns": "JANINE", "SaffronCity_Gym_hns": "SABRINA",
    "SeafoamIslands_Gym_hns": "BLAINE", "ViridianCity_Gym_hns": "BLUE",
    "RustboroCity_Gym": "ROXANNE", "DewfordTown_Gym": "BRAWLY", "MauvilleCity_Gym": "WATTSON",
    "LavaridgeTown_Gym_1F": "FLANNERY", "LavaridgeTown_Gym_B1F": "FLANNERY", "PetalburgCity_Gym": "NORMAN",
    "FortreeCity_Gym": "WINONA", "MossdeepCity_Gym": "TATE&LIZA",
    "SootopolisCity_Gym_1F": "JUAN", "SootopolisCity_Gym_B1F": "JUAN",
}
# leaders of the same type share a pool for their gym trainers (across regions)
TYPE_POOLS = [["FALKNER", "WINONA"], ["BROCK", "ROXANNE"], ["CHUCK", "BRAWLY"], ["LTSURGE", "WATTSON"],
              ["BLAINE", "FLANNERY"], ["WHITNEY", "NORMAN"], ["SABRINA", "TATE&LIZA"], ["MISTY", "JUAN"]]
GT_LEVELS = {2: [83, 84, 85, 86, 87], 3: [100] * 6}


def gym_trainer_teams(teams, entries):
    """Per gym trainer: a themed team drawn from the pool of leader mons of that gym's type (aces last resort)."""
    pool_of = {}
    for grp in TYPE_POOLS:
        for k in grp:
            pool_of[k] = grp
    result = {}  # base trainer const -> {2: [mons], 3: [mons]}, plus map
    for gmap, leader in GYM_LEADER.items():
        p = os.path.join(ROOT, "data/maps", gmap, "scripts.inc")
        if not os.path.exists(p):
            continue
        keys = pool_of.get(leader, [leader])
        for t in re.findall(r"trainerbattle\w* (TRAINER_\w+)", open(p, encoding="utf-8").read()):
            if t.startswith("TRAINER_BATTLE_") or t in result or t not in entries:
                continue
            if not any(l.startswith("Class:") for l in entries[t]):
                continue
            rng = random.Random(t)
            team = {}
            for tier in (2, 3):
                main_pool, aces = [], []
                for k in keys:
                    mons = teams[k][tier - 1]
                    main_pool += mons[:-1]
                    aces.append(mons[-1])
                want = len(GT_LEVELS[tier])
                rng.shuffle(main_pool)
                rng.shuffle(aces)
                picked, seen = [], set()
                for m in main_pool + aces:
                    if m[0] in seen:
                        continue
                    seen.add(m[0])
                    picked.append(m)
                    if len(picked) == want:
                        break
                team[tier] = picked
            result[t] = team
    return result


def load_party_headers():
    """name -> (const, header lines) for every trainer in trainers_hns.party, plus all consts per Name."""
    entries = {}
    cur = None
    lines = []
    for name in ("trainers_hns.party", "trainers.party"):
        lines += open(os.path.join(ROOT, "src/data", name), encoding="utf-8").read().split("\n")
        lines.append("")
    for line in lines:
        line = line.rstrip("\n")
        m = re.match(r"=== (TRAINER_\w+) ===", line)
        if m:
            cur = m.group(1)
            entries[cur] = []
            continue
        if cur is not None:
            if line.strip() == "":
                cur = None
            else:
                entries[cur].append(line)
    return entries


def all_direct():
    """Trainers that scripts fight directly (new tier-1 teams). They get the lowest ids so they stay flag-safe."""
    direct, headers = {}, {}
    for f in sorted(glob.glob(os.path.join(os.path.dirname(__file__), "data_*.py"))):
        spec = importlib.util.spec_from_file_location(os.path.basename(f)[:-3] + "_d", f)
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        direct.update(getattr(mod, "DIRECT", {}))
        headers.update(getattr(mod, "HEADERS", {}))
    return direct, headers


def all_data():
    teams = {}
    for f in sorted(glob.glob(os.path.join(os.path.dirname(__file__), "data_*.py"))):
        spec = importlib.util.spec_from_file_location(os.path.basename(f)[:-3], f)
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        for key, val in mod.TEAMS.items():
            assert key not in teams, key
            teams[key] = val
    return teams


def mon_block(mon, level, tier):
    species, item, ability, nature, moves, role = mon
    assert 1 <= len(moves) <= 4, (species, moves)
    ev = ROLES[role]
    if tier == 2:
        ev = tuple(v // 2 for v in ev)
    evs = " / ".join("%d %s" % (v, n) for v, n in zip(ev, ["HP", "Atk", "Def", "SpA", "SpD", "Spe"]))
    out = ["%s @ %s" % (species, item)]
    if ability:
        out.append("Ability: %s" % ability)
    out.append("Level: %d" % level)
    out.append("Nature: %s" % nature)
    out.append("IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe")
    out.append("EVs: " + evs)
    out += ["- " + m for m in moves]
    return "\n".join(out)


def gym_trainers(entries):
    res = {}
    for region, maps in GYMS.items():
        ids = []
        for m in maps:
            p = os.path.join(ROOT, "data/maps", m, "scripts.inc")
            if not os.path.exists(p):
                print("warning: no scripts for", m, file=sys.stderr)
                continue
            for t in re.findall(r"trainerbattle\w* (TRAINER_\w+)", open(p, encoding="utf-8").read()):
                if t.startswith("TRAINER_BATTLE_"):
                    continue  # script keyword, not a trainer
                if t not in ids:
                    ids.append(t)
        res[region] = ids
    return res


def main():
    entries = load_party_headers()
    teams = all_data()
    party, consts, mapping = [], [], []
    n = 0
    direct, overrides = all_direct()
    claimed = set()
    for spec in teams.values():
        if len(spec) > 3:
            claimed.update(spec[3])
    for key, (hdr, mons, lvls) in direct.items():
        const = "TRAINER_" + key
        consts.append((const, FIRST_ID + n))
        n += 1
        blk = ["=== %s ===" % const] + hdr + [""]
        for mon, lv in zip(mons, lvls):
            blk.append(mon_block(mon, lv, 1))
            blk.append("")
        party.append("\n".join(blk))
    direct_end = FIRST_ID + n

    def header(base, tier, key=None):
        lines = entries[base] if base in entries else None
        if lines is None:
            lines = direct[base[len("TRAINER_"):]][0]
        ov = overrides.get(key, {})
        out = []
        for l in lines:
            for field, val in ov.items():
                if l.startswith(field + ":"):
                    l = "%s: %s" % (field, val)
            if l.startswith("AI:"):
                l = "AI: Check Bad Move / Try To Faint / Check Viability" if tier == 2 else "AI: Smart Trainer / Prediction"
            elif l.startswith("Items:"):
                l = "Items: Full Restore / Full Restore" if tier == 2 else "Items: Full Restore / Full Restore / Full Restore / Full Restore"
            out.append(l)
        return out

    for key, spec in teams.items():
        leader, t2, t3 = spec[:3]
        explicit = spec[3] if len(spec) > 3 else None
        # every base trainer constant that shares this leader's Name and class gets mapped
        bases = [c for c, ls in entries.items()
                 if c not in claimed and any(l == "Name: %s" % leader for l in ls)
                 and any(l.startswith("Class: Leader") or l.startswith("Class: Elite") or l.startswith("Class: Champion")
                         for l in ls) is True]
        if explicit:
            bases = explicit
        assert bases, "no base trainer for " + leader
        ids = {}
        for tier, mons in ((2, t2), (3, t3)):
            assert len(mons) == 6 or (tier == 2 and len(mons) == 5), (key, tier)
            const = "TRAINER_TIER%d_%s" % (tier, re.sub(r"\W", "_", key))
            ids[tier] = const
            consts.append((const, FIRST_ID + n))
            n += 1
            lvls = T2_LEVELS if tier == 2 else T3_LEVELS
            lvls = lvls[len(lvls) - len(mons):]
            blk = ["=== %s ===" % const] + header(bases[0], tier, key) + [""]
            for mon, lv in zip(mons, lvls):
                blk.append(mon_block(mon, lv, tier))
                blk.append("")
            party.append("\n".join(blk))
        for b in bases:
            mapping.append((b, ids[2], ids[3]))

    # gym trainers: tier 2 / tier 3 teams themed to their gym
    for base, team in gym_trainer_teams(teams, entries).items():
        ids = {}
        for tier in (2, 3):
            const = "TRAINER_TIER%d_GT_%s" % (tier, base[len("TRAINER_"):])
            ids[tier] = const
            consts.append((const, FIRST_ID + n))
            n += 1
            blk = ["=== %s ===" % const] + header(base, tier) + [""]
            for mon, lv in zip(team[tier], GT_LEVELS[tier]):
                blk.append(mon_block(mon, lv, tier))
                blk.append("")
            party.append("\n".join(blk))
        mapping.append((base, ids[2], ids[3]))

    # Johto's steel and ice gyms: a second team per tier, used when that gym is challenged second (see alt_teams.py)
    alt_rows = []
    spec_alt = importlib.util.spec_from_file_location("alt_teams", os.path.join(os.path.dirname(__file__), "alt_teams.py"))
    mod_alt = importlib.util.module_from_spec(spec_alt)
    spec_alt.loader.exec_module(mod_alt)
    base_text = open(os.path.join(ROOT, "src/data/trainers_hns.party"), encoding="utf-8").read()
    for leader, alt in mod_alt.ALT.items():
        bases = [c for c, ls in entries.items()
                 if any(l == "Name: %s" % leader for l in ls) and any(l.startswith("Class: Leader") for l in ls)]
        gym1 = [b for b in bases if re.fullmatch(r"TRAINER_%s_1(_[23])?_HNS" % leader, b)]
        gym1.sort(key=lambda b: (len(b), b))
        assert len(gym1) == 3, gym1
        t1 = {}
        for idx, b in enumerate(gym1):
            const = "TRAINER_TIER1_ALT_" + b[len("TRAINER_"):]
            t1[b] = const
            consts.append((const, FIRST_ID + n))
            n += 1
            iv = re.search(r"=== %s ===.*?\n(IVs: [^\n]+)" % b, base_text, re.S).group(1)
            blk = ["=== %s ===" % const] + entries[b] + [""]
            for species, item, moves, lvs, rematch_only in alt["t1"]:
                if rematch_only and idx == 0:
                    continue
                blk.append(species + (" @ " + item if item else ""))
                blk.append("Level: %d" % lvs[idx])
                blk.append(iv)
                blk += ["- " + m for m in moves]
                blk.append("")
            party.append("\n".join(blk))
        ids = {}
        for tier, mons in ((2, alt["t2"]), (3, alt["t3"])):
            assert len(mons) == 6, (leader, tier)
            const = "TRAINER_TIER%d_ALT_%s" % (tier, leader)
            ids[tier] = const
            consts.append((const, FIRST_ID + n))
            n += 1
            lvls = T2_LEVELS if tier == 2 else T3_LEVELS
            blk = ["=== %s ===" % const] + header(gym1[0], tier) + [""]
            for mon, lv in zip(mons, lvls):
                blk.append(mon_block(mon, lv, tier))
                blk.append("")
            party.append("\n".join(blk))
        for b in bases:
            alt_rows.append((alt["gym"], b, t1.get(b, "0"), ids[2], ids[3]))

    with open(os.path.join(ROOT, "src/data/trainers_tier.party"), "w", encoding="utf-8") as f:
        f.write("\n".join(party) + "\n")
    with open(os.path.join(ROOT, "include/constants/opponents_tier.h"), "w") as f:
        f.write("// Generated by tools/tiers/gen_tiers.py. Do not edit.\n#ifndef GUARD_CONSTANTS_OPPONENTS_TIER_H\n#define GUARD_CONSTANTS_OPPONENTS_TIER_H\n\n")
        for c, i in consts:
            f.write("#define %-44s %d\n" % (c, i))
        f.write("#define %-44s %d\n" % ("TRAINER_TIER_DIRECT_END", direct_end))
        f.write("#define %-44s %d\n\n#endif\n" % ("TRAINER_TIER_END_ID", FIRST_ID + n))

    gt = gym_trainers(entries)
    with open(os.path.join(ROOT, "src/data/tier_tables.h"), "w") as f:
        f.write("// Generated by tools/tiers/gen_tiers.py. Do not edit.\n\n")
        f.write("static const struct TierTrainerMap sTierTrainerMap[] =\n{\n")
        for b, a, c in mapping:
            f.write("    { %s, %s, %s },\n" % (b, a, c))
        f.write("};\n\n")
        f.write("// Gyms that have a second team per tier, used when the gym is challenged second (tier 1 id is 0 where unused).\n")
        f.write("static const struct TierAltMap sTierAltMap[] =\n{\n")
        for gym, b, t1, a, c in alt_rows:
            f.write("    { TIER_ALT_%s, %s, %s, %s, %s },\n" % (gym, b, t1, a, c))
        f.write("};\n\n")
        for region in ("johto", "kanto", "hoenn"):
            f.write("static const u16 sTierReset_%s[] =\n{\n" % region)
            for t in gt[region]:
                f.write("    %s,\n" % t)
            f.write("};\n\n")
    print("generated %d tier teams, %d mapped base trainers" % (n, len(mapping)))


if __name__ == "__main__":
    main()
