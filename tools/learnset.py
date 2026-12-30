"""Learnset lookups for the tools: what a species can know at a given level.

moves_for("Forretress") -> dict(levelup={MOVE_X: lowest level}, teach=set, egg=set)
can_know(species, move_name, level) -> True when it is a level-up move at or below `level`, a TM/tutor move or an egg move
"""
import os, re

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
_cache = {}


def _load():
    if _cache:
        return _cache
    d = os.path.join(ROOT, "src/data/pokemon")
    lvl, teach, egg = {}, {}, {}
    for fn in sorted(os.listdir(os.path.join(d, "level_up_learnsets"))):
        txt = open(os.path.join(d, "level_up_learnsets", fn), encoding="utf-8").read()
        for m in re.finditer(r"static const struct LevelUpMove (\w+)\[\] = \{(.*?)LEVEL_UP_END", txt, re.S):
            lvl[m.group(1)] = {}
            for lv, mv in re.findall(r"LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_\w+)\)", m.group(2)):
                lvl[m.group(1)][mv] = min(int(lv), lvl[m.group(1)].get(mv, 999))
    txt = open(os.path.join(d, "teachable_learnsets.h"), encoding="utf-8").read()
    for m in re.finditer(r"static const u16 (\w+)\[\] = \{(.*?)\};", txt, re.S):
        teach[m.group(1)] = set(re.findall(r"MOVE_\w+", m.group(2)))
    txt = open(os.path.join(d, "egg_moves.h"), encoding="utf-8").read()
    for m in re.finditer(r"static const u16 (\w+)\[\] = \{(.*?)\};", txt, re.S):
        egg[m.group(1)] = set(re.findall(r"MOVE_\w+", m.group(2)))
    sp = {}
    sd = os.path.join(d, "species_info")
    for fn in sorted(os.listdir(sd)):
        if not fn.endswith(".h"):
            continue
        txt = open(os.path.join(sd, fn), encoding="utf-8").read()
        starts = [(m.start(), m.group(1)) for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\n?\s*\{", txt)]
        for i, (pos, name) in enumerate(starts):
            blk = txt[pos:starts[i + 1][0] if i + 1 < len(starts) else len(txt)]
            g = lambda k: (re.search(r"\.%s\s*=\s*(\w+)" % k, blk) or [None, None])[1]
            sp[name] = (g("levelUpLearnset"), g("teachableLearnset"), g("eggMoveLearnset"))
    _cache.update(lvl=lvl, teach=teach, egg=egg, sp=sp)
    return _cache


def const(name):
    s = re.sub(r"\s*\((?:M|F)\)$", "", name.strip()).upper().replace("'", "").replace(".", "").replace(" ", "_")
    s = s.replace("-ALOLA", "_ALOLA").replace("-GALAR", "_GALAR").replace("-HISUI", "_HISUI").replace("-", "_")
    return "SPECIES_" + s


def move_const(name):
    return "MOVE_" + name.upper().replace("'", "").replace(".", "").replace(" ", "_").replace("-", "_")


def _prev_map():
    if "prev" not in _cache:
        import sys
        sys.path.insert(0, os.path.dirname(__file__))
        import hoenn_curve
        _cache["prev"] = hoenn_curve.backward_map(hoenn_curve.load_evolutions())
    return _cache["prev"]


def can_know(species, move, level, pre=None):
    """True when the species (or any earlier stage of its line) can know the move at that level."""
    c = _load()
    sc = species if species.startswith("SPECIES_") else const(species)
    sp = c["sp"].get(sc)
    if not sp:
        return None  # unknown species
    p = _prev_map().get(sc)
    if p and can_know(p, move, level):
        return True
    mv = move_const(move)
    l, t, e = sp
    if l in c["lvl"] and c["lvl"][l].get(mv, 999) <= level:
        return True
    if t in c["teach"] and mv in c["teach"][t]:
        return True
    if e in c["egg"] and mv in c["egg"][e]:
        return True
    return False
