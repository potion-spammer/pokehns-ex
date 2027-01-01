#!/usr/bin/env python3
"""Places the Town Crowds objects (two tourist pairs and two passers-by) on every crowd town's map.

Run from the repo root:  python3 tools/place_crowds.py [--dry] [MapDir ...]
With no map names it handles every town in TOWN_MAPS. It is idempotent: it removes the objects it placed before
and puts new ones down, and it makes sure the town's ON_TRANSITION script calls `special TouristOnTransition`.

Rules for a standing spot (so the crowd never blocks anything):
  * a plain walkable ground tile (no grass, water, ledge, door or sign), at ground elevation
  * not next to a door, a scripted trigger tile, a sign or another NPC
  * never on or next to a tile a cutscene walks across (the tool traces every applymovement in the map's scripts,
    e.g. SILVER leaving CHERRYGROVE)
  * tourist pairs (fighters, they never move) stand against the front of a Pokemon Center, Mart or Gym, two to
    five tiles to the side of its door, with at least two clear tiles of street in front of them
  * passers-by (they wander a little) stand in open ground away from buildings (a clear 5x5 square), at least
    five tiles from any door and seven from any edge of the map that leads to another map
  * after all six objects are placed, every door and map edge that could reach another before still can
"""
import json, os, re, struct, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tourist_lines as TL

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)

