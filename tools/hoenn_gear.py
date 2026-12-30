#!/usr/bin/env python3
"""IV, held item and Mega Stone pass for the Hoenn bosses in src/data/trainers.party.

Targets: gym leaders (all rematches), the Elite Four, Wallace, Steven, Archie, Maxie and the Aqua / Magma admins.
  * IVs: leaders 25 on the first fight, 28 on rematches 2-3, 31 on rematches 4-5; Elite Four / Wallace / Steven 31;
         Archie, Maxie and the admins 28.
  * Items: one per Pokemon, picked from base stats (bulky -> Leftovers, strong attackers -> Life Orb / Expert Belt,
           the rest a type-boosting item or Sitrus / Lum Berry), never repeated inside a team. No Choice items or
           Assault Vest (the AI and the rebuilt movesets use status moves).
  * Mega Evolution: one Mega Stone per team on the ace-most Pokemon whose species has a Mega form here
           (a stone a trainer already holds is kept).

  python3 tools/hoenn_gear.py            dry run (prints each team)
  python3 tools/hoenn_gear.py --apply    rewrite src/data/trainers.party
Run after tools/hoenn_curve.py (it reads the evolved species names).
"""
import os, re, sys, zlib
sys.path.insert(0, os.path.dirname(__file__))
import hoenn_curve as hc

ROOT = hc.ROOT
CLASSES = ("Leader", "Elite Four", "Champion", "Aqua Leader", "Rocket Admin Hns", "Aqua Admin", "Magma Admin")
EXTRA_TARGETS = ("TRAINER_STEVEN",)


