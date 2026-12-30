#!/usr/bin/env python3
"""Bake the Johto big tree (layers merged) into the Emerald big-tree tile slots.

Emerald draws its 2x2-metatile tree entirely in the bottom layer; Johto splits the canopy over
both layers, so transplant.py cannot copy it entry-by-entry. Here the Johto tree is composited
into a 32x32 picture first, then each Emerald tile slot receives the matching 8x8 cell, recolored
to the Emerald palette. If two Emerald positions share one slot but need mirrored pictures, the
second position's entry gets a horizontal flip instead.
usage: bake_trees.py <dest_dir> <src_dir>
"""
import sys, struct
sys.path.insert(0, __file__.rsplit('/', 1)[0])
from transplant import read_pal, load, entries, tile_px, flip, nearest

def composite(sim, spals, smt, grid):
    # grid: 2x2 list of source metatile ids -> 16x16*... returns 32x32 of rgb or None
    img = [[None] * 32 for _ in range(32)]
    for gy in range(2):
        for gx in range(2):
            ents = entries(smt, grid[gy][gx])
            for layer in (0, 1):
                for k in range(4):
                    t, h, v, p = ents[layer * 4 + k]
                    if layer == 1 and t == 0: continue
                    px = flip(tile_px(sim, t), h, v)
                    ox, oy = gx * 16 + (k % 2) * 8, gy * 16 + (k // 2) * 8
                    for y in range(8):
                        for x in range(8):
                            ci = px[y][x]
                            if ci == 0: continue
                            img[oy + y][ox + x] = spals[p][ci]
    return img

def cell(img, cx, cy):
    return [[img[cy * 8 + y][cx * 8 + x] for x in range(8)] for y in range(8)]

def main():
    dest, src = sys.argv[1:3]
    dim, dpals, dmt = load(dest); sim, spals, smt = load(src)
    dmt = bytearray(dmt)
    img = composite(sim, spals, smt, [[0x12, 0x13], [0x22, 0x23]])
    # Emerald's tree slots are shared between mirrored positions, so the picture must be exactly mirror
    # symmetric (left half wins); otherwise a shared slot cannot satisfy both positions.
    for row in img:
        for x in range(16): row[31 - x] = row[x]
    dpx = dim.load(); claimed = {}; flipped = 0; skipped = 0
    for grid in ([[0x1d4, 0x1d5], [0x1e4, 0x1e5]], [[0x1d6, 0x1d7], [0x1e6, 0x1e7]]):
        for gy in range(2):
            for gx in range(2):
                m = grid[gy][gx]
                for k in range(4):
                    off = m * 16 + k * 2
                    e = struct.unpack('<H', dmt[off:off + 2])[0]
                    t, pal, eh, ev = e & 0x3ff, e >> 12, (e >> 10) & 1, (e >> 11) & 1
                    if t == 0: continue
                    c = cell(img, gx * 2 + (k % 2), gy * 2 + (k // 2))
                    out = [[(13 if pal == 2 else 0) if c[y][x] is None else nearest(c[y][x], dpals[pal]) for x in range(8)] for y in range(8)]
                    out = flip(out, eh, ev)  # tile data as stored: the entry's own flip bits are applied on display
                    if t in claimed:
                        prev = claimed[t]
                        if prev == out: continue
                        if flip(prev, 1, 0) == out:
                            dmt[off:off + 2] = struct.pack('<H', e ^ (1 << 10)); flipped += 1; continue
                        skipped += 1; continue
                    claimed[t] = out
                    tx, ty = (t % 16) * 8, (t // 16) * 8
                    for y in range(8):
                        for x in range(8): dpx[tx + x, ty + y] = out[y][x]
    dim.save(dest + '/tiles.png'); open(dest + '/metatiles.bin', 'wb').write(bytes(dmt))
    print('tree slots painted', len(claimed), 'flipped entries', flipped, 'conflicts skipped', skipped)

if __name__ == '__main__': main()
