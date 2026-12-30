#!/usr/bin/env python3
"""Repaint Emerald primary-tileset art with Johto/Kanto art, in place.

For each (emerald_metatile, source_metatile) pair, the 8 tile entries of the source
metatile are recolored to the palette the Emerald entry uses and written over the Emerald
tile slot (slots are shared, so the first pair to claim a slot wins). Metatile ids,
behaviors and secondary tilesets are untouched.

usage: transplant.py <dest_dir> <src_dir> <pairs.json> [--report]
"""
import sys, struct, json
from PIL import Image

def read_pal(p):
    rows = open(p).read().split('\n')[3:]
    return [tuple(int(x) for x in r.split()) for r in rows if r.strip()][:16]

def load(d):
    im = Image.open(d + '/tiles.png').convert('P')
    pals = [read_pal(d + '/palettes/%02d.pal' % i) for i in range(6)]
    mt = open(d + '/metatiles.bin', 'rb').read()
    return im, pals, mt

def entries(mt, m):
    return [((e & 0x3ff), (e >> 10) & 1, (e >> 11) & 1, e >> 12) for e in struct.unpack('<8H', mt[m*16:m*16+16])]

def tile_px(im, t):
    px = im.load(); tx, ty = (t % 16) * 8, (t // 16) * 8
    return [[px[tx + x, ty + y] & 15 for x in range(8)] for y in range(8)]

def flip(p, h, v):
    if h: p = [r[::-1] for r in p]
    if v: p = p[::-1]
    return p

def nearest(rgb, pal):
    best, bi = 1e9, 1
    for i in range(1, 16):
        c = pal[i]; d = sum((a - b) ** 2 for a, b in zip(rgb, c))
        if d < best: best, bi = d, i
    return bi

def main():
    dest, src, pairs = sys.argv[1:4]
    dim, dpals, dmt = load(dest); sim, spals, smt = load(src)
    claimed = {}; log = []
    dpx = dim.load()
    for em, sm in json.load(open(pairs)):
        de = entries(dmt, em); se = entries(smt, sm)
        for i in range(8):
            dt, dh, dv, dp = de[i]; st, sh, sv, sp = se[i]
            if dt == 0 or dp > 5: continue
            if dt in claimed:
                if claimed[dt] != (sm, i): log.append('slot %d already taken by %s, skipped E%x[%d]' % (dt, claimed[dt], em, i))
                continue
            if sp > 5: log.append('src palette >5 for E%x[%d]' % (em, i)); continue
            src_px = flip(tile_px(sim, st), sh, sv)
            out = [[0] * 8 for _ in range(8)]
            for y in range(8):
                for x in range(8):
                    ci = src_px[y][x]
                    if ci == 0:
                        # bottom-layer entries are opaque: fill with the Emerald grass ground color
                        out[y][x] = 13 if (i < 4 and dp == 2) else 0
                    else:
                        out[y][x] = nearest(spals[sp][ci], dpals[dp])
            out = flip(out, dh, dv)  # undo the destination entry's own flip
            tx, ty = (dt % 16) * 8, (dt // 16) * 8
            for y in range(8):
                for x in range(8):
                    dpx[tx + x, ty + y] = out[y][x]
            claimed[dt] = (sm, i)
    dim.save(dest + '/tiles.png')
    print('slots repainted:', len(claimed))
    if '--report' in sys.argv: print('\n'.join(log))

if __name__ == '__main__': main()