def load_stats():
    d = os.path.join(ROOT, "src/data/pokemon/species_info")
    st = {}
    for fn in sorted(os.listdir(d)):
        if not fn.endswith(".h"):
            continue
        txt = open(os.path.join(d, fn), encoding="utf-8").read()
        starts = [(m.start(), m.group(1)) for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\n?\s*\{", txt)]
        for i, (pos, sp) in enumerate(starts):
            blk = txt[pos:starts[i + 1][0] if i + 1 < len(starts) else len(txt)]
            g = lambda k: int((re.search(r"\.%s\s*=\s*(\d+)" % k, blk) or [0, 0])[1])
            t = re.search(r"\.types\s*=\s*MON_TYPES\((\w+)", blk)
            if g("baseHP"):
                st[sp] = dict(hp=g("baseHP"), atk=g("baseAttack"), df=g("baseDefense"), spa=g("baseSpAttack"),
                              spd=g("baseSpDefense"), spe=g("baseSpeed"), type=t.group(1) if t else "TYPE_NORMAL")
    return st


def load_megas():
    txt = open(os.path.join(ROOT, "src/data/pokemon/form_change_tables.h"), encoding="utf-8").read()
    mega = {}
    for m in re.finditer(r"FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM,\s*(SPECIES_\w+?)_MEGA(?:_([XYZ]))?,\s*(ITEM_\w+)\}", txt):
        base = m.group(1)
        if base not in mega:
            mega[base] = m.group(3)
    return mega


TYPE_ITEM = {"TYPE_FIRE": "Charcoal", "TYPE_WATER": "Mystic Water", "TYPE_ELECTRIC": "Magnet", "TYPE_GRASS": "Miracle Seed",
             "TYPE_ICE": "Never-Melt Ice", "TYPE_FIGHTING": "Black Belt", "TYPE_POISON": "Poison Barb",
             "TYPE_GROUND": "Soft Sand", "TYPE_FLYING": "Sharp Beak", "TYPE_PSYCHIC": "Twisted Spoon",
             "TYPE_BUG": "Silver Powder", "TYPE_ROCK": "Hard Stone", "TYPE_GHOST": "Spell Tag", "TYPE_DRAGON": "Dragon Fang",
             "TYPE_DARK": "Black Glasses", "TYPE_STEEL": "Metal Coat", "TYPE_NORMAL": "Silk Scarf"}


def pick_items(team, stats, key):
    """team: list of species consts -> list of items (None where a mega stone is already planned)"""
    used, out = set(), []
    fallbacks = ["Leftovers", "Life Orb", "Sitrus Berry", "Expert Belt", "Lum Berry", "Scope Lens"]
    for sp in team:
        s = stats.get(sp)
        if not s:
            out.append("Sitrus Berry")
            continue
        bulk = s["hp"] + s["df"] + s["spd"]
        off = max(s["atk"], s["spa"])
        if bulk >= 330 and off < 115:
            want = ["Leftovers", "Sitrus Berry"]
        elif off >= 110:
            want = ["Life Orb", "Expert Belt"]
        else:
            want = [TYPE_ITEM.get(s["type"], "Sitrus Berry"), "Sitrus Berry", "Lum Berry"]
        item = next((w for w in want + fallbacks if w not in used), "Sitrus Berry")
        used.add(item)
        out.append(item)
    return out


def main():
    apply = "--apply" in sys.argv
    stats, megas = load_stats(), load_megas()
    ids = hc.load_species_ids()
    blocks = hc.parse_blocks(open(hc.PARTY, encoding="utf-8").read())
    n_mega = n_teams = 0
    for b in blocks:
        const = b["const"]
        if not const:
            continue
        cls = re.search(r"^Class: (.*)$", "\n".join(b["lines"]), re.M)
        if not ((cls and cls.group(1).strip() in CLASSES) or const in EXTRA_TARGETS):
            continue
        mons = hc.mons_of(b["lines"])
        if not mons:
            continue
        n_teams += 1
        m_ = re.match(r"TRAINER_(\w+?)_(\d)$", const)
        rematch = int(m_.group(2)) if m_ else 1
        if cls and cls.group(1).strip() == "Leader":
            iv = 25 if rematch == 1 else (28 if rematch <= 3 else 31)
        elif cls and cls.group(1).strip() in ("Elite Four", "Champion") or const in EXTRA_TARGETS:
            iv = 31
        else:
            iv = 28
        species, holders = [], []
        for m in mons:
            pre, name, suf = hc.split_species_line(b["lines"][m["sp"]])
            c = name if name.startswith("SPECIES_") else hc.species_const(name, ids)
            species.append(c)
            item = suf.split(" @ ", 1)[1] if " @ " in suf else ""
            holders.append(item if re.search(r"ite( [XY])?$", item) and item != "Eviolite" else "")
        items = pick_items(species, stats, const)
        if not any(holders):
            for k in range(len(species) - 1, -1, -1):
                if species[k] in megas:
                    holders[k] = megas[species[k]]
                    n_mega += 1
                    break
        final = [h or i for h, i in zip(holders, items)]
        print("%-32s IV %d  %s" % (const[8:], iv, ", ".join("%s@%s" % ((s or "?")[8:].title(), f) for s, f in zip(species, final))))
        if apply:
            for m, f in zip(mons, final):
                pre, name, suf = hc.split_species_line(b["lines"][m["sp"]])
                gender = re.match(r"\s*\((?:M|F)\)", suf)
                it = f if f.startswith("ITEM_") else f
                b["lines"][m["sp"]] = "%s%s%s @ %s" % (pre, name, gender.group(0) if gender else "", it)
                # IV line: replace or insert after the level line
                ivline = "IVs: " + " / ".join("%d %s" % (iv, s) for s in ("HP", "Atk", "Def", "SpA", "SpD", "Spe"))
                j = next((x for x in range(m["sp"], len(b["lines"])) if b["lines"][x].startswith("IVs:")), None)
                if j is not None and (b["lines"][j].strip() != "" and j < (len(b["lines"]))):
                    b["lines"][j] = ivline
    print("teams: %d, new Mega Stones: %d" % (n_teams, n_mega))
    if apply:
        open(hc.PARTY, "w", encoding="utf-8").write("\n".join("\n".join(b["lines"]) for b in blocks))
        print("rewrote", hc.PARTY)


if __name__ == "__main__":
    main()
