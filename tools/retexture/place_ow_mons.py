#!/usr/bin/env python3
"""Place scenery overworld Pokemon in Hoenn outdoor maps.

 * birds / bugs perch on big-tree canopy metatiles (General 0x1D4-0x1D7)
 * other land species sit in walkable pockets the player cannot walk to
   (BFS from warps, map-edge connections and NPCs; water blocks)
Species come from the map's own wild encounter table (fallback: Taillow / Wurmple).
Idempotent: objects added by a previous run are listed in ow_mons_placed.json and replaced.
"""
import json, glob, random, collections, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mapgrid
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
os.chdir(ROOT)
BIRDS = {'TAILLOW','SWELLOW','SWABLU','STARLY','STARAVIA','PIDGEY','SPEAROW','HOOTHOOT','NATU','MURKROW'}
BUGS = {'WURMPLE','SILCOON','CASCOON','SURSKIT','NINCADA','VOLBEAT','ILLUMISE','LEDYBA','SPINARAK','CATERPIE','WEEDLE','KRICKETOT','COMBEE','BURMY'}
OPEN_GROUND = {0x001, 0x004}  # plain grass / flowers: nothing drawn over the sprite
TREE_TOPS = {0x1d4, 0x1d5, 0x1d6, 0x1d7}
layouts = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}
wild = collections.defaultdict(list)
for e in json.load(open('src/data/wild_encounters.json'))['wild_encounter_groups'][0]['encounters']:
    if 'land_mons' in e and 'Night' not in e.get('base_label', ''):
        for m in e['land_mons']['mons']: wild[e['map']].append(m['species'].replace('SPECIES_', ''))
summary = []
SIDE = os.path.join(os.path.dirname(__file__), 'ow_mons_placed.json')
placed = json.load(open(SIDE)) if os.path.exists(SIDE) else {}
newplaced = {}
for f in sorted(glob.glob('data/maps/*/map.json')):
    m = json.load(open(f))
    if m.get('game_version') != 'hns' or 'hns' in m['name'].lower() or m.get('map_type') not in ('MAP_TYPE_ROUTE', 'MAP_TYPE_TOWN', 'MAP_TYPE_CITY'): continue
    lay = layouts[m['layout']]
    w, h = lay['width'], lay['height']
    raw = open(lay['blockdata_filepath'], 'rb').read()
    blk = [int.from_bytes(raw[i*2:i*2+2], 'little') for i in range(w*h)]
    ev = [o for o in m['object_events'] if o not in placed.get(m['name'], [])]
    taken = {(o['x'], o['y']) for o in ev} | {(o['x'], o['y']) for o in m.get('warp_events', [])} | {(o['x'], o['y']) for o in m.get('bg_events', [])} | {(o['x'], o['y']) for o in m.get('coord_events', [])}
    # Reachability a player can achieve: walking, hopping down ledges (one way), Surf/Waterfall/Dive
    # (water counts as walkable), and Cut/Strength/Rock Smash (those blockers are objects, not collision).
    _, _, _, beh = mapgrid.load(m['layout'])
    def solid(x, y): return ((blk[y*w+x] >> 10) & 3) != 0
    seeds = [(o['x'], o['y']) for o in m.get('warp_events', [])] + [(o['x'], o['y']) for o in ev]
    for c in m.get('connections') or []:
        d = c['direction']
        for i in range(max(w, h)):
            p = {'up': (i, 0), 'down': (i, h-1), 'left': (0, i), 'right': (w-1, i)}.get(d)
            if p and p[0] < w and p[1] < h: seeds.append(p)
    seen = set(); stack = [s for s in seeds if 0 <= s[0] < w and 0 <= s[1] < h]
    while stack:
        x, y = stack.pop()
        if (x, y) in seen: continue
        seen.add((x, y))
        for dx, dy in ((1,0),(-1,0),(0,1),(0,-1)):
            nx, ny = x+dx, y+dy
            if not (0 <= nx < w and 0 <= ny < h): continue
            bh = beh(blk[ny*w+nx] & 0x3ff)
            if bh in mapgrid.LEDGE_DIR:                      # ledge: only enterable in its jump direction, lands one tile beyond
                if mapgrid.LEDGE_DIR[bh] == (dx, dy) and 0 <= nx+dx < w and 0 <= ny+dy < h and not solid(nx+dx, ny+dy):
                    stack.append((nx+dx, ny+dy))
            elif bh in mapgrid.LEDGES:                       # diagonal ledges: treat the landing tile as reachable
                stack.append((nx, ny)) if not solid(nx, ny) else None
            elif not solid(nx, ny) and (nx, ny) not in seen:
                stack.append((nx, ny))
    ledge_adj = lambda x, y: any(beh(blk[(y+dy)*w+x+dx] & 0x3ff) in mapgrid.LEDGES for dx in (-2,-1,0,1,2) for dy in (-2,-1,0,1,2) if 0 <= x+dx < w and 0 <= y+dy < h)
    pockets = [(x, y) for y in range(1, h-1) for x in range(1, w-1)
               if (x, y) not in seen and not solid(x, y) and (blk[y*w+x] & 0x3ff) in OPEN_GROUND and (x, y) not in taken and not ledge_adj(x, y)
               and sum((not solid(x+dx, y+dy)) and (x+dx, y+dy) not in seen for dx, dy in ((1,0),(-1,0),(0,1),(0,-1))) >= 2]
    near = lambda x, y: any(abs(x-a) <= 3 and abs(y-b) <= 3 for a, b in taken)
    perches = [(x, y) for y in range(h) for x in range(w) if (blk[y*w+x] & 0x3ff) in TREE_TOPS and not near(x, y)]
    land = wild.get(m['id'], [])
    birds = sorted({s for s in land if s in BIRDS}) or ['TAILLOW']
    bugs = sorted({s for s in land if s in BUGS}) or ['WURMPLE']
    others = sorted({s for s in land if s not in BIRDS and s not in BUGS}) or ['ZIGZAGOON']
    rnd = random.Random(m['name'])
    new = []
    def add(sp, xy, move, el, rx, ry):
        new.append({'graphics_id': 'OBJ_EVENT_GFX_MON_BASE+SPECIES_' + sp, 'x': xy[0], 'y': xy[1], 'elevation': el,
                    'movement_type': move, 'movement_range_x': rx, 'movement_range_y': ry, 'trainer_type': 'TRAINER_TYPE_NONE',
                    'trainer_sight_or_berry_tree_id': '0', 'script': 'NULL', 'flag': '0'})
    if len(ev) <= 50:
        rnd.shuffle(perches)
        for i, xy in enumerate(perches[:2]):
            add(rnd.choice(birds if i == 0 else bugs), xy, 'MOVEMENT_TYPE_LOOK_AROUND' if i == 0 else 'MOVEMENT_TYPE_FACE_DOWN', 4, 0, 0)
        rnd.shuffle(pockets)
        for xy in (pockets[:2] if len(pockets) <= 60 else []):
            add(rnd.choice(others), xy, 'MOVEMENT_TYPE_WANDER_AROUND', 3, 1, 1)
    newplaced[m['name']] = new
    m['object_events'] = ev + new
    json.dump(m, open(f, 'w'), indent=2); open(f, 'a').write('\n')
    summary.append((m['name'], len(perches), len(pockets), len(new)))
json.dump(newplaced, open(SIDE, 'w'), indent=1)
for s in summary: print('%-28s perches=%-3d pockets=%-4d placed=%d' % s)
