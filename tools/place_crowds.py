#!/usr/bin/env python3
"""Places the Town Crowds objects (two tourist pairs and two passers-by) on every crowd town's map.

Run from the repo root:  python3 tools/place_crowds.py [--dry] [MapDir ...]
With no map names it handles every town in TOWN_MAPS. It is idempotent: it removes the objects it placed before
and puts new ones down, and it makes sure the town's ON_TRANSITION script calls `special TouristOnTransition`.

Rules for a standing spot (so the crowd never blocks anything):
  * a plain walkable ground tile (no grass, water, ledge, door or sign), at ground elevation
  * not next to a door, a scripted trigger tile, a sign or another NPC
  * three to seven steps from a Pokemon Center, Mart or Gym door, so people stand in front of the buildings
  * after all six objects are placed, every door and map edge that could reach another before still can
"""
import json, os, re, struct, sys, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)

# map folder -> crowd town. The four pilot towns were placed by hand and are left alone.
TOWN_MAPS = [
    'NewBarkTown_hns', 'CherrygroveCity_hns', 'VioletCity_hns', 'AzaleaTown_hns', 'EcruteakCity_hns',
    'CianwoodCity_hns', 'Mahoganytown_hns', 'BlackthornCity_hns',
    'PalletTown_hns', 'ViridianCity_hns', 'PewterCity_hns', 'CeruleanCity_hns', 'LavenderTown_hns',
    'CeladonCity_hns', 'FuchsiaCity_hns', 'SaffronCity_hns',
    'OldaleTown', 'PetalburgCity', 'RustboroCity', 'DewfordTown', 'SlateportCity', 'MauvilleCity',
    'VerdanturfTown', 'FallarborTown', 'LavaridgeTown', 'FortreeCity', 'MossdeepCity', 'SootopolisCity',
    'PacifidlogTown',
]

LAYOUTS = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts']}


def tileset_dir(name, primary):
    n = name.replace('gTileset_', '')
    s = re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', n).lower()
    return 'data/tilesets/%s/%s' % ('primary' if primary else 'secondary', s)


def load_behaviors(name, primary):
    d = tileset_dir(name, primary)
    f = d + '/metatile_attributes.bin'
    if not os.path.exists(f):
        return None
    b = open(f, 'rb').read()
    mt = os.path.getsize(d + '/metatiles.bin') // 16 if os.path.exists(d + '/metatiles.bin') else None
    if mt and len(b) == mt * 4:   # 32-bit attributes (FRLG layout): behavior is the low 9 bits
        return [struct.unpack_from('<I', b, i)[0] & 0x1FF for i in range(0, len(b), 4)]
    return [struct.unpack_from('<H', b, i)[0] & 0xFF for i in range(0, len(b), 2)]


