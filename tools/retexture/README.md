Hoenn retexture tools (run from anywhere):
1. `git checkout data/tilesets/primary/general` then `python3 transplant.py <general dir> <johto_general_hns dir> hoenn_general_pairs.json`
2. `python3 bake_trees.py <general dir> <johto_general_hns dir>`
3. `python3 place_ow_mons.py` (scenery Pokemon; rerun-safe via ow_mons_placed.json)
`mapgrid.py` simulates scripted walk paths against map collision and ledges.
Tried and rejected: id-matched cliffs, sand/dirt patches: the Emerald tile slots are shared with unrelated metatiles (fences, roofs), so repainting them corrupts other art.
