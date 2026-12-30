#!/usr/bin/env python3
"""Hoenn trainer level curve.

Rewrites src/data/trainers.party (the Emerald / Hoenn trainers) so every trainer sits on the fixed
Hoenn curve (Lv 60 on the first routes up to the mid 90s for Steven), and steps every Pokemon up or
down its evolution line to suit its new level. Pokemon keep their order inside each team and their
position relative to the rest of the team's levels.

  python3 tools/hoenn_curve.py            dry run: prints a summary and writes docs/HOENN_TRAINER_LEVELS.md
  python3 tools/hoenn_curve.py --apply    also rewrites src/data/trainers.party

Run it on a clean tools/hoenn_curve_original.json + a fresh `git checkout src/data/trainers.party` when changing EXTRA. It is idempotent only against the ORIGINAL Emerald levels. It keeps a copy of those in
tools/hoenn_curve_original.json the first time it runs and always reads levels from there.
"""
import json, os, re, sys, zlib

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
PARTY = os.path.join(ROOT, "src/data/trainers.party")
ORIG = os.path.join(ROOT, "tools/hoenn_curve_original.json")
DOC = os.path.join(ROOT, "docs/HOENN_TRAINER_LEVELS.md")

# (original Emerald level, new level). Gym aces: Roxanne 15 -> 68 ... Juan 46 -> 86, Elite Four 49-55 -> 87-90,
# Wallace 58 -> 92, Steven 78 -> 96. Everything else slides along the same line.
ANCHORS = [(1, 58), (3, 60), (15, 68), (19, 70), (24, 73), (29, 76), (31, 78), (33, 80), (42, 84),
           (46, 86), (49, 87), (55, 90), (58, 92), (78, 96), (100, 100)]


def curve(level):
    if level <= ANCHORS[0][0]:
        return ANCHORS[0][1]
    for (a, na), (b, nb) in zip(ANCHORS, ANCHORS[1:]):
        if level <= b:
            return int(round(na + (nb - na) * (level - a) / (b - a)))
    return 100


# ---------------------------------------------------------------- species data
def load_species_ids():
    names = set()
    for line in open(os.path.join(ROOT, "include/constants/species.h"), encoding="utf-8"):
        m = re.match(r"#define (SPECIES_\w+)\s", line)
        if m:
            names.add(m.group(1))
    return names