class TownMap:
    def __init__(self, mapdir):
        self.dir = mapdir
        self.path = 'data/maps/%s/map.json' % mapdir
        self.j = json.load(open(self.path))
        lay = LAYOUTS[self.j['layout']]
        self.w, self.h = lay['width'], lay['height']
        b = open(lay['blockdata_filepath'], 'rb').read()
        self.g = [[struct.unpack_from('<H', b, (y * self.w + x) * 2)[0] for x in range(self.w)] for y in range(self.h)]
        self.nprim = 512 if lay.get('layout_version') == 'emerald' else 640   # NUM_METATILES_IN_PRIMARY per layout version
        self.pa = load_behaviors(lay['primary_tileset'], True)
        self.sa = load_behaviors(lay['secondary_tileset'], False)
        # drop objects placed by an earlier run
        self.j['object_events'] = [e for e in self.j['object_events'] if not str(e.get('script', '')).startswith('Tourist_EventScript_')]
        self.objs = {(e['x'], e['y']) for e in self.j['object_events']}
        self.warps = [(e['x'], e['y'], e['dest_map']) for e in self.j['warp_events']]
        self.triggers = {(e['x'], e['y']) for e in self.j.get('coord_events', [])}
        self.signs = {(e['x'], e['y']) for e in self.j.get('bg_events', [])}
        self.new = set()

    def behavior(self, mt):
        if mt < self.nprim:
            return self.pa[mt] if self.pa and mt < len(self.pa) else None
        k = mt - self.nprim
        return self.sa[k] if self.sa and k < len(self.sa) else None

    def ground(self, x, y):
        """Plain walkable ground at the map's normal elevation."""
        if not (0 <= x < self.w and 0 <= y < self.h):
            return False
        v = self.g[y][x]
        mt, col, el = v & 0x3FF, (v >> 10) & 3, v >> 12
        return col == 0 and el >= 3 and self.behavior(mt) in (0, 10, 33)

    def free(self, x, y):
        return self.ground(x, y) and (x, y) not in self.objs and (x, y) not in self.new and (x, y) not in self.signs

    def passable(self, x, y, extra=()):
        return self.ground(x, y) and (x, y) not in self.objs and (x, y) not in self.new and (x, y) not in extra

    def entry_nodes(self):
        nodes = []
        for (x, y, dest) in self.warps:
            for t in ((x, y + 1), (x, y - 1), (x - 1, y), (x + 1, y)):
                if self.ground(*t):
                    nodes.append(t)
                    break
        for x in range(self.w):
            for y in (0, self.h - 1):
                if self.ground(x, y):
                    nodes.append((x, y))
        for y in range(self.h):
            for x in (0, self.w - 1):
                if self.ground(x, y):
                    nodes.append((x, y))
        return nodes

    def components(self, nodes, extra=()):
        comp, label = {}, 0
        for n in nodes:
            if n in comp or not self.passable(*n, extra):
                continue
            label += 1
            comp[n] = label
            q = collections.deque([n])
            seen = {n}
            while q:
                c = q.popleft()
                for d in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    t = (c[0] + d[0], c[1] + d[1])
                    if t in seen or not self.passable(*t, extra):
                        continue
                    seen.add(t)
                    q.append(t)
                    if t in nodes_set:
                        comp[t] = label
        return comp

    def keeps_connected(self, tiles):
        global nodes_set
        nodes = self.entry_nodes()
        nodes_set = set(nodes)
        before = self.components(nodes)
        after = self.components(nodes, set(tiles))
        for a in before:
            for b in before:
                if before[a] == before[b] and (a not in after or b not in after or after[a] != after[b]):
                    return False
        return True

    def door_distances(self):
        """BFS distance from the entrance of every Pokemon Center / Mart / Gym (then any other door as a fallback)."""
        result = []
        for pref in (('POKEMON_CENTER', 'MART', 'GYM'), ('',)):
            for (x, y, dest) in self.warps:
                if not any(p in dest for p in pref):
                    continue
                s = (x, y + 1)
                if not self.ground(*s):
                    continue
                dist = {s: 0}
                q = collections.deque([s])
                while q:
                    c = q.popleft()
                    if dist[c] >= 9:
                        continue
                    for d in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        t = (c[0] + d[0], c[1] + d[1])
                        if t not in dist and self.ground(*t):
                            dist[t] = dist[c] + 1
                            q.append(t)
                result.append(((x, y), dist))
            if result:
                break
        return result

    def near_forbidden(self, x, y, r_obj=1, r_door=2, r_trig=3):
        for (ox, oy) in self.objs | self.new:
            if max(abs(ox - x), abs(oy - y)) <= r_obj:
                return True
        for (wx, wy, d) in self.warps:
            if max(abs(wx - x), abs(wy + 1 - y)) <= r_door - 1 or (abs(wx - x) <= 1 and abs(wy - y) <= 1):
                return True
        for (tx, ty) in self.triggers | self.signs:
            if max(abs(tx - x), abs(ty - y)) <= r_trig - (2 if (tx, ty) in self.signs else 0):
                return True
        return False

    def open_around(self, x, y):
        return all(self.ground(x + dx, y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1))


def obj(gfx, x, y, script, flag, wander):
    return {
        'graphics_id': gfx, 'x': x, 'y': y, 'elevation': 0,
        'movement_type': 'MOVEMENT_TYPE_LOOK_AROUND' if wander else 'MOVEMENT_TYPE_FACE_DOWN',
        'movement_range_x': 1 if wander else 0, 'movement_range_y': 1 if wander else 0,
        'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': '0',
        'script': script, 'flag': flag,
    }