# map folder -> crowd town. The four pilot towns were hand-placed first and now follow the same rules.
TOWN_MAPS = [
    'OlivineCity_hns', 'GoldenrodCity_hns', 'VermilionCity_hns', 'LilycoveCity',
    'NewBarkTown_hns', 'CherrygroveCity_hns', 'VioletCity_hns', 'AzaleaTown_hns', 'EcruteakCity_hns',
    'CianwoodCity_hns', 'Mahoganytown_hns', 'BlackthornCity_hns',
    'PalletTown_hns', 'ViridianCity_hns', 'PewterCity_hns', 'CeruleanCity_hns', 'LavenderTown_hns',
    'CeladonCity_hns', 'FuchsiaCity_hns', 'SaffronCity_hns',
    'OldaleTown', 'PetalburgCity', 'RustboroCity', 'DewfordTown', 'SlateportCity', 'MauvilleCity',
    'VerdanturfTown', 'FallarborTown', 'LavaridgeTown', 'FortreeCity', 'MossdeepCity', 'SootopolisCity',
    'PacifidlogTown',
    'MelemeleIsle_hns', 'AkalaIsle_hns', 'UlaulaIsle_hns', 'PoniIsle_hns',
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


STEP = re.compile(r'^\s*(walk|walk_fast|walk_slow|walk_faster|walk_fastest|slow_walk|run|player_run|jump|jump_2|ride_water_current|walk_diag)_(up|down|left|right)\b')
D = {'up': (0, -1), 'down': (0, 1), 'left': (-1, 0), 'right': (1, 0)}


def scripted_tiles(mapdir, j):
    """Every tile a cutscene in this map walks an NPC or the player across, from reading its scripts.inc."""
    path = 'data/maps/%s/scripts.inc' % mapdir
    if not os.path.exists(path):
        return set()
    lines = open(path).read().split('\n')
    # movement labels -> list of (dx, dy)
    moves, cur = {}, None
    for l in lines:
        m = re.match(r'^(\w+):{1,2}\s*$', l)
        if m:
            cur = m.group(1)
            moves[cur] = []
            continue
        if cur is None:
            continue
        st = STEP.match(l)
        if st:
            n = 2 if st.group(1) == 'jump_2' else 1
            moves[cur].append((D[st.group(2)][0] * n, D[st.group(2)][1] * n))
    pos = {}
    for e in j['object_events']:
        if e.get('local_id'):
            pos[e['local_id']] = (e['x'], e['y'])
    trig = {e.get('script'): (e['x'], e['y']) for e in j.get('coord_events', [])}
    tiles = set()
    label = None
    for l in lines:
        m = re.match(r'^(\w+):{1,2}\s*$', l)
        if m:
            label = m.group(1)
            if label in trig:
                pos['OBJ_EVENT_ID_PLAYER'] = trig[label]
            continue
        a = re.match(r'^\s*applymovement\s+(\w+),\s*(\w+)', l)
        if a and a.group(2) in moves:
            who = a.group(1)
            if who in pos:
                x, y = pos[who]
                tiles.add((x, y))
                for dx, dy in moves[a.group(2)]:
                    x, y = x + dx, y + dy
                    tiles.add((x, y))
                pos[who] = (x, y)
            continue
        o = re.match(r'^\s*setobjectxy(?:perm)?\s+(\w+),\s*(-?\d+),\s*(-?\d+)', l)
        if o:
            pos[o.group(1)] = (int(o.group(2)), int(o.group(3)))
    return tiles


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
        self.scripted = scripted_tiles(mapdir, self.j)
        self.edges = [c['direction'] for c in self.j.get('connections', []) if c['direction'] in ('up', 'down', 'left', 'right')]

    def on_path(self, x, y, r=1):
        return any(max(abs(px - x), abs(py - y)) <= r for (px, py) in self.scripted)

    def edge_distance(self, x, y):
        d = {'up': y, 'down': self.h - 1 - y, 'left': x, 'right': self.w - 1 - x}
        return min([d[e] for e in self.edges] or [99])

    def door_distance(self, x, y):
        return min([max(abs(wx - x), abs(wy - y)) for (wx, wy, _) in self.warps] or [99])

    def wall(self, x, y):
        """A solid, non-water tile: a building, fence or tree."""
        if not (0 <= x < self.w and 0 <= y < self.h):
            return False
        v = self.g[y][x]
        return ((v >> 10) & 3) != 0 and not (16 <= (self.behavior(v & 0x3FF) or 0) <= 26)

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
        if self.on_path(x, y, 1):
            return True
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
    """wander is 0 for a fixed NPC, or the radius (1-2) a passer-by may drift from its spot."""
    return {
        'graphics_id': gfx, 'x': x, 'y': y, 'elevation': 0,
        'movement_type': 'MOVEMENT_TYPE_WANDER_AROUND' if wander else 'MOVEMENT_TYPE_FACE_DOWN',
        'movement_range_x': wander, 'movement_range_y': wander,
        'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': '0',
        'script': script, 'flag': flag,
    }


def place(tm):
    if not tm.door_distances():
        return None
    anchors = []   # (kind, x, y, mon tile, wander radius)
    taken = []
    pref = ('POKEMON_CENTER', 'MART', 'GYM')

    def far_enough(x, y):
        return all(abs(x - ax) + abs(y - ay) >= 6 for ax, ay in taken)

    def pair_cands():
        """Street tiles against the front of a building, two to five tiles to the side of its door."""
        out = []
        for (wx, wy, dest) in tm.warps:
            rank = 0 if any(q in dest for q in pref) else 1
            y = wy + 1
            for dx in (2, -2, 3, -3, 4, -4, 5, -5):
                x = wx + dx
                if not (tm.free(x, y) and tm.wall(x, y - 1)):
                    continue
                for sx in ((1, -1) if dx > 0 else (-1, 1)):    # the POKeMON beside its trainer, away from the door first
                    m = (x + sx, y)
                    if not tm.free(*m) or abs(m[0] - wx) < 2:
                        continue
                    if not all(tm.ground(tx, y + k) for tx in (x, m[0]) for k in (1, 2)):   # clear street in front
                        continue
                    if any(tm.near_forbidden(tx, ty, 1, 2, 2) for tx, ty in ((x, y), m)):
                        continue
                    out.append((rank, abs(abs(dx) - 3), x, y, m))
                    break
        out.sort(key=lambda c: (c[0], c[1], c[2], c[3]))
        return out

    def crowd_cands():
        """Open ground a passer-by can drift around: clear square, away from doors and from the map edges."""
        out = []
        # (wander radius, least distance from a door, least distance from a map exit); small towns relax down the list
        for r, dmin, emin in ((2, 5, 7), (1, 4, 6), (1, 3, 5)):
            for y in range(tm.h):
                for x in range(tm.w):
                    if not tm.free(x, y) or tm.door_distance(x, y) < dmin or tm.edge_distance(x, y) < emin:
                        continue
                    if not all(tm.ground(x + i, y + j) for i in range(-r, r + 1) for j in range(-r, r + 1)):
                        continue
                    if tm.on_path(x, y, r + 1) or tm.near_forbidden(x, y, r + 1, 2, r + 2):
                        continue
                    out.append((-r, -min(tm.door_distance(x, y), tm.edge_distance(x, y), 12), x, y, None))
            if out:
                break
        out.sort(key=lambda c: (c[1], c[2], c[3]))
        return out

    def open_pair_cands():
        """ALOLA has no Pokemon Centers or Marts to stand beside: a pair stands in open ground with the POKeMON next to it."""
        out = []
        for c in crowd_cands():
            x, y = c[2], c[3]
            for sx in (1, -1):
                m = (x + sx, y)
                if tm.free(*m) and tm.ground(*m):
                    out.append((0, c[1], x, y, m))
                    break
        return out

    sec = tm.j['region_map_section']
    key = next((k for k, n, r, m in TL.TOWN_LIST if m == sec), None)
    alola = next((r for k, n, r, m in TL.TOWN_LIST if m == sec), None) == 'A'
    plan = ('pair', 'pair', 'pair', 'crowd', 'crowd', 'crowd') if (key in TL.LARGE_TOWNS or alola) else ('pair', 'pair', 'crowd', 'crowd')
    for kind in plan:
        pick = None
        for c in ((open_pair_cands() if alola else pair_cands()) if kind == 'pair' else crowd_cands()):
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
            anchors.append((kind, None, None, None, 0))
            continue
        _, _, x, y, m = pick
        tm.new.add((x, y))
        taken.append((x, y))
        if m:
            tm.new.add(m)
            taken.append(m)
        anchors.append((kind, x, y, m, -pick[0] if kind == 'crowd' else 0))
    return anchors


def build_objects(anchors):
    out = []
    pair_i = crowd_i = 0
    for kind, x, y, m, r in anchors:
        if x is None:
            if kind == 'pair':
                pair_i += 1
            else:
                crowd_i += 1
            continue
        if kind == 'pair':
            out.append(obj('OBJ_EVENT_GFX_VAR_%d' % (4 + pair_i * 2), x, y, 'Tourist_EventScript_Pair%d' % pair_i, 'FLAG_TOURIST_HIDE_%d' % (pair_i * 2), 0))
            out.append(obj('OBJ_EVENT_GFX_VAR_%d' % (5 + pair_i * 2), m[0], m[1], 'Tourist_EventScript_Mon%d' % pair_i, 'FLAG_TOURIST_HIDE_%d' % (pair_i * 2 + 1), 0))
            pair_i += 1
        else:
            out.append(obj('OBJ_EVENT_GFX_VAR_%s' % 'ABC'[crowd_i], x, y, 'Tourist_EventScript_Crowd%d' % (3 + crowd_i), 'FLAG_TOURIST_HIDE_%d' % (6 + crowd_i), r))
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


def write_slot_table():
    """src/data/tourist_slots.h: how many tourist pairs and passers-by each town has room for (row = town id)."""
    cap = {}
    for md in TOWN_MAPS:
        j = json.load(open('data/maps/%s/map.json' % md))
        sc = [str(o['script']) for o in j['object_events']]
        cap[j['region_map_section']] = (sum(1 for x in sc if x.startswith('Tourist_EventScript_Pair')),
                                        sum(1 for x in sc if x.startswith('Tourist_EventScript_Crowd')))
    with open('src/data/tourist_slots.h', 'w') as f:
        f.write('// Generated by tools/place_crowds.py. Row = town id: {tourist pairs, passers-by} the town has room for.\n')
        for k, n, r, m in TL.TOWN_LIST:
            f.write('    {%d, %d}, // %s\n' % (cap.get(m, (0, 0))[0], cap.get(m, (0, 0))[1], n))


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
        # a map can only hold 64 objects (OBJECT_EVENT_TEMPLATES_COUNT); more would overwrite the flags that follow in the save block
        while len(tm.j['object_events']) + len(build_objects(anchors)) > 64 and any(a[1] is not None for a in anchors):
            live = [i for i, a in enumerate(anchors) if a[1] is not None]
            crowd = [i for i in live if anchors[i][0] != 'pair']
            drop = crowd[-1] if crowd else live[-1]
            anchors[drop] = (anchors[drop][0], None, None, None, 0)
        objs = build_objects(anchors)
        placed = sum(1 for a in anchors if a[1] is not None)
        status = ''
        if not dry:
            tm.j['object_events'].extend(objs)   # any crowd objects from an earlier run were dropped when the map loaded
            with open(tm.path, 'w') as f:
                json.dump(tm.j, f, indent=2, ensure_ascii=False)
                f.write('\n')
            status = patch_script(md) if placed else 'no room: no crowd here'

        print('%-26s %d slots  %s  %s' % (md, placed, [(a[0], a[1], a[2]) for a in anchors if a[1] is not None], status))
    if not dry:
        write_slot_table()


if __name__ == '__main__':
    nodes_set = set()
    main()