def load_evolutions():
    """SPECIES_X -> [(method, target)] from species_info/*.h"""
    evo = {}
    d = os.path.join(ROOT, "src/data/pokemon/species_info")
    for fn in sorted(os.listdir(d)):
        if not fn.endswith(".h"):
            continue
        txt = open(os.path.join(d, fn), encoding="utf-8").read()
        starts = [(m.start(), m.group(1)) for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\n?\s*\{", txt)]
        for i, (pos, sp) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else len(txt)
            block = txt[pos:end]
            m = re.search(r"\.evolutions\s*=\s*EVOLUTION\(", block)
            if not m:
                continue
            j, depth = m.end(), 1
            while depth and j < len(block):
                depth += {"(": 1, ")": -1}.get(block[j], 0)
                j += 1
            body = block[m.end():j - 1]
            lst = []
            for e in re.finditer(r"\{(EVO_\w+),\s*([^,}]+),\s*(SPECIES_\w+)", body):
                lst.append((e.group(1), e.group(3)))
            evo[sp] = lst
    return evo


EVO_SKIP = ("EVO_MEGA", "EVO_PRIMAL", "EVO_BATTLE_END", "EVO_SPLIT", "EVO_MOVE_MEGA", "EVO_ITEM_MEGA")
REGIONAL = ("_ALOLA", "_GALAR", "_HISUI", "_PALDEA")


# Hoenn gym leaders field 4-6 Pokemon: (index of the mon to insert after, species, level)
EXTRA = {"TRAINER_ROXANNE_1": [(0, "Aerodactyl", 66)], "TRAINER_BRAWLY_1": [(1, "Hitmontop", 69)]}

# Story trainers keep their signature line (Wally's Gardevoir, not a Gallade)
PREFER = {"SPECIES_RALTS": "SPECIES_KIRLIA", "SPECIES_KIRLIA": "SPECIES_GARDEVOIR"}


def forward(evo, species, rng_key):
    """The next evolution(s) a trainer's mon would plausibly have taken, or None."""
    if species in PREFER:
        return PREFER[species]
    opts = []
    for method, target in evo.get(species, []):
        if method.startswith(EVO_SKIP):
            continue
        if any(target.endswith(r) for r in REGIONAL) and not any(species.endswith(r) for r in REGIONAL):
            continue
        if target not in opts:
            opts.append(target)
    if not opts:
        return None
    return opts[zlib.crc32(("%s/%s" % (rng_key, species)).encode()) % len(opts)]


def backward_map(evo):
    prev = {}
    for sp, lst in evo.items():
        for method, target in lst:
            if not method.startswith(EVO_SKIP) and target not in prev:
                prev[target] = sp
    return prev


def species_const(name, ids):
    s = name.strip()
    s = re.sub(r"\s*\((?:M|F)\)$", "", s)
    s = re.sub(r"\s*\(SPECIES_\w+\)$", "", s)
    s = s.upper().replace("'", "").replace(".", "").replace(" ", "_").replace("-", "_")
    c = "SPECIES_" + s
    return c if c in ids else None


def display_name(const, original_style):
    """Showdown-style species name for the party file."""
    n = const[len("SPECIES_"):].replace("_", " ").title()
    return n


# ---------------------------------------------------------------- party parsing
def parse_blocks(text):
    """list of dicts: header const, lines (all lines of the block)"""
    blocks, cur = [], None
    for line in text.split("\n"):
        if line.startswith("=== TRAINER"):
            cur = {"const": re.match(r"=== (TRAINER_\w+) ===", line).group(1), "lines": [line]}
            blocks.append(cur)
        elif cur is not None:
            cur["lines"].append(line)
        else:
            blocks.append({"const": None, "lines": [line]})
    return blocks


def mons_of(lines):
    """indices of species lines and level lines for each Pokemon in a trainer block"""
    mons, in_header, prev_blank = [], True, True
    for i, l in enumerate(lines):
        if i == 0:
            continue
        if l.strip() == "":
            prev_blank = True
            continue
        if prev_blank and not re.match(r"^[A-Za-z ]+:", l) and not l.startswith(("-", "/", "*")):
            mons.append({"sp": i, "lv": None})
            in_header = False
        elif mons and l.startswith("Level:"):
            mons[-1]["lv"] = i
        prev_blank = False
    return mons


def split_species_line(l):
    """'Nick (Species) (F) @ Item' -> (prefix, speciesname, suffix) so the species can be replaced in place"""
    m = re.match(r"^(?P<item_split>.*?)(?P<item> @ .*)?$", l)
    body, item = m.group("item_split"), m.group("item") or ""
    g = re.search(r"\s*\((?:M|F)\)$", body)
    gender = g.group(0) if g else ""
    if g:
        body = body[:g.start()]
    nick = re.match(r"^(.*)\s\(([^()]+)\)$", body)
    if nick:
        return nick.group(1) + " (", nick.group(2), ")" + gender + item
    return "", body, gender + item


# ---------------------------------------------------------------- main
def main():
    apply = "--apply" in sys.argv
    ids = load_species_ids()
    evo = load_evolutions()
    prev = backward_map(evo)
    text = open(PARTY, encoding="utf-8").read()
    blocks = parse_blocks(text)

    if os.path.exists(ORIG):
        original = json.load(open(ORIG))
    else:
        original = {}
        for b in blocks:
            if not b["const"]:
                continue
            mons = mons_of(b["lines"])
            original[b["const"]] = [
                {"name": split_species_line(b["lines"][m["sp"]])[1],
                 "item": b["lines"][m["sp"]].split(" @ ", 1)[1] if " @ " in b["lines"][m["sp"]] else "",
                 "lv": int(b["lines"][m["lv"]].split(":")[1]) if m["lv"] else 100}
                for m in mons]
        json.dump(original, open(ORIG, "w"), indent=0)

    rows, unmatched, evolved, changed_species = [], set(), 0, 0
    for b in blocks:
        const = b["const"]
        if not const or const not in original:
            continue
        mons = mons_of(b["lines"])
        orig = original[const]
        if not mons:
            continue
        if len(orig) != len(mons):
            print("warning: size mismatch for", const, file=sys.stderr)
            continue
        old_levels = [o["lv"] for o in orig]
        new_levels = [curve(l) for l in old_levels]
        row = {"const": const, "old": old_levels, "new": new_levels, "species": []}
        for k, (m, o) in enumerate(zip(mons, orig)):
            c = species_const(o["name"], ids)
            final = o["name"]
            if c is None:
                unmatched.add(o["name"])
            else:
                mega_holder = bool(re.search(r"ite( [XY])?$", o["item"])) and o["item"] != "Eviolite"
                cur = c
                if not mega_holder:
                    # climb up to what a trainer at this level would have, using the full line
                    for _ in range(3):
                        nxt = forward(evo, cur, const)
                        if nxt is None:
                            break
                        cur = nxt
                if cur != c:
                    final = cur  # the SPECIES_ constant is accepted by the party file
                    evolved += 1
            row["species"].append((o["name"], final))
            if apply:
                prefix, _, suffix = split_species_line(b["lines"][m["sp"]])
                b["lines"][m["sp"]] = prefix + final + suffix
                if m["lv"]:
                    b["lines"][m["lv"]] = "Level: %d" % new_levels[k]
        rows.append(row)
        if apply and const in EXTRA:
            iv = next(l for l in b["lines"] if l.startswith("IVs:"))
            for after, name, lv in sorted(EXTRA[const], reverse=True):
                end = (mons[after + 1]["sp"] if after + 1 < len(mons) else len(b["lines"])) - 1
                while b["lines"][end].strip() == "":
                    end -= 1
                b["lines"][end + 1:end + 1] = ["", name, "Level: %d" % lv, iv]

    if unmatched:
        print("species names not matched (levels still moved, species left as is):", sorted(unmatched))
    print("trainers: %d   mons evolved: %d" % (len(rows), evolved))
    top = [max(r["new"]) for r in rows]
    top.sort()
    q = lambda p: top[int(len(top) * p)]
    print("new top level: min %d, 10%% %d, median %d, 90%% %d, max %d" % (top[0], q(.1), q(.5), q(.9), top[-1]))

    os.makedirs(os.path.dirname(DOC), exist_ok=True)
    with open(DOC, "w", encoding="utf-8") as f:
        f.write("# Hoenn trainer levels\n\nGenerated by `tools/hoenn_curve.py`. Old level is the Emerald original, new is the "
                "level the game uses (top level of each team shown first).\n\n")
        f.write("Curve anchors (old -> new): " + ", ".join("%d->%d" % a for a in ANCHORS) + "\n\n")
        f.write("| Trainer | Old levels | New levels | Species changes |\n|---|---|---|---|\n")
        for r in sorted(rows, key=lambda r: (max(r["old"]), r["const"])):
            ch = ", ".join("%s>%s" % (a, b) for a, b in r["species"] if a.split(" @ ")[0] != b.split(" @ ")[0])
            f.write("| %s | %s | %s | %s |\n" % (r["const"][len("TRAINER_"):], "/".join(map(str, r["old"])),
                                              "/".join(map(str, r["new"])), ch or "-"))
    if apply:
        with open(PARTY, "w", encoding="utf-8") as f:
            f.write("\n".join("\n".join(b["lines"]) for b in blocks))
        print("rewrote", PARTY)
    else:
        print("dry run: nothing written except", DOC)


if __name__ == "__main__":
    main()
