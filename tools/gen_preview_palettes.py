#!/usr/bin/env python3
"""Generates recolored palette variants (.pal, JASC) for the location preview
pictures. Only the picture row (first 16 colors) is recolored; the name-panel
row is kept. Run from the repo root after a build (needs tiles.gbapal)."""
import struct, colorsys, os

BASE = 'graphics/map_preview'
# name: (dir, hue_deg or None, sat_mul, val_mul, val_add)
VARIANTS = {
    ('mt_ember', 'ice'):        (205, 0.45, 1.00, 0.06),
    ('mt_ember', 'volcano'):    (8,   1.25, 0.95, 0.00),
    ('seafoam_islands', 'deep'):(218, 1.10, 0.72, 0.00),
    ('pokemon_tower', 'sky'):   (200, 0.55, 1.00, 0.08),
    ('rocket_hideout', 'aqua'): (208, 1.20, 0.95, 0.00),
    ('rocket_hideout', 'magma'):(6,   1.30, 0.95, 0.00),
}

def to_rgb(c):
    return [((c >> s) & 31) * 255 // 31 for s in (0, 5, 10)]

for (d, name), (hue, sm, vm, va) in VARIANTS.items():
    cols = struct.unpack('<32H', open(f'{BASE}/{d}/tiles.gbapal', 'rb').read(64))
    out = []
    for i, c in enumerate(cols):
        r, g, b = to_rgb(c)
        if i == 0:
            pass
        elif i < 16 and not (r == g == b):
            h, s, v = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
            h = hue / 360
            s = min(1, s * sm)
            v = min(1, v * vm + va)
            r, g, b = [round(x * 255) for x in colorsys.hsv_to_rgb(h, s, v)]
        elif i < 16:
            v = min(1, (r / 255) * vm + va)
            r = g = b = round(v * 255)
        out.append((r, g, b))
    with open(f'{BASE}/{d}/{name}.pal', 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n32\n')
        for r, g, b in out:
            f.write(f'{r} {g} {b}\n')
    print('wrote', d, name)