def place(tm):
    doors = tm.door_distances()
    if not doors:
        return None
    anchors = []   # (kind, x, y, extra tile)
    taken = []

    def far_enough(x, y):
        return all(abs(x - ax) + abs(y - ay) >= 6 for ax, ay in taken)

    def cands(lo, hi, pair):
        out = []
        for di, (door, dist) in enumerate(doors):
            for (x, y), d in dist.items():
                if not (lo <= d <= hi):
                    continue
                if tm.near_forbidden(x, y) or not tm.open_around(x, y):
                    continue
                if abs(x - door[0]) < 2 and y - door[1] < 4:   # not straight in front of the door
                    continue
                if pair:
                    side = None
                    for sx in (-1, 1):
                        m = (x + sx, y)
                        if tm.free(*m) and not tm.near_forbidden(m[0], m[1], 1, 2, 2) and tm.ground(m[0], m[1] + 1):
                            side = m
                            break
                    if side is None:
                        continue
                    out.append((di, abs(d - 4), x, y, side))
                else:
                    out.append((di, abs(d - 5), x, y, None))
        out.sort(key=lambda c: (c[1], c[2], c[3]))
        return out

    plan = [('pair', 3, 6, True), ('pair', 3, 7, True), ('crowd', 2, 8, False), ('crowd', 2, 9, False)]
    used_doors = collections.Counter()
    for kind, lo, hi, pair in plan:
        cs = cands(lo, hi, pair)
        if not cs:
            cs = cands(2, 9, pair)
        pick = None
        # prefer a door that has not been used yet, then spread the crowd out
        for c in sorted(cs, key=lambda c: (used_doors[c[0]], c[1])):
            x, y, m = c[2], c[3], c[4]
            tiles = [(x, y)] + ([m] if m else [])
            if any(not far_enough(tx, ty) for tx, ty in tiles):
                continue
            if any((tx, ty) in tm.new for tx, ty in tiles):
                continue
            if not tm.keeps_connected(set(tm.new) | set(tiles)):
                continue
            pick = c
            break
        if pick is None:
            anchors.append((kind, None, None, None))
            continue
        di, _, x, y, m = pick
        used_doors[di] += 1
        tm.new.add((x, y))
        taken.append((x, y))
        if m:
            tm.new.add(m)
            taken.append(m)
        anchors.append((kind, x, y, m))
    return anchors


def build_objects(anchors):
    out = []
    pair_i = 0
    crowd_i = 2
    for kind, x, y, m in anchors:
        if x is None:
            if kind == 'pair':
                pair_i += 1
            else:
                crowd_i += 1
            continue
        if kind == 'pair':
            out.append(obj('OBJ_EVENT_GFX_VAR_%d' % (4 + pair_i * 2), x, y, 'Tourist_EventScript_Pair%d' % pair_i, 'FLAG_TEMP_%d' % (11 + pair_i * 2), False))
            out.append(obj('OBJ_EVENT_GFX_VAR_%d' % (5 + pair_i * 2), m[0], m[1], 'Tourist_EventScript_Mon%d' % pair_i, 'FLAG_TEMP_%d' % (12 + pair_i * 2), False))
            pair_i += 1
        else:
            out.append(obj('OBJ_EVENT_GFX_VAR_%d' % (6 + crowd_i), x, y, 'Tourist_EventScript_Crowd%d' % crowd_i, '0', True))
            crowd_i += 1
    return out


def patch_script(mapdir):
    path = 'data/maps/%s/scripts.inc' % mapdir
    s = open(path).read()
    if 'special TouristOnTransition' in s:
        return 'already'
    m = re.search(r'map_script MAP_SCRIPT_ON_TRANSITION, (\w+)', s)
    if m:
        label = m.group(1)
        lm = re.search(r'^%s::?[ \t]*\n' % re.escape(label), s, re.M)
        if not lm:
            return 'LABEL NOT FOUND (%s)' % label
        s = s[:lm.end()] + '\tspecial TouristOnTransition\n' + s[lm.end():]
    else:
        tm = re.search(r'^(\w+_MapScripts)::\n', s, re.M)
        if not tm:
            return 'NO MAPSCRIPTS TABLE'
        label = '%s_TouristTransition' % mapdir.replace('_hns', '')
        s = s[:tm.end()] + '\tmap_script MAP_SCRIPT_ON_TRANSITION, %s\n' % label + s[tm.end():]
        s = s.rstrip('\n') + '\n\n%s::\n\tspecial TouristOnTransition\n\tend\n' % label
    open(path, 'w').write(s)
    return 'patched %s' % label


def render(tm, anchors_objs):
    pts = {(o['x'], o['y']): ('P' if 'Pair' in o['script'] else 'M' if 'Mon' in o['script'] else 'C') for o in anchors_objs}
    return pts


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    dry = '--dry' in sys.argv
    maps = args or TOWN_MAPS
    for md in maps:
        tm = TownMap(md)
        anchors = place(tm)
        if anchors is None:
            print('%-26s NO DOORS' % md)
            continue
        objs = build_objects(anchors)
        placed = sum(1 for a in anchors if a[1] is not None)
        status = ''
        if not dry and placed == 0:
            status = 'no room: left alone'
        elif not dry:
            tm.j['object_events'].extend(objs)
            with open(tm.path, 'w') as f:
                json.dump(tm.j, f, indent=2, ensure_ascii=False)
                f.write('\n')
            status = patch_script(md)
        print('%-26s %d/4 slots  %s  %s' % (md, placed, [(a[0], a[1], a[2]) for a in anchors if a[1] is not None], status))


if __name__ == '__main__':
    nodes_set = set()
    main()
