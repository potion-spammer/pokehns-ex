#!/usr/bin/env python3
"""Draw the upper floors of tall buildings in front of weather fog.

Fog sprites sit behind the map's top background layer. Tall Johto buildings (Goldenrod Radio Tower,
Dept. Store, ...) use the COVERED layer type, so their whole body is fogged. For wall tiles that have more
solid wall directly below them (so the player can never stand right under them) a copy of the metatile with
layer type NORMAL is placed in the secondary tileset's unused ids, and the map points at the copy there.
Ground-floor tiles keep the original, so the first floor stays fogged ("low-lying fog").

usage: unfog_upper.py <config.json> [--dry]
config: {"LAYOUT_ID": [[x0,y0,x1,y1], ...]}  (tile rectangles, inclusive, to restrict where it applies)
Idempotent: positions already redirected are skipped.
"""
import sys, json, struct, re, os
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..') + '/'
HDR = open(R + 'src/data/tilesets/headers.h').read(); MTH = open(R + 'src/data/tilesets/metatiles.h').read()
LAYERS = 0xF000

def ts_files(name):
    body = re.search(r'const struct Tileset %s\s*=\s*\{(.*?)\};' % name, HDR, re.S).group(1)
    out = []
    for f in ('metatiles', 'metatileAttributes'):
        sym = re.search(r'\.%s = (\w+)' % f, body).group(1)
        out.append(R + re.search(r'%s\[\]\s*=\s*INCBIN_\w+\("([^"]+)"' % sym, MTH).group(1))
    return out

def load_ts(name):
    f1, f2 = ts_files(name)
    mt = open(f1, 'rb').read(); at = open(f2, 'rb').read()
    return f1, f2, [list(struct.unpack('<8H', mt[i:i+16])) for i in range(0, len(mt), 16)], [struct.unpack('<H', at[i:i+2])[0] for i in range(0, len(at), 2)]

def used_ids(secondary):
    used = set()
    for l in json.load(open(R + 'data/layouts/layouts.json'))['layouts']:
        if l.get('secondary_tileset') != secondary: continue
        for key in ('blockdata_filepath', 'border_filepath'):
            try: raw = open(R + l[key], 'rb').read()
            except Exception: continue
            used.update(int.from_bytes(raw[i:i+2], 'little') & 0x3ff for i in range(0, len(raw), 2))
    return used

def main():
    cfg = json.load(open(sys.argv[1])); dry = '--dry' in sys.argv
    layouts = {l['id']: l for l in json.load(open(R + 'data/layouts/layouts.json'))['layouts'] if 'id' in l}
    labels_all = open(R + 'include/constants/metatile_labels.h').read().split('\n')
    for lid, rects in cfg.items():
        L = layouts[lid]; w, h = L['width'], L['height']
        raw = bytearray(open(R + L['blockdata_filepath'], 'rb').read())
        blk = [int.from_bytes(raw[i*2:i*2+2], 'little') for i in range(w * h)]
        pf1, pf2, pe, pa = load_ts(L['primary_tileset'])
        sf1, sf2, se, sa = load_ts(L['secondary_tileset'])
        nprim = 640 if 'Hns' in L['primary_tileset'] else 512
        ent = lambda m: pe[m] if m < nprim else se[m - nprim]
        att = lambda m: pa[m] if m < nprim else sa[m - nprim]
        coll = lambda b: (b >> 10) & 3
        used = used_ids(L['secondary_tileset'])
        key = L['secondary_tileset'].replace('gTileset_', '').replace('_Hns', '').split('_')[0].lower()
        labels = '\n'.join(l for l in labels_all if key in l.lower())   # labels naming this tileset's metatiles
        free = [m for m in range(nprim, nprim + len(se)) if m not in used and not re.search(r'\b(%d|0x%X)\b' % (m, m), labels, re.I)]
        copies = {}; changed = 0
        for (x0, y0, x1, y1) in rects:
            for y in range(y0, min(y1, h - 2) + 1):
                for x in range(x0, x1 + 1):
                    b = blk[y * w + x]; m = b & 0x3ff; a = att(m)
                    if not (coll(b) and coll(blk[(y + 1) * w + x])): continue
                    if (a >> 12) != 1 or (a & 0x1ff) != 0: continue          # COVERED, plain behavior
                    if sum((v & 0x3ff) != 0 for v in ent(m)[4:]) < 3: continue   # real wall art on the top layer
                    if m not in copies:
                        if not free: sys.exit('out of free metatile ids in ' + L['secondary_tileset'])
                        copies[m] = free.pop(0)
                    blk[y * w + x] = (b & ~0x3ff) | copies[m]; changed += 1
        print(lid, 'redirected', changed, 'positions using', len(copies), 'new metatiles', copies, 'free left', len(free))
        if dry: continue
        for src, dst in copies.items():
            se[dst - nprim] = list(ent(src)); sa[dst - nprim] = (att(src) & ~LAYERS) | (0 << 12)  # NORMAL
        open(sf1, 'wb').write(b''.join(struct.pack('<8H', *e) for e in se))
        open(sf2, 'wb').write(b''.join(struct.pack('<H', a) for a in sa))
        open(R + L['blockdata_filepath'], 'wb').write(b''.join(struct.pack('<H', b) for b in blk))
main()
