# Pokémon Heart Soul Extended Legacy — Change Log

Personal fork of Pokémon Heart & Soul (`pokehns-expansion`) that adds Hoenn. Not for release.
Design and direction: Potion_Spammer. Code and writing: Claude AI. Everything below is untested in an emulator unless noted.

## 2027-01-01

### Route 101 Tyrantrum: stakeless fight
- Birch's Tyrantrum fight can no longer white you out. If the whole team is beaten, the scene carries on exactly as if the Tyrantrum had been defeated (the fossil-park truck hauls it away, Birch thanks you, the party is healed). Uses `B_FLAG_NO_WHITEOUT` (`FLAG_FINAL_REPLAY`), now also honoured by scripted wild battles (`CB2_EndScriptedWildBattle`).

### Title screen
- The title banner now reads "HEART & SOUL EXTENDED" (three 64x32 sprites instead of two; the art is in `graphics/title_screen/hns/emerald_version.png`, laid out as three stacked 64x32 blocks). The credits heading matches. Design & Direction stays Potion_Spammer; Code & Writing stays Claude AI.

### Story consistency (partner/rival/Wally audit)
- Shelly's recognition line at the Weather Institute no longer says the player moved into the Littleroot house with the partner when the partner was declined; that path has its own line.
- Wally's parents no longer say Wally "stood beside you" in the finale (he is not an ally). They now say he heard what you did and cheered from the road.

### PokeGear and naming fixes
- Only one PROF. ELM on the PokeGear: Elm now registers through his own entry (`FLAG_POKEGEAR_ELM`). The old Birch slot, which had been renamed "PROF. ELM" (and showed a garbled {PKMN} glyph in its description), is now "PROF. BIRCH" and stays hidden until Littleroot has been visited, so old saves lose the duplicate too.
- Silver's name is "???" until the player names him. Reaching Goldenrod (where the news asks for his name) gives him the default SILVER if the player has not named him yet, so later scenes never show "???".
- Green is registered in the PokeGear at her first meeting (Cherrygrove), not only at Pallet Town. The Pallet registration is skipped once she is registered.

## 2026-12-29

### Characters and story
- **Green** (FRLG's female lead, reformed Pokémon Adventures personality) joins the Johto/Kanto champion rotation (now Lance, partner, Blue, Green, other hero), with a manga-based team (Mega Blastoise, Ditto, Clefable, Nidoqueen, Wigglytuff, Granbull/Alakazam by tier).
- Green appears in person after Silver's first fight (Cherrygrove), after the Radio Tower (Goldenrod, 3 Revives), after Silver's last fight (Mt. Moon, Razor Claw), and in Pallet, Lavender and Mt. Silver, always worried about Silver.
- Green's Hoenn story is by phone only: after the 3rd Hoenn badge, after the truce, and after Silver leaves with Giovanni.
- Ex-rival thaw call after the Giovanni finale; Wally's family lines and a short epilogue before the credits; Birch's lab aide gifts; Sootopolis text pass.
- Solo-path home healing through the player's dog.

### Post-story friend calls
- Silver, Green, Wally and the partner call occasionally after the finale: 3000-step cooldown, one call per turn, 3 lines each (lines 2 and 3 need tier 2 and tier 3 clears), partner skipped on the solo path.

### POKéZON deliveries
- Mom's deliveries are made by a random region-themed flying Pokémon (Johto, Kanto and Hoenn pools) that swoops in at an angle, hovers during the message, and leaves toward the opposite corner. Its name and cry come from the picked species.

### Trainers and balance
- Legality audit of gym leader, trainer, E4 and champion movesets and items (illegal moves replaced, mismatched items fixed); a few competitive tweaks (Espeon, Weezing-Galar, Hitmonchan, Tyrantrum).
- Cerulean machine-part quest no longer consumes story state when the bag is full, and Cerulean gained a hint NPC line.

### Credits
- New in-game credits page: Design & Direction (Potion_Spammer), Code & Writing (Claude AI).

### Hoenn: Team Rocket and story
- Rocket takes over Hoenn because Giovanni expects no opposition (Aqua/Magma were beaten by the partner). Grunts are surprised to see you; Giovanni calls the player and partner meddlers.
- Rocket grunt teams in the Aqua, Magma and Space Center bases follow the brand: Water in Aqua bases, Fire in Magma bases, plus Poison, Dark and Psychic.
- Silver tells you (or Green asks you) to look for him at Mt. Moon for the last fight.

### Hoenn: Birch and the Pokédex
- The starter pick is gone. After the Zigzagoon rescue Birch thanks you with one of three rare Pokémon from other regions (Gible line, Larvesta line, Goomy line), scaled to the current level cap. Your Johto starter record is untouched.
- No second Pokédex: Birch only links your existing Pokédex to the Hoenn listing. The post-League National Dex upgrade scene is skipped.

### Hoenn: ex-rival and May
- The ex-rival's meetings (Route 103, Route 104/Rustboro, Route 110, Lilycove, Birch's lab) are rewritten as a bitter-to-respectful arc. Birch's child is `{EXRIVAL}` throughout the lab.
- May introduces Pokémon Contests at the Lilycove Contest Lobby on your first visit (partner May for a male player, the ex-rival May for a female player) and gives the Contest Pass.
- HM gating by Hoenn badge and substitute items for duplicate HMs were already in place.
- Birch's rescue on Route 101 is now a Jurassic Park moment: a kid runs up shouting that a TYRANTRUM escaped from the POKéZON FOSSIL PARK and is chasing Birch. After the fight a Fossil Park truck hauls it away ("life finds a way"); if you catch it, Birch is just stunned.
- Birch's bag is back in the Route 101 scene: during the Tyrantrum chase you take a Poké Ball from it (Gible, Goomy or Deino line, at level 20), then choose to add it to your team or send it to a box before the fight.
- Wild TM pickups in Hoenn no longer duplicate Johto/Kanto ones: ten TM item balls were swapped for held items, PP items or the two unused TMs (Swords Dance, Substitute).

### Kanto: no partner, Aqua and Magma scouts
- The partner no longer appears in Kanto. The Vermilion scene and the phone call inviting you to Hoenn are gone. The partner announces their own Johto gym journey and the move into the New Bark spare room at Blackthorn, and the Plateau call and the New Bark home scene now match (the partner appears at home only once you are champion).
- One Aqua or Magma scout now stands in each of Viridian, Saffron, Lavender and Celadon after your 2nd Kanto badge. They hint at the rumors about Rocket and leave after the Hoenn finale.
- The Viridian Contest Hall is closed ("OPENING SOON!") until you first visit the Lilycove Contest Lobby in Hoenn. May's intro there sets the flag and an announcement says the Kanto hall is open. Ribbons are not region-specific, so no separate ribbon storage is needed.
- Kanto trail: three PokeGear calls give the Kanto errands a purpose. After the Magnet Train repair, Green reports Rocket's emptied Silph offices and a shipping slip. After the Snorlax, the other hero reports a night ship out of Vermilion. After Blaine's gym, Green concludes Rocket has left Kanto for overseas and mentions the Aqua/Magma scouts. In Oak's lab the other hero then points to the clue map. Silver does not appear.
- After you become Hoenn champion, the other hero keeps Oak's private reserve (the starter zone) and offers to take you in, as Oak does.

## Giovanni replay (GREEN) and ally menu

- **Lance removed** from the Sootopolis final-battle ally menu (partner, Steven, Green or solo remain).
- After the finale GREEN occasionally calls (about once per 1200 steps on routes, towns and cities) to offer a replay of the Sootopolis fight: "do you remember that battle against GIOVANNI?". It is ArceOS' recording of it.
- The replay is solo (no teammate menu): your current team against Giovanni's same two finale teams, his levels shifted up to your team's level rounded down to a multiple of 5 (never below his real finale levels; species and moves stay). It reuses the Town Crowds level-shift code (`ReplayGetLevelDelta`).
- **Nothing counts:** `FLAG_DISABLE_EXP_GAIN` for the duration (no EXP), `FLAG_FINAL_REPLAY` makes prize money 0 and is also `B_FLAG_NO_WHITEOUT` (losing does not white you out; the party is healed). The battle text still says you got $0.
- Win: "Huh. That was quite the battle." Loss: "I don't think that's how it went down." Either way she offers to run it again, as many times as you like. With only one Pokemon she asks you to come back with two.
- Tested in the emulator (trigger forced on): the call, the intro text, "Loading the recording...", Giovanni's intro and phase-1 double battle start against the current team. NOT tested: finishing either phase, the win/loss lines, the replay loop, that money and EXP really stay put, the level shift with a high-level team, or the natural trigger rate. EVs may still be gained.

## PC storage: stays at 14 boxes

- A 16-box PC was built and then rolled back (commits d437cf91 and its revert). It worked (save round trip and the BOX16 screen were tested) but EWRAM is full: the two extra boxes needed ~4.8 KB and only ~0.9 KB was free, so the heap had to shrink by 4 KB, leaving ~190 bytes of EWRAM spare. Not worth it.
- **Remember:** EWRAM has ~900 bytes free. New systems should allocate from the heap while active rather than add permanent RAM.
- Still planned: Lanette's box sorting service and the PC rename.

## Pokedex area map and tier unlocks
- Newer-generation Pokemon that a region's tier unlocks (for example Starly after the Johto tier 2 clear) now appear on the Pokedex area map, on the routes and caves of that region that have land or water encounters. Before the unlock they show no location, and they follow the same Johto/Kanto/Hoenn split as the wild encounters themselves. (Not playtested.)

## Cutscene movement pass
- Route 101: the kid now shouts, then runs in from the west edge (off screen) along the free column of the two-wide path and stops right beside you (left or right depending on your column). The player and kid turn to face each other before he speaks. His old spot was inside the tree line; it is gone. Text fixed to plain FOSSIL PARK.
- Lilycove: May steps out of the CONTEST HALL door (door sound), calls out, and walks down the column beside the door, across row 5 and down to the tile right of you. The player is first stepped to a known tile so the path is always clear, and the route avoids every wandering NPC's range. After the explanation she walks back to the door and leaves (new flag FLAG_HIDE_LILYCOVE_LOBBY_MAY, 965). (Not playtested.)

## Green in Cherrygrove
- Green no longer stands in Cherrygrove before the Silver fight. She now arrives as a cutscene right after Silver leaves: she runs in from the east along the road he came by, stops beside the player (on the right), asks about the boy with long red hair, then races on west after him. Her Johto and Kanto lines now use the name the player gave the rival instead of the fixed name SILVER. (Not playtested.)

## Hoenn in the ROM (trial branch)
- Hoenn maps are now compiled into the HNS ROM (they were excluded by the build, so every link to them was dead). Map data is LZ77-compressed (about 0.44 MiB saved); the ROM uses about 31.2 of 32 MiB.
- Hoenn's General tileset now uses the Johto art for ground grass, tall grass, red flowers, signs and the big forest trees (tools/retexture/transplant.py then bake_trees.py). Cliffs, sand, paths, fences, water edges and Hoenn roofs keep their original Hoenn art.
- Scenery overworld Pokemon: birds and bugs perch on big-tree canopies and ground Pokemon sit on walled-off grass pockets, drawn from each map's own wild table (tools/retexture/place_ow_mons.py). They are decoration only. (Checked in the emulator on Route 101, Route 104 and Lilycove only.)

### Hoenn arrival continues the Johto save
- The first Hoenn map load runs a one-time setup (`FLAG_HOENN_ARRIVAL_INIT`, `data/scripts/hoenn_init.inc`): the Emerald "new game" hide flags, clock marked as set, rival-room meeting skipped, Littleroot ready for the Birch/Tyrantrum rescue. Gender, name and clock come from the Johto save.
- Moving-in no longer asks you to set the clock; the Birch greeting group and truck no longer appear.
- Fixed `{RIVAL}` (Johto rival) showing in Hoenn text: now `{PARTNER}`/`{EXRIVAL}`.
- Headless checks only: warp into Littleroot and May's house shows no truck/Birch/duplicate May. The route-gate kid trigger was not exercised (no party in the test harness).

### Roaming weather (moving fronts)
- Each region has three "lanes" of weather fronts (cycles of 83, 127 and 191 minutes of the real clock). A seeded roll per cycle decides whether a front forms, its kind (clouds, fog, rain, thunderstorm, downpour), size, where its middle passes and which of 8 directions it drifts (about 0.4 tiles of the region map per minute).
- A town or route gets the weather of any front covering its spot on the region map, so a storm can cross Route 29, reach Cherrygrove later and move on. Storms weaken to rain at their edge; towns and cities never get storms or downpours; clouds only in daytime.
- Weather is recomputed on every map load and about every 30 seconds while you stand on a map (the existing weather fade handles the change). It is a pure function of region and clock, so nothing is saved.
- Applies to outdoor maps with no weather of their own (all Johto/Kanto, and Hoenn maps whose default is sunshine). Maps with fixed weather, caves, interiors and Groudon/Kyogre weather are untouched.
- Rough share of time (host simulation, one spot per region): clear about 57-64%, rain 19-29%, fog about 19% in Johto, storms 1-6%.
- Tuning lives in the tables above `GetRoamingWeather` in `src/field_weather_effect.c`.

### Violet City young man, Mom's savings, lab assistant line
- Mom now says she'll "save some of the money you make from your journey" (no percentage).
- The Violet City young man wanders, walks up to the player when he spots them and says: "Are you from NEW BARK TOWN? Another trainer from your town just passed by here. I believe the name was LYRA/ETHAN." No battle. After that he is swapped for an identical copy at the same tile that says he wishes he could go on an adventure (`FLAG_VIOLET_RUMOR_TALKED`, `FLAG_HIDE_VIOLET_RUMOR_B`).
- The Togepi egg assistant in the Violet Pokémon Center now mentions that the other New Bark trainer used to help out in Elm's lab.
- Headless check: he wanders, spots the player and approaches with the "!" and the first line. The swap and second line were not verified.

### Fog only around the first floor (Goldenrod test)
- `tools/retexture/unfog_upper.py` (config `unfog_upper.json`): wall tiles of tall buildings that have solid wall below them are redirected to copies with layer type NORMAL, so they draw in front of the fog sprites. Ground-floor tiles keep the original and stay fogged.
- Applied to the Goldenrod Radio Tower and Department Store (61 positions, 13 new metatiles) and the Celadon Dept. Store and apartment blocks (88 positions, 9 new metatiles). Checked headless with forced fog: windows above the first floor are clear, the ground-floor band stays foggy.
- A scan of every outdoor Johto/Kanto map found no other buildings whose walls are fogged this way (Saffron's Silph Co. and most other towns already draw walls in front of the fog). Hoenn has no fog fronts, so it was left alone.

- Mom's PokéZON call now says the flying Pokémon brings the order "right to you" (not to the door).

## POKéZON deliveries: one intro per package
- When a delivery carries several items (Mom's milestone presents, the partner's stone parcels), the "POKéZON delivery! ... brought a package" intro now shows once. Each further item reads "And that's not all! MOM also sent you ..." with its own fanfare.

## Weather and the Town Map
- Fixed a bug: Hoenn's roaming weather used the Johto/Kanto coordinate table; it now uses Hoenn's own map positions.
- Map icons were tried and dropped: the Town Map is too small to read them.
- With the RADIO CARD, the POKéGEAR map's name box grows a second line showing the sky over the area under the cursor ("Sky: clear / cloudy / fog / rain / thunderstorm / downpour"), from the same moving fronts as the overworld.

## The partner's presents for your room
- Five presents from {PARTNER} in HOENN reach your room via Mom's calls, in this order: (1) a doll of YOUR starter, on ROUTE 44 as you leave MAHOGANY (thanks for healing AMPHAROS and helping JASMINE; Mom: you must have left an impression); (2) a doll of THEIR starter (same type as yours) right after you first enter KANTO; (3) WAILMER doll after VERMILION; (4) LAPRAS doll after CINNABAR; (5) SNORLAX doll after CELADON.
- Needs: AMPHAROS healed, partner met, partner not declined, Match Call on. The decoration goes straight to the PC (it waits if the PC has no room) and Mom doesn't name the sender in the first two presents and calls {PARTNER} by name from the third (VERMILION) on, warming up with each one.
- Mom's own savings presents changed to avoid duplicates: her starter doll (at 10,000 saved) is now the KANTO starter whose type beats yours (Chikorita: CHARIZARD, Cyndaquil: BLASTOISE, Totodile: VENUSAUR), and her top decoration (at 50,000) is a SWABLU DOLL instead of SNORLAX.

## Story pass: partner romance, Silver's name, presents timeline
- The partner is on a break from their KANTO LEAGUE run when you meet in OLIVINE (they never mention that they already finished it). After the DRAGON'S DEN and the BLACKTHORN scene, once you leave town the partner calls: they want to run the JOHTO gyms and need somewhere to stay, you patch MOM into the call, she offers the spare room, and the partner is in NEW BARK by the time you get home.
- Silver's name now comes from the name you gave him everywhere it was hardcoded (Green's calls, the Kanto trail calls, the partner's Mahogany call, the Space Center finale).
- Relationship beats told through what you said (you are the silent protagonist): at home the partner credits something you said about losing to WHITNEY's MILTANK, mentions Norman's advice about honest friends, and brings up the ROCKET hideout argument ("next time I get a say").
- Shelly recognises the partner AND you as the pair from the LITTLEROOT house; the Ever Grande champion intro now plays on the League asking the partner to defend the title ("I may have forgotten to mention it. On purpose.").
- The ex-rival gets an earlier, reluctant PokéGear call after the WEATHER INSTITUTE battle (asking if the partner is okay), so his later thaw is earned.
- Partner presents: present 2 now arrives on reaching BLACKTHORN, before the partner moves in. Presents 3 to 5 are named in Mom's calls: the partner has moved in, confessed over breakfast, and has the dolls shipped from HOENN.
- How the partner knows your story: the PELIPPER-delivered morning paper carries the RADIO TOWER news, LANCE has told them about the young trainer who went into a ROCKET hideout with him at the LAKE OF RAGE, and the radio staff keep saying your name (Mahogany call). Their own JOHTO run is quieter than yours: no ROCKET anywhere ("I haven't seen a single grunt"), and they only glimpse a legendary beast streaking across a route.

## PELIPPER POST (world news)
- A PELIPPER drops in like a POKéZON delivery, you read a one-line headline, and it flies off. One-time each, outdoors only, never mid-cutscene.
- PELIPPER removed from the POKéZON deliverer pool (it is now the news messenger only).
- Headlines: (1) Goldenrod Radio Tower / Rocket crash (once the radio is restored), (2) the other hero sweeping the Johto gyms (name shown is ETHAN or LYRA by gender, after badge 8), (3) the partner as Kanto League champion (after badge 10), (4) Magnet Train running again, (5) the Vermilion Snorlax moves, (6) Aqua/Magma truce, (7) Giovanni defeated.
- Code: `News_TryTrigger` / `sPelipperNews[]` in `src/mom_savings.c`, scripts in `data/scripts/pelipper_news.inc`, special `StartNewsDeliveryAnim`, flags `FLAG_PELIPPER_NEWS_1..7`. Add a headline by adding a table row, a script and a flag.

## Champion rotation: Oak scene and Hall of Fame match the champion
- The PokéGear call is gone. When PROF. OAK walks into the Champions Room, whoever holds the seat reacts in person (`ChampionRotation_OakReaction`): Lance (honored), the partner (their dad talks about OAK at dinner, sends regards to BIRCH), BLUE ("Gramps?!"), GREEN (OAK trusted her), and the other hero (ETHAN/LYRA), who greets OAK and gushes about caring for a random starter at his lab.
- The Hall of Fame no longer hardcodes Lance: the object uses the champion's sprite (`VAR_OBJ_GFX_ID_E`, set when the Champions Room loads) and each rotating champion has their own Hall of Fame speech. Lance keeps both original speeches.

## Rotating champions: battle lines and the Hoenn Hall of Fame
- Mid-battle lines (trainer slides) for every rotating champion: ETHAN, LYRA, BLUE, GREEN, the partner (BRENDAN/MAY), the Hoenn rival (BRENDAN/MAY) and STEVEN. Five lines each: first of their POKéMON down, first super-effective hit, last POKéMON out, last POKéMON low on HP, Mega Evolution. Written in each one's voice (cocky BLUE, warm GREEN, playful partner, prickly rival, formal STEVEN, eager ETHAN/LYRA). Lookup is by champion in `src/data/champion_slides.h` (works for all tier teams via `Tier_GetBaseTrainerId`); everyone else has no slides.
- HOENN Hall of Fame: the greeter uses the champion's sprite and has speeches for STEVEN, the partner and the rival (WALLACE keeps his). The ticket speech now only plays if a ticket is actually missing, instead of every run.

## Mid-battle lines for the named trainers
- 49 characters, 196 lines (`src/data/leader_slides.h`): every gym leader in Johto, Kanto and Hoenn (including Tate & Liza as a duo), the Johto Elite Four plus Lance, Lorelei and Agatha, Red (silent, just "…"), Blue as the Viridian leader, Silver (all stages), Giovanni and the Rocket executives (Archer, Proton, Petrel, Ariana), the Hoenn Elite Four and Wallace, Archie, Maxie, Shelly, Matt, Tabitha and Wally.
- Four lines each, in the character's voice: first of their POKéMON down, first super-effective hit, last POKéMON out, last POKéMON low on HP. Every rematch, POSTOBC and tier team of a character shares their lines.
- Headless check on BUGSY: the first-down and last-POKéMON lines show up mid-fight with his sprite on screen. The super-effective and low-HP lines are untested in play.

## Town Crowds (tourists, passers-by, battles) - every town
- **Rolled out to 32 towns** (the four hand-placed pilots plus 28 more): JOHTO: New Bark, Cherrygrove, Violet, Azalea, Goldenrod, Ecruteak, Olivine, Cianwood, Mahogany, Blackthorn. KANTO: Pallet, Viridian, Pewter, Cerulean, Vermilion, Lavender, Celadon, Fuchsia, Saffron. HOENN: Oldale, Petalburg, Rustboro, Dewford, Slateport, Mauville, Verdanturf, Fallarbor, Lavaridge, Fortree, Lilycove, Mossdeep, Sootopolis (Pacifidlog has no room, Littleroot and Ever Grande are left alone). `tools/place_crowds.py` picks the standing spots by reading each map's walkable tiles (3-7 steps from a Center, Mart or Gym door, off to the side, away from signs, triggers and NPCs) and checks every door and map edge can still reach the others. Small towns (Verdanturf, Lavaridge, Fortree, Mahogany, Cianwood, Fallarbor, Sootopolis) got 1-3 of the 4 slots. Scripted scenes in these towns were not re-tested with the crowd standing there.
- **The crowd follows the story.** One world record counts town entries (a reshuffle every 5, anywhere) and each Elite Four clear reshuffles everything. The seed also includes a story stage (total badges, Ecruteak, the train, Lilycove, each league clear, the truce, Giovanni, tiers 2 and 3), so every new badge or story beat changes who is standing where. Hoenn towns only get Johto and Kanto visitors after Lilycove has been reached.
- **Visitors scale to you**: the strongest visitor POKéMON sits at the average level of your three strongest, so the fight is even whether you are Lv 20 or Lv 100. Low-level route trainers' teams evolve (or step back down) along their level-up evolutions to fit: a Squirtle line Lv 5 trainer fights with a Blastoise Lv 38 when you are around Lv 40. The overworld POKéMON next to the trainer is the same fitted species.
- **Visitor movesets are rebuilt for their new level and species** (`TouristFixMoveset`): every move comes from that species' own learnset (level-up moves up to the scaled level, plus TM/tutor moves whose power fits the level). Four slots: the strongest STAB attack (favouring the species' better attacking stat), a coverage attack of a different type, one utility move (a setup move that suits the species, recovery for bulky ones, or a status move such as Spore or Thunder Wave) and the best remaining attack. Self-KO moves, recharge moves, OHKO moves and similar are never picked. A species with nothing for a role gets another attack. Headless check: the Lv 38 Blastoise opened with Brine and Flash Cannon (STAB plus coverage).
- The offer no longer says "no stakes": "My BLASTOISE and I are looking for a battle. Care to join us?".
- 3 more PELIPPER headlines for each league clear (10-12: JOHTO, KANTO, HOENN champion) and 2 for the tiers (13: gyms reopen, 14: strongest trainers arrive), alongside the existing connection headlines (4 train, 8 cruises, 9 SS ANNE).
- About 100 more lines (town-by-town locals for every new town, tier reactions, snow talk and extra tourist lines). Records: `VAR_TOURIST_TOWN_0` (world), `_1.._5` (battled bits for up to 40 towns), `_6` (epoch of those bits), `_7` (layout marker).
- Original pilot notes follow. Each town has four crowd slots. The tourist pairs stand on the street in front of a building, two to three tiles to the side of its door so the door and its approach stay clear (a check confirms no part of the town gets cut off); the passers-by are on open ground: two **tourist trainers** (a visitor with their lead POKéMON standing beside them) and two **chatty passers-by**. Residents, shopkeepers, gym trainers and story NPCs are never touched.
- Unlock stages (announced by PELIPPER POST): entering ECRUTEAK prints "HOENN-JOHTO CRUISES OPEN" (headline 8); the first visit to OLIVINE brings HOENN visitors to JOHTO; the fixed MAGNET TRAIN (headline 4, reworded to "JOHTO-KANTO TRAIN RUNNING!") brings KANTO visitors to JOHTO and HOENN visitors plus JOHTO commuters to KANTO; arriving in LILYCOVE prints "SS ANNE EXPANDS ITS ROUTE" (headline 9) and every region gets both other regions' visitors.
- Refresh: every town counts entries from outside the town (not leaving a house) and rerolls its crowd every 3 visits (adjustable per town in `sTowns[]`), and every town rerolls after any Elite Four clear (not on badges). Who stands where is derived from a per-town record (one var each) and never uses flags to show or hide: the sprite vars `VAR_OBJ_GFX_ID_4..9` pick the sprite, and `FLAG_TEMP_11..14` only hide the tourist pair when nobody can visit yet.
- Lines are picked at random each time you talk and never repeat back to back. A passer-by is fixed to one category when the crowd rolls (local, event reaction, tourist, champion recognition, weather), and a tourist only talks about their own region plus the town they are visiting (Hoenn tourists never mention Kanto in Hoenn). Event and champion lines are gated by the same flags as the PELIPPER headlines and the three E4 clears.
- 75 lines in `tools/tourist_lines.py` (edit there, then `python3 tools/tourist_lines.py .` regenerates `src/data/tourist_lines.h` and `docs/TOWN_CROWDS_TABLES.md`, the review tables).
- Tourist battles: talk to a tourist trainer, hear their line, and they offer a friendly battle (yes/no). Decline: "No problem. Maybe next time!". Already battled this refresh: "It was fun battling you!". Visitors are recycled from their own region's route trainers (14 per region) with their own team, **scaled to your party (see above)**. No money, no EXP, no whiteout on a loss, no match call, the original route trainer's defeated flag and rematches are never read or written, and your whole team is healed afterwards (win or lose). Items used in the fight stay used.
- Code: `src/tourists.c` (crowd roll, line picker, battle setup), `data/scripts/tourists.inc`, `gTouristBattle` hooks in `battle_setup.c` / `battle_script_commands.c` / `battle_main.c` / `data/battle_scripts_1.s`, `TouristGetLevelDelta` / `TouristFitSpecies` in `tourists.c`, records in `VAR_TOURIST_TOWN_0..7` (repurposed Emerald-only vars).
- Headless checks (OLIVINE and LILYCOVE, no real play): tourist and POKéMON appear, the line shows, the offer and both answers work, a win returns to the town with the heal line and no money line, a loss returns to the town with no whiteout, a second talk gives "It was fun battling you!". GOLDENROD and VERMILION objects are are placed the same way and the pairs were looked at in a screenshot only for GOLDENROD. Passer-by categories, refresh timing and the unlock headlines are untested in play.

## Rare snow with hail (roaming weather)
- The weather fronts that drift across each region now include a very rare snow front: about one front in 200 in JOHTO and KANTO, one in 330 in HOENN (towns included; snow does not turn into rain in towns). It shows the normal snowfall and the Town Map line reads "Sky: snow and hail".
- Battles that start under a roaming snow front begin with hail ("It's hailing!") rather than snow weather. Maps that are snowy all the time keep their existing snow behaviour.
- Passers-by in a snowfall talk about the snow (extra lines, picked more often while it falls).
- Headless check: forced a snow front in SLATEPORT: snow falls, a tourist battle opens with "It's hailing!". The real random rate was not observed.

## Hoenn level curve (replaces badge-count scaling)
- Every Hoenn trainer now has fixed levels on one curve (`tools/hoenn_curve.py`, original Emerald levels kept in `tools/hoenn_curve_original.json`). Gym aces: ROXANNE 68, BRAWLY 70, WATTSON 73, FLANNERY 76, NORMAN 78, WINONA 80, TATE & LIZA 84, JUAN 86. Elite Four 87-90, WALLACE 92, STEVEN 96. Route trainers start at Lv 60. The player level cap table already lines up with these (72 at 17 badges up to 90 at 23). The full old-to-new table is in `docs/HOENN_TRAINER_LEVELS.md`.
- The runtime badge-based scaling of Hoenn trainers is removed. Wild POKéMON keep their route levels (the rare wild route boss still uses the old bonus).
- 1071 POKéMON were stepped along their evolution lines to suit the new levels (Geodude to Golem, Nosepass to Probopass and so on). Story trainers keep their line (WALLY gets Gardevoir, not Gallade). Mega Stone holders were left alone.
- Hoenn trainers (not tier teams) get their moves rebuilt from each POKéMON's learnset at battle time, with the same STAB / coverage / utility / best-attack picker as the Town Crowd visitors, so no Emerald Lv 15 movesets linger at Lv 70+.
- Every Hoenn gym leader now fields 4-6 POKéMON: ROXANNE gets an Aerodactyl and BRAWLY a Hitmontop on their first fights, all others already had 4 or more.

## Olivine and Mahogany: two teams per tier
- JASMINE (steel) and PRYCE (ice) can be challenged in either order. The game records which one fell first in each of the three tiers (6 new flags). The gym challenged first uses its original team, the gym challenged second uses a second team: in tier 1 the second-gym team is a few levels higher with a different roster, and in tiers 2 and 3 it is a new six-POKéMON team. JASMINE B: Ferrothorn, Mawile, Empoleon, Aggron, Lucario, Metagross (tier 2) and Corviknight, Kartana in tier 3. PRYCE B: Beartic, Mr. Rime, Jynx, Glaceon, Avalugg, Cetitan.
- The leader's rematch fights follow the same order. Every move was checked against that POKéMON's learnset (`tools/learnset.py`). Gym trainers still have one team.
- Headless checks: tier 1 JASMINE opened with Skarmory Lv 35 normally and Forretress Lv 38 after MAHOGANY was beaten first; PRYCE opened with Cloyster Lv 36 after OLIVINE first; tier 2 JASMINE opened with Ferrothorn Lv 85 after MAHOGANY first; ROXANNE opened with Golem Lv 66 using Stone Edge. The other tier 3 teams and the later mons in each team were not seen in play.

## Hoenn bosses: IVs, held items, Mega Stones (`tools/hoenn_gear.py`)
- Covers the gym leaders (every rematch), the Elite Four, Wallace, Steven, Archie, Maxie and the Aqua / Magma admins (55 teams). IVs: leaders 25 on the first fight, 28 on rematches 2-3, 31 on rematches 4-5; Elite Four, Wallace and Steven 31; Archie, Maxie and admins 28.
- Every POKéMON gets one held item from its stats: bulky ones Leftovers or Sitrus Berry, hard hitters Life Orb or Expert Belt, the rest a type-boosting item or Lum Berry. No repeats inside a team. No Choice items or Assault Vest, since these trainers use status moves.
- 14 teams gained a Mega Stone on their ace-most Mega-capable POKéMON (for example ROXANNE's Aerodactyl, BRAWLY's Medicham, FLANNERY's Camerupt, WINONA's Altaria, WALLACE's Gyarados, STEVEN's Metagross, ARCHIE's Sharpedo, MAXIE's Camerupt, T&L's Slowbro); stones a trainer already held were kept. Headless check: the data builds and ROXANNE's Golem fight runs; no Mega Evolution was seen in play yet.

## Town Crowds: fewer people, better spots
- Nobody is out until the first visitors can travel. Passers-by are held back like the tourist trainers.
- Small towns show 3 people in total (1-2 tourist trainers, 1-2 passers-by). Large cities show 5 (2-3 of each).
- Tourist trainers and their Pokémon stand still against a building front, never in front of a door.
- Passers-by wander in open ground, away from doors and town exits.
- Nobody is placed on a cutscene path (for example Silver's walk out of Cherrygrove).
- Verdanturf and Pacifidlog have no room, so they stay empty. Cherrygrove, Lavaridge and Fortree have room for one pair only.

## Fix: Violet City Kimono Girl coming back
- Violet City had 65 objects, one more than a map can hold (64). The extra one overwrote saved story flags, including the Kimono Girl's "already gone" flag, so she returned whenever you re-entered town.
- The crowd placer now never takes a map past 64 objects and drops the last crowd members first. Violet has 2 trainer pairs and 2 passers-by. No other map is over the limit.

## PokeGear contacts
- Everyone who phones you is now added to the PokeGear list the first time they call: PROF. ELM, PROF. OAK, SILVER, GREEN, the other New Bark hero (ETHAN or LYRA), MR. POKéMON and PROF. BIRCH.
- Each contact can be called back and answers with a line that follows the story (champion titles, Hoenn).
- The contact list was too small for the new entries, so it is larger now.
- Registration is automatic: any call that starts with the caller's name registers that caller, including calls added later.

### PokeGear: meeting-time registration for the new characters
- The other New Bark hero is registered the first time you talk to them in New Bark Town. This needs the PokeGear first. The Goldenrod meeting is the backup.
- GREEN is registered the first time you meet her (Cherrygrove, Pallet, Goldenrod, Mt. Moon, Lavender or Mt. Silver). Each registration plays the same fanfare and message as the partner's.
- Registering at the first call still works as a fallback for any caller.

### PokeGear: call-back lines
- Each new contact has a small table of lines. When you call them, one is picked at random from the lines unlocked so far (start, League champion, KANTO champion for Oak, Hoenn).
- SILVER is the exception. You aren't friends, so he's curt and hangs up on you ("We're not friends… Click.").

### Mid-battle lines: fewer interruptions
- Each line makes the trainer slide in, speak and slide out, and they used to stack up (first KO, super-effective hit, last POKéMON out, last POKéMON low on HP).
- Now a fight gets one early line (first KO or first super-effective hit, whichever comes first) and then the last-POKéMON lines.
- Teams of up to 3 POKéMON get two lines in total. Larger teams get three.

### Violet City Kimono Girl: only for her scene
- Every time you enter Violet City she is now hidden unless her scene is pending (right after you receive the egg). This also repairs saves where her flag was already overwritten.

## Hoenn location tab themes
All 89 Hoenn map sections now use themed location tabs (town, city, route, ocean, cave, historic, underwater) instead of the default wooden sign.

## Location preview pictures
- Entering certain dungeons, towers and big buildings now shows a full-screen picture with the place name (every time you enter from outside, A/B skips after half a second). The pictures are the FireRed/LeafGreen location previews, reused by mood; some have recolored palettes (Ice Path/Snowswept Cavern icy, Fiery Path/Mt. Chimney/Scorched Slab volcanic, Seafloor Cavern deep blue, Sky Pillar/Navel Rock sky, Aqua/Magma Hideouts blue/red).
- Kanto: Viridian Forest, Mt. Moon, Diglett's Cave, Rock Tunnel, Seafoam, Safari Zone, Rocket Hideout (also Mahogany's), Victory Road, Cerulean Cave, Power Plant. Johto: Union Cave, Dark Cave, Cliff Cave, Mt. Mortar, Slowpoke Well, Tohjo Falls, Whirl Islands, Ice Path, Dragon's Den, Mt. Silver, Ilex Forest, Burned/Sprout/Tin/Embedded Towers, Ruins of Alph, Olivine Lighthouse. Hoenn: caves, ruins, Mt. Pyre, Sky Pillar, Victory Road, Petalburg Woods, hideouts, New Mauville.
- Department stores (Celadon, Goldenrod, Lilycove) and the Goldenrod Radio Tower use the Silph Co. picture (tools/gen_location_previews.py).
- Added missing region map sections so these Hoenn areas have a name: Aqua/Magma Hideout, Mirage Tower, Artisan/Marine/Terra/Altering Caves, Desert Underpass, Navel Rock, underwater areas.
- Saffron's Silph Co. uses the Silph Co. picture, and Lavender's Radio Tower (the old Pokémon Tower) uses the Pokémon Tower picture.

## Hoenn townsfolk use the Heart & Soul sprites
- 729 Hoenn characters on 238 maps now use the Heart & Soul version of their sprite when one exists (sailors, fishermen, hikers, nurses, Mart clerks, Steven, and so on), so they match Johto and Kanto.
- Left on the original art on purpose: Aqua and Magma members, Archie, Maxie, and field objects that moves check by sprite (cuttable trees, smashable rocks, boulders, item balls).
- Trainers in these classes now use an existing Heart & Soul sprite: Cooltrainer and Dragon Tamer (Cooltrainer M/F), Battle Girl, Guitarist (Rocker), Bird Keeper, Hex Maniac (Channeler), Expert and Old Couple (Sage / Old Woman, also used for the ordinary elderly townsfolk), Tuber and Sis and Bro, Pokemaniac, Bug Maniac and Collector (Super Nerd), Pokefan M, School Kid M. 134 trainers on 47 maps.

## Hoenn Pokémon sprites and Nuzlocke zones
- Hoenn's overworld Pokémon that still used the old Emerald art (Kecleon, Wingull, Poochyena, Zigzagoon, Azurill, Skitty, Azumarill, Pikachu and the three Regis) now use the same Pokémon overworld sprites as the rest of the game. Groudon, Kyogre, Rayquaza, Latias/Latios and Deoxys are left for the finale rework.
- Fix: the Nuzlocke challenge had no encounter zones for Hoenn in this build, so Hoenn areas read past the end of its zone table and could overwrite other challenge settings. Hoenn routes, towns with surfing or fishing, caves and underwater areas now each have their own zone (63 new zones). The zone table also ignores areas it doesn't know instead of using another zone's slot.
- Nuzlocke zone storage grew from 16 to 24 bytes, so save files made before this change need to be started fresh.

## Moving to Hoenn straight from the Kanto Hall of Fame
- The first Kanto Hall of Fame now ends with a black-screen conversation between Mom, your partner and you: Hoenn, contests, the Littleroot house, and the question of living together (with the "are you sure?" step and the solo path, as before). The credits follow.
- Pressing CONTINUE after those credits starts the moving truck (the "years pass" text, your pet, and your partner driving) and drops you in Littleroot, ready for the Route 101 rescue. The old Littleroot door prompt is no longer the way in.
- Removed the "come home" call after the eighth Kanto badge and the proposal scene in the New Bark house, since that meant backtracking from Viridian. The partner no longer waits at the New Bark table once Kanto is cleared.
- Fix: the Hoenn arrival setup used to run on the moving truck and skip its intro; it now waits for Littleroot.
- Littleroot arrival lines no longer mention a wedding, and the partner now says they hopped out of the cab to unlock the door.

## Partner, Norman and the rival after the move-in
- Norman's "father of the person you live with" lines (gym challenge, post-battle, rematch, phone call) now only play if your partner moved in. If you answered no, he keeps his cold lines until Giovanni is dealt with.
- The Hoenn rival's "you're dating my ex" taunts on Routes 110 and 119 now require the partner to have moved in. On the solo path the rival instead needles you about being the "just friends" person the ex keeps mentioning.
- The last New Bark chat before the Kanto League gained a short lead-in to the moving-in question.

## Silver at Mt. Moon is optional
- If you fight Silver in Mt. Moon during the Kanto trip, his after-battle speech is now a single beat.
- If you leave Kanto without that fight, he vanishes from the cave. After the Hoenn finale (once you're back in Littleroot) he calls and asks you to meet him at Mt. Moon, where he gives a different, non-battle speech about taking his father away. He then shows up at the Indigo Plateau Pokémon Center like everyone else.
- The call and meeting are ready but wait on the finale script, which still has to set the "Giovanni final done" flag.

## Finale, first slices
- The Archie/Maxie truce now happens right after the Space Center reveal (when you walk back down to the 1F), and they keep the ORBS for now.
- The Seafloor Cavern is now the awakening: Archie (BLUE ORB, as it should be) wakes Kyogre and asks you to prove you can stop a titan; the titan ignores him and answers Giovanni's signal. Maxie arrives with Aqua crew, says the RED ORB is burning and Groudon has risen too, and they send you outside to see the clash.
- The Seafloor Cavern entrance guard talks about the truce.
- After you beat Giovanni, the Orbs are delivered with Archie's and Maxie's messages (for now still after the Space Center fight; the Sootopolis rework will make them hand them over in person).

## One of each legendary
- No duplicate legendaries: Groudon, Kyogre and Rayquaza are now only catchable in Hoenn (Terra Cave, Marine Cave, Sky Pillar). The Seafoam secret cave, Route 19 cave and Embedded Tower copies stay locked, and the Hall of Fame / SS Aqua no longer unlock them.
- Terra Cave and Marine Cave stay empty until Giovanni's final is done (the freed titans return to wait for you).
- Mew, Deoxys, Lugia and Ho-Oh each have several spawn spots (two Faraway Islands, three Birth Islands, three Lugia and three Ho-Oh spots). Once you have caught one in the Pokédex, the other spots show a short "echo" message instead of starting a battle.

## Story legendaries wait for their beat
- Mew (both Faraway Islands) can't be met until Rayquaza has been beaten or caught. Mewtwo (Cerulean Cave) and Deoxys (all three Birth Islands) wait for Giovanni's final; Mewtwo no longer unlocks at the Johto Hall of Fame or on the SS Aqua.
- Regirock, Regice and Registeel are Hoenn-only: the Sinjoh Ruins rooms stay empty. Regigigas wakes in its Sinjoh room only after all three Regis are caught.
- Latias and Latios were left as is: one roams, the other waits at Southern Island, so both are catchable.
- Still to build: Mew handing over the Old Sea Map (until then Faraway Island is only reachable through a Mystery Gift ticket).

## Old Sea Map, Eon Ticket and Aurora Ticket
- After you beat or catch Rayquaza at the Sky Pillar, Mew appears and gives you the Old Sea Map. If your bag is full it keeps hovering until you talk to it again. The sea map now also enables the Faraway Island ship.
- Giovanni's Aurora Ticket now actually enables the Birth Island ship option (it used to give the item but not the ship choice), and handles a full bag.
- After the finale, Steven (in his Mossdeep house) gives you the Eon Ticket for Southern Island (Latias/Latios) and, if you missed it, the Aurora Ticket too.
- Jirachi needs no ticket: touch the white rock at Mt. Moon Square at night.

## Event-item audit
- Eon Ticket from Steven at the Fuchsia Safari Zone and from the Hoenn Hall of Fame now enables the Southern Island ferry (before, the item was given but the ferry option stayed hidden). Steven in Mossdeep only gives a missing Eon Ticket and never duplicates it.
- Wishing Piece: Prof. Cozmo (Fallarbor) gives it after the Hoenn finale. The white rock at Mt. Moon now needs it to wake Jirachi.
- PROF. BIRCH now phones after the Hoenn finale to say PROF. COZMO has something for you. Once you collect the Wishing Piece, his calls go back to the usual Pokédex rating.

## Alola vacationers (the Town Crowds, with story VIPs)
- The four Alola isles (Melemele, Akala, Ula-ula, Poni) now have a crowd like every other town. Instead of route trainers, the people are **gym leaders, Elite Four, champions and professors on holiday** (40 of them, in their own sprites, each with a line and a lead POKéMON beside them).
- They arrive with the story. A **gym leader** shows up once you have beaten them. The **Elite Four and the champion** of a region show up once you clear that league (Johto: Will, Koga, Bruno, Karen, Lance; Kanto: Lorelei, Agatha, Blue; Hoenn: Sidney, Phoebe, Glacia, Drake, Wallace, Steven). **Professors** appear once you have met them (Elm from the start, Oak after the Johto league, Birch once you have a Hoenn badge). Nobody is out until at least one is unlocked. Each person appears once per island.
- Fighters offer a friendly battle like every tourist: their own signature team, scaled to your party, with rebuilt movesets, no money or EXP, no whiteout, and a full heal afterwards. Professors only chat.
- Lines: one personal line each, plus general vacation lines and weather lines (rain, storm, clear, cloudy). Edit in `tools/vip_vacation.py`, then `python3 tools/vip_vacation.py .`.
- **Alola now has roaming weather** like the other regions: warm showers, the odd tropical storm, clouds; no snow or fog. The Town Map's "Sky:" line works for the isles too.
- Crowd spots on the isles were placed with `tools/place_crowds.py` (Alola has no Pokémon Centers to stand beside, so the fighters stand in open ground). Melemele 4 people, Akala 4, Ula-ula 6, Poni 2.
- Headless check on Melemele with the league flags set: Roxanne with Probopass and Phoebe with Dusknoir appear; talking shows the line, offers the battle and the fight starts (Dusknoir Lv 49 against a party averaging Lv 50). The professors, the weather lines and the other three isles were not looked at in play.

## Town Crowds: save-variable collision fixed, Alola is one shared location
- **Bug fix:** the Town Crowds record used eight variables that Emerald's Hoenn scripts also use (the Sky Pillar state, Sootopolis' Wallace state, the Seafloor Cavern grunt, Birch's registration, Petalburg's Scott scene, the SS Tidal, the Pichu gift and the Pacifidlog TM day). Entering any crowd town could overwrite those story values and vice versa. The crowds now use eight variables that nothing else touches (plus flags 861-909 of the Hoenn bank). The Hoenn story variables are untouched again. Old test saves simply start a fresh crowd record.
- **Alola is one place:** the four isles share a single pool. Every isle deals from the same shuffle, so a vacationer is on exactly one isle at a time and can't be fought twice; the "already battled" marks belong to that one person, wherever they stand.
- **Alola refreshes slowly:** it keeps its own counter and changes only every 3 visits to Alola (arriving from anywhere else), after a league clear, or when the story unlocks someone new (battled marks clear then too). Hopping between isles doesn't count, and the other regions' faster refresh no longer touches Alola's battled marks.

## Alola vacationers: a rotating pool of comments
- Every vacationer now talks from a revolving pool instead of a single line: **two lines about their own life** and **one holiday line** each (120 personal lines), plus shared pools for the **holiday** (8), the **islands** (6 shared and 4 for each of Melemele, Akala, Ula-ula and Poni) and the **weather** (5 rain, 4 storm, 5 clear, 4 cloudy).
- Each talk picks a category (own life, holiday, island, weather) and a line, and never repeats the exact line just heard. Weather comes up much more often while it is raining or storming. Island comments follow the isle you are standing on.
- Edit everything in `tools/vip_vacation.py`, then run `python3 tools/vip_vacation.py .`. Every row was checked to fit the text box (36 characters).
- Headless check: the crowd still spawns with the new save layout. The new lines themselves were not seen in play (a PELIPPER news scene interrupted both test runs).

## Alola: refresh every 7 entrances, a smaller shared pool
- Alola's crowd now changes every **7 entrances** into any isle, counting sailing in from the sea and hopping from isle to isle (going in and out of houses does not count). It still also changes after a league clear or when the story unlocks someone new. (This replaces the earlier "every 3 visits from elsewhere".)
- The shared pool is now **8 to 10 people across all four isles** (it was 11 to 15). With fewer people unlocked, the pool is just as many as are unlocked, shared out over the isles at about two or three per isle. Which isle gets the first and spare places changes every refresh, so a tiny early pool does not always land on Melemele.

## Sootopolis clash, part 1: Rayquaza tries and fails
- At the end of the GROUDON vs. KYOGRE clash (whether you watch from the Pokémon Center or arrive by Dive), **RAYQUAZA now dives in** with a thunderclap and a roar. The titans hurl it back, it screams, and it flies off into the clouds. Nobody calms them yet.
- **Steven and Wallace were retargeted** to match: Steven says even RAYQUAZA couldn't stop them; Wallace says it came, was driven off and nobody knows where it went, then asks where a wounded sky dragon would go to recover (the Sky Pillar answer still works).
- Tested in the emulator from the Pokémon Center variant: the cameo plays, the text shows and the player is released. The Dive variant uses the same shared script but was not run.
- Part 2 (Giovanni's stand at Sootopolis replacing the old "Rayquaza ends it" scene) is next. Until then, the old Rayquaza scene after the Sky Pillar still plays.

## Final battle: two-phase double battle with a chosen ally (engine and data; not yet moved to Sootopolis)
- Giovanni's final is now **two double battles** in one script (`data/scripts/final_battle.inc`, `FinalBattle_Run`). Phase 1 is his **Viridian Gym team** scaled up (Persian, Kangaskhan, Honchkrow, Nidoqueen, Ursaluna, Nidoking, Lv 72-74). After a heal and a short beat, phase 2 is his **legendary team** (Rhyperior, Mega Kangaskhan, Deoxys, Mewtwo, Groudon and Kyogre in their normal forms, Lv 76-78; Mega Kangaskhan is the only Mega or Primal). Rhyperior replaces Persian. The old Archer and Ariana rounds are no longer used.
- **Ally menu** before phase 1: Go alone, Your partner (only if you moved in together), Steven, Green, Lance (only after you are Champion), Not yet. Each ally has a new endgame team at Lv 71-72 (May and Brendan by starter, Steven, Lance, Green with Mega Blastoise). Solo is a normal double battle with your own two Pokémon.
- Tested in the emulator: the menu, and the solo path into phase 1 (Persian Lv72 and Kangaskhan Lv72 came out). Not tested: choosing an ally (the test harness could not move the menu cursor), the multi-battle against all six of Giovanni's Pokémon, Mega Kangaskhan, phase 2, and the story after the win.
- For testing, the script is still called from the old Giovanni at Mossdeep Space Center. Moving the scene to Sootopolis is next.

## Sootopolis, part 2: Giovanni's stand
- **New order:** the Sky Pillar awakening no longer ends the crisis. RAYQUAZA flies off, wheels back wounded and settles on the pillar, and you battle or catch it; then MEW appears and gives the Old Sea Map. Returning to SOOTOPOLIS after that starts the stand. (The old "RAYQUAZA calms the titans" scene is no longer used.)
- **The stand:** you arrive on the Gym island. GIOVANNI waits at the Gym door with MEWTWO and DEOXYS at his sides, and GROUDON and KYOGRE rise out of the lake in sight of the scene. Talk to him to start the two-phase battle (ally menu, see above). After the win: SILVER arrives for his father, Giovanni frees the four legends (MEWTWO and DEOXYS go, GROUDON and KYOGRE return to their places), hands over the AURORA TICKET, and GREEN arrives. A voice from the boats calls out: LOOKER of the INTERNATIONAL POLICE (he is mentioned but not shown, there is no sprite for him). Green offers ARCHIE and MAXIE a way to make amends: protect HOENN on the right side of the law. They accept and hand you the BLUE ORB and RED ORB in person. The Hoenn Defenders are that arrangement.
- The old Giovanni at the Mossdeep Space Center no longer appears. `FLAG_GIOVANNI_FINAL_DONE` is now set at the end of the Sootopolis scene.
- Town residents and Steven now comment on Giovanni and the super-ancient POKéMON instead of Rayquaza. "Titans" is gone from all story text; GROUDON and KYOGRE are "super-ancient POKéMON".
- Tested in the emulator: the arrival, the intro, talking to Giovanni, and the whole aftermath with the battle skipped (Silver, the release, the ticket, Green and the Looker voice, both Orbs, the warp out). Not tested: the full run from the Sky Pillar, the Rayquaza fight and catch paths, the Dive variant, and any battle inside the scene.

## MEW is a gift; RAYQUAZA is Lv 75 and can Mega Evolve
- After RAYQUAZA is beaten or caught at the top of the Sky Pillar, a worried **MEW (Lv 70)** drifts down, seems to know what is happening at SOOTOPOLIS, and joins you. There is no option to refuse. If your party is full you are asked "Would you like to add MEW to the team?" and choose who to send to the PC; answering no sends MEW to the PC. This replaces the OLD SEA MAP; FARAWAY ISLAND's MEW no longer appears once you have this one.
- RAYQUAZA is now **Lv 75** (was 70). If you catch it, the game makes sure it knows **DRAGON ASCENT** (its level-up moves would otherwise push it out), so it can Mega Evolve. A wild RAYQUAZA never Mega Evolves in the encounter.
- New special `SendChosenPartyMonToPC` (swap a party Pokémon to the PC) and `EnsureRayquazaKnowsDragonAscent` (checks the party and every box).
- Tested in the emulator with a full party: the prompt, the swap, MEW joining and leaving the sprite. Not tested: the normal not-full path, the PC path, the Rayquaza catch hook, and Mega Evolving in a battle.
- Note: the Hall of Fame still clears `FLAG_CAUGHT_MEW` for the next cycle, so FARAWAY ISLAND's MEW can return on a new cycle while this MEW stays in your team.

## ArceOS, and the Giovanni replay moves to Green
- **"Bill's PC" is now "ArceOS"** everywhere in HNS text (PC menu, transfer messages, Violet and Azalea Pokémon Centers). Behavior is unchanged.
- The random Green phone call that offered the Giovanni replay is gone. The replay will be offered by Green in person on FARAWAY ISLAND; her script (`GreenReplayCall`) no longer locks the player itself, so her island NPC has to `lock`/`release` around it.

## FARAWAY ISLAND ("the Tree House"): the island exists
- **OLD SEA MAP** is a found item again: pick it up in your cabin on the S.S. AQUA on the first trip from Johto to Kanto. It is a key item you use from the bag or a registered button. It only works outdoors in a town or city (not while surfing or diving, and not on the island itself). "Sail there now?" saves where you are and takes you to the island; the harbor sailor brings you back to the exact spot.
- **The island** is a separate copy of Melemele's map (the real Alola is untouched): no wild encounters, no connections, its own name banner. Buildings: a Pokémon Center (it does not set your respawn point), a Mart, the Tree House, Green's house, a cop house, a lodge and a security office. The buildings use the Alola interiors; their people and stock are placeholders for now.
- Tested in the emulator: pickup on the ship, using the map in Oldale, arrival, the sailor (No and Yes), the return, and that the Center, Mart, Tree House and security interiors load. Not tested: walking through every door, the other three interiors in game.
- Still to do: the Tree House professors, Green (and her Giovanni replay), the guard on the shrine-hill stairs, the Mart's stock, roaming Pokémon, Lanette's comment.
- The OLD SEA MAP works in every town and city of Johto, Kanto and Hoenn, including CINNABAR ISLAND (its map is typed as an ocean route, so it is allowed by name). It does not work at the Safari Zone gate or in the Sinjoh areas. Tested in Oldale Town and on Cinnabar.

## The Tree House
- The Tree House interior now holds **PROF. OAK, PROF. ELM, PROF. BIRCH and BILL**, each with an island-specific line (Elm explains the "ELM, OAK, BIRCH... Trees" joke; Bill tells you this is his testing ground for ArceOS; Birch introduces himself). Oak, Birch and Bill have a second line once Giovanni has fallen (`FLAG_GIOVANNI_FINAL_DONE`).
- Tested: the room and all four sprites; talking to Elm. Not tested in game: the other three professors' lines and the after-finale variants.

## Roaming POKéMON on FARAWAY ISLAND
- Each time you arrive, **six POKéMON from your boxes** (not your party, no Eggs) roam the island. Their sprites, shiny colors and genders come from the box; each gets a random spot away from the harbor and the doors. At most **two large ones** (2 m or taller, or 200 kg or heavier) are picked. Fewer than six boxed POKéMON means fewer roamers.
- **Land POKéMON stay on land. Large water POKéMON stay in the water. Small water POKéMON** (Water type) can be on land or in the water and cross at the shoreline. The decorative lamp posts on the island were cut to two to make room for the roamers (a map holds 15 objects).
- **Water POKéMON that are in the water show their surf art instead of their walking sprite**, whatever their size (139 species have surf art; others keep the walking sprite). On land they use the walking sprite again.
- **Talking to one** plays its cry and gives +1 friendship, **up to +2 per POKéMON per visit**; after that it is just content. The counter resets when you arrive.
- MEW: if it is in your party it follows you as usual; if it is boxed it can roam like any other.
- Tiny footprint: 6 x 6 bytes of EWRAM, nothing else. New file `src/faraway_roam.c`.
- Tested in the emulator: spawning from boxes, walking, the land and water rules (Gyarados, Lapras, Wailord, Squirtle, Goldeen, Psyduck, Marill) and the surf art in the water, talking, and the +2 cap. Not tested: a box with very few POKéMON, shinies, and a long idle session.

## FARAWAY ISLAND: GREEN, the staff and the guard
- **GREEN** lives in her house on the island (the second door from the left in the lower row). Until Giovanni falls, she and her team **stay fully in character**: she is the competent head of the island's research team and security, and nobody hints at anything else (no winks, no "ignore the badge"). After the finale she drops the act ("Those lab coats were a costume") and offers the **Giovanni replay** right there (the existing `GreenReplayCall`). `FLAG_FARAWAY_GREEN_MET` tracks her first-visit speech.
- **Staff change clothes.** Before the finale the island staff wear lab coats and play their research jobs straight; after it they become policemen with their real lines. One script (`FarawayIsle_SetStaffGfx`) swaps the sprites when a map loads. People: two in the cop house, one in the lodge, the chief in the security office, and one patrolling outside.
- **The guard** stands beside the stairs up the central shrine hill (the island has no cave). Walking onto the two tiles below the stairs makes him stop you and step you back down. Before the finale: "The lab is running some very delicate experiments." After: "Can't go in there. Our officers are undergoing classified training."
- Tested: Green's intro and her after-finale scene leading into the replay offer, the three staff interiors, and the guard stopping you before the finale. Not tested: the after-finale guard text, the step-back movement, and the replay battle itself from the island.

## FARAWAY ISLE Mart
- The island's Mart sells the **basics** (Poké Ball, Great Ball, Potion, Super Potion, status heals, Repel) until the finale (`FLAG_GIOVANNI_FINAL_DONE`), then adds the **TREE HOUSE specials**: Luxury Ball, Heal Ball, Hyper Potion, Max Potion, Revive, Soothe Bell, Sweet Heart, Big Malasada, Lemonade, Soda Pop, Moomoo Milk, Sun Stone and Moon Stone. No move tutors on the island. Prices are the game's own.
- Tested in the emulator: both stock lists and the buy menu.
- GREEN's replay offer now reads as an in-person conversation (it was worded as a phone call: "Hey, it's me", "I'll call", "Call you again later").

## SCOTT is gone from the Hoenn story
- **Removed every scripted Scott appearance in Hoenn**: the Petalburg talent-scout scene, the Rustboro school teacher, Mauville (after Wally), Route 119 (after the Fly HM), both Slateport scenes (outside the museum and the Battle Tent door), the Verdanturf and Fallarbor tents and Fiery Path, Lilycove motel, Mossdeep, Ever Grande Pokémon Center and the S.S. Tidal invitation. His objects are hidden on every map load (so saves that already passed them are safe), and the Fortree and Battle Frontier phone calls, the PokéNav match-call registration and the ferry's vanilla Frontier destination can no longer trigger.
- **Slateport museum chain**: the museum scene now sets the city state straight to "done" (it used to hand over to Scott's two scenes). Nothing else reads it.
- **Battle Frontier is not affected.** It is still reached from the Vermilion and Olivine ports, and Scott keeps his own role inside it (reception gate, his house). His house used to pay 1-4 Battle Points depending on how often you met him in Hoenn; it now always pays the top reward of 4.
- Left in place but unreachable: the old Scott scripts and texts in those maps.
- Tested in the emulator: the Rustboro school, Mossdeep City and the S.S. Tidal corridor (no Scott, no scene); the Mauville Wally epilogue and the Route 119 rival exit (each ends cleanly and hands control back); Slateport with the old museum-state values 1 and 2 (no scene, no lock); and walking across Petalburg's old trigger line (nothing fires).

## The museum and the stolen submarine
- **Museum (Archie's first appearance):** the real ARCHIE now asks "You're not one of TEAM MAGMA? Nor one of THEM? The ones in black?" and says something is pushing AQUA out of its own places. It keeps the original mistaken-identity joke and ties to the Kanto rumors.
- **The submarine theft is a Rocket disguise.** The plaza announcement and the "ARCHIE" at the harbor are Rocket in AQUA costume; the "ARCHIE" is really PETREL. Nothing says so yet. The clues: real ARCHIE says AQUA lost its places, while the harbor "ARCHIE" invites you to "our HIDEOUT in LILYCOVE" (a trap). In the Lilycove base, PETREL now says the submarine was "the last piece" and that you followed it all the way there to watch it leave (it used to thank AQUA for it). The reveal is not built yet.
- Not tested in the emulator (text-only change, builds clean). The Seafloor Cavern ARCHIE scene is still stock Emerald and needs its own revision.

## Seafloor Cavern: PETREL in ARCHIE's costume
- **Entrance:** walking up from the pool onto the shore triggers the scene. The "ARCHIE" waiting there gloats (the truce is "only for show"), gets a "?", spins, and turns into **PETREL** (same trick as his disguise as GIOVANNI in the Mahogany base). He admits the harbor was him too, says the real ARCHIE is deeper in, and fights you. Afterwards he runs off through the door. It only plays once (`VAR_HAS_TALKED_TO_SEAFLOOR_CAVERN_ENTRANCE_GRUNT`), and the old Aqua guard is gone (the fake ARCHIE takes his place).
- **PETREL's team:** his Johto team grown up: Forretress, Tyranitar, Magcargo and Cloyster at Lv 83, with his Full Restores and his mugshot. It uses the old unused `TRAINER_GRUNT_UNUSED` slot, renamed `TRAINER_PETREL_SEAFLOOR`, so no new trainer or flag space was needed.
- **Room 9:** the real ARCHIE (with his own Aqua crew in the cavern) now says "My crew says someone wore my face at the door. That was not me." The test fight, the Blue Orb scene and MAXIE arriving with his MAGMA members are unchanged.
- Tested in the emulator: the whole entrance scene up to the battle start, and the new Room 9 line. Not tested: winning the fight, PETREL leaving, and replaying the scene after a reload.

## GREEN's arc: big sister, then tracker, then leader
- **Stage 1 (JOHTO and early KANTO):** unchanged in spirit. She is the big sister looking after SILVER. Her Pallet and Lavender chats now plant the first hint: she asks you to tell her about "people in black" at the docks, and says some came through Lavender and bought nothing.
- **Stage 2 (late KANTO):** the three Magnet Train / Snorlax / Blaine trail calls no longer say "ROCKET". GREEN talks about "figures in black" hauling crates out from under the old GAME CORNER in CELADON and buying fuel before the eruption, and says whoever gives their orders took everyone overseas. The PokéNav chat about the Magnet Train now has her reading passenger lists ("some names don't add up").
- **Stage 3 (HOENN, until GIOVANNI falls):** her three Hoenn calls are composed and brief. She has "people of mine" watching, asks you to stay behind them, says she'll explain when able, and in the last call says her team is already moving to find SILVER. She never says what she does. Her Hoenn PokéNav chat asks you to tell her about anyone in black before acting. The "watch for TEAM ROCKET" line is gone, and the prank line in her early PokéNav chat became "Have you eaten? I ask everyone. …Fine. I ask SILVER twice."
- Text only; builds clean. Not tested in the emulator.

## Rival at Lavaridge, and the Defenders mention GREEN's deal
- **Lavaridge (Go-Goggles):** the partner's ex (May or Brendan) is now cool and clipped. They mention "my ex talks about you a lot", say the gift "isn't a favor", and head off to challenge NORMAN "because somebody should win on their own". Same item, same flow, new text only.
- **Route 119 solo path:** already covered by the existing "just friends" line (the solo/declined path has its own text), so nothing new was needed.
- **Defenders after the finale:** ARCHIE says the paperwork came through and his crew's record starts clean; MAXIE says his people now answer to the INTERNATIONAL POLICE; the Oldale, Slateport and Mauville defenders mention GREEN checking their paperwork. Text only; builds clean; not tested in the emulator.

## The Hoenn rival: "one summer" tone, and no story at SILPH CO.
- **SILPH CO.** has no story hook any more: GREEN's first trail call now says figures in black were loading crates onto a truck in SAFFRON (no reference to the SILPH CO. offices).
- **The rival (May/Brendan) is light, not bitter.** The relationship with the partner was "one summer", they are fine, and the rival is a teasing, competitive friend-to-be. Reworded: Route 103 (first meeting and the lab walk-off), Route 110 and Route 119 (partner, friend/solo and default variants), Lavaridge (gift), the Weather Institute call, the post-finale call, the Lilycove defeat line, and the Littleroot fight (partner and declined variants). The grudge lines on the solo path are now a gentle "be kind to them".
- Text only; builds clean; not tested in the emulator.

## ETHAN/LYRA in person on the Kanto trail; the crates are from CELADON
- **Celadon, not Saffron:** GREEN's first trail call now says figures in black were hauling crates out from under the old GAME CORNER (Rocket's old base) after she rode the Magnet Train to SAFFRON and walked to CELADON. SILPH CO. is not mentioned.
- **Magnet Train scene:** once the train is fixed, the other hero (ETHAN for a female player, LYRA for a male player) stands in the SAFFRON station hall for one short chat (thanks for fixing it; GREEN told them about the crates; they're riding the line end to end). They leave after the chat.
- **Snorlax scene:** after the SNORLAX is woken (and after GREEN's first call), the other hero waits on the Vermilion road by the Snorlax's old spot and gives the harbormaster clue (the ship that left at night) in person. This replaces the old PokéGear call 2 (the call no longer fires; the scene sets the same flag, so call 3 still follows).
- Three new flags (1019-1021, see `flags_hns.h`); two Hoenn flag slots are left (1022, 1023).
- Tested in the emulator: the Vermilion scene (position, full dialogue). Not tested: the Saffron station scene (the map does not render in my test harness; I checked the tile collision instead, and the hero stands in the open hall at (138,22)).

## ETHAN/LYRA in Hoenn, and a personality pass
- **Lanette's lab (ROUTE 114):** after the Giovanni finale the other hero works there, cataloguing the Starter Zone starters with LANETTE. First chat gives 2 PP MAX (one time); later chats have a short in-character line. ETHAN is stubbornly "there for the PC system" and quietly smitten with LANETTE; LYRA admires your courage at Sootopolis and reads LANETTE's handwriting. Uses a temp flag to hide and one new flag (1022) for the gift; one Hoenn flag slot (1023) is left.
- **5th PokéGear friend contact:** ETHAN/LYRA now call after the finale, alongside Silver, Green, Wally and the partner (same 3000-step cooldown; lines 2 and 3 need tier 2 and tier 3 clears). It uses `VAR_FRIEND_CALL_HERO` (the old unused `0x40FF`), and the friend-call rotation now cycles through 5 contacts.
- **Personalities, from the manga characters:**
  - ETHAN (Gold): stubborn (every loss is "a fluke" or "a draw in my head"), hungry all the time (sandwich jokes), and easily distracted by pretty faces (ERIKA's gym "for the flowers", LANETTE).
  - LYRA (Crystal): a serious catcher (kicks Poké Balls, "a steady throw beats a fast one") who admires bravery; her battle-win lines now praise courage.
  - GREEN (Blue): a little more teasing (you "look good on TV", "I'll cook, try not to look so nervous", "you're pretty handy") on top of the prank and big-sister lines.
  - **BRENDAN: blunt, wild and outdoorsy** ("I slept in a tree last night", climbs cliffs, camps in the tall grass, "coming at you from a tree"). **MAY: neat and vain about style** ("Beautiful!", neat handwriting, wrapped gifts, scuffed boots, the Contest Hall polish). The voice follows the NAME, not the role, so it stays the same whether that character is the partner or the rival (the name flips with the player's gender).
- Tested in the emulator: the Lanette's-lab scene (placement, dialogue). Not tested: the 5-contact friend-call rotation, the new calls, the other personality lines (text only; build is clean).

## The partner's voice follows the name too
- Six short name-aware asides in the partner's Johto scenes, through one helper (`PartnerVoice_Aside`): the Olivine meeting, the Cianwood rest, Mahogany, the Blackthorn present, the first chat at the New Bark house, and the "yes" to moving in. MAY (partner for a male player) is neat and stylish ("I wrapped it myself. Ribbon, tissue paper, the works", "I've already planned the curtains"); BRENDAN (partner for a female player) is blunt and outdoorsy ("I wrapped it in a leaf", "I slept on the ferry deck", "I've already picked the best tree in the yard"). The main scene texts are unchanged.
- Tested in the emulator: the helper itself (one aside). Not tested: the six scenes in sequence.

## Maturity pass and the partner's Hoenn-side voice
- **Adult tone:** the characters are adults by Hoenn, so the kid-like bits are gone. BRENDAN "camped on a ridge" (not slept in a tree), "spent a week on the cliffs" (not "from a tree"), "out on the route since dawn", the partner Brendan wraps gifts in oilcloth and wants a fire pit (not a leaf and a tree).
- **Partner, Hoenn side, by name:** the three post-finale partner calls each get a name-specific closing line (MAY: lamp on your side, ironed Dad's shirts, rewatching the broadcast; BRENDAN: hammock on the roof, camped up the ridge with Dad, "meet me on the ridge trail"). The Sootopolis "I'm here" ally line is also split (MAY: "my hair is a disaster and I do not care"; BRENDAN: "I ran the whole ridge road").
- Tested in the emulator: the partner call (May path) and the new Ethan/Lyra call (Lyra path). Not tested: the Brendan path, the ally line.

## Faraway finishing touches, and a text-width pass
- **GREEN's harbor greeting:** the first time you step onto FARAWAY ISLAND, GREEN speaks over the harbor speakers. Before the finale it is a polite, in-character welcome; after it she is relaxed and teasing, and points you to her house for the replay. It plays once (`FLAG_FARAWAY_GREETED`, the last free Hoenn flag slot, 1023).
- **LANETTE on the island:** she stands next to the PC in the island Pokémon Center, sorting boxes, and explains that the roaming Pokémon are borrowed from your boxes (six at a time, never your party). After the finale she mentions that her two assistants mind the lab in HOENN.
- **The island's MEW stays away once the Sky Pillar MEW is yours.** The Hall of Fame used to reset the flag that hid it, so a new cycle could bring a second MEW. Both island maps now re-hide it whenever `FLAG_MEW_GIFT_RECEIVED` is set.
- **Text-width pass:** about 40 of the lines written this session were too wide for the text box (PokéGear call boxes are narrower than normal boxes and clipped them). They were re-wrapped by measuring real font widths.
- **Tested in the emulator:** the harbor greeting (before-finale text), LANETTE's position and both of her texts, the MEW block (the island MEW stays hidden), BRENDAN's partner call, the partner asides for a female player, the ally-join line for both names, and the start of the Giovanni battle. The call order was checked by simulation (15 calls, every contact, in order). **Not tested:** the after-finale greeting, phase 2, Mega Kangaskhan, the Rayquaza catch hook, the Petrel fight.

## Rayquaza is a hard prerequisite for Giovanni's stand
- The stand at SOOTOPOLIS only starts when `VAR_SKY_PILLAR_STATE` reaches 3, and that only happens at the top of the Sky Pillar after RAYQUAZA has been beaten or caught (running away leaves it unset, so you can try again). The old city scenes that also set 3 are never called.
- New safety net in `StartStand`: if `FLAG_DEFEATED_RAYQUAZA` is not set, the stand does not start and the state falls back to 2.
- Tested in the emulator: stand trigger with the flag unset (nothing happens) and set (stand text plays); Giovanni's phase 2 with a Mega Ring (Kangaskhan Mega Evolves: "KANGASKHANITE is reacting to GIOVANNI's Mega Ring!"; without the ring opposing trainers never Mega Evolve, by design); the Rayquaza Dragon Ascent hook (a Rayquaza without it gets it); the Petrel scene (dialogue and the submarine leaving); the after-finale harbor greeting.

## Audit clean-up (text only)
- The last "titans" in the old, unreachable Space Center finale script (`partner_hoenn.inc`) now say "super-ancient POKéMON". The KANTO scout in SAFFRON no longer says her team is "checking out SILPH CO."
- Earlier "still to do" notes in this file are out of date: the Mew/Old Sea Map hand-over, the Sootopolis stand, the Tree House people, Green's replay and Lanette's island comment are all built.

## Finale levels raised; the old Space Center finale is removed
- **Giovanni's stand is now tuned to the badge count you have when it happens** (about 22 badges): phase 1 is Lv 80-82 (was 72-74) and phase 2 is Lv 84-88 (was 76-78), so the final boss is no longer weaker than PETREL (Lv 83) or the gym leaders around it. Green's replay still scales to your own levels.
- **Allies:** May, Brendan, Green and Steven are now Lv 80-82 (were 70-72), and Lance Lv 77-84 (was 65-72).
- **The old Giovanni final at the Mossdeep Space Center is deleted** (about 150 lines of script and text in `partner_hoenn.inc`, plus its call in the Space Center map). The Space Center reveal cutscene stays; afterwards Giovanni leaves and the Sootopolis stand is the only finale. The Aurora Ticket script is kept because the stand uses it.
- Tested: phase 2 in the emulator shows Rhyperior and Kangaskhan at Lv 84; everything builds.

## Route 101: a fixed Tyrantrum, and a Lv 20 gift
- **Birch's Tyrantrum is a static encounter at Lv 42.** It used to take its level from the player level cap, which would have been Lv 100 with the Level Cap challenge off. It stands in for the original Poochyena chase, so it no longer scales with you. Still cannot be caught during the chase (`FLAG_NO_WILD_CATCHING`).
- **Birch's thank-you gift is Lv 20** (was Lv 5). At that level all three lines are still the first stage (Gible, Goomy, Deino).
- Tested in the emulator: the Tyrantrum battle shows Lv 42. Not run: picking the gift in game (one-line level change).

## Route 101: the Tyrantrum can be caught
- The "no wild catching" flag around Birch's Tyrantrum fight is gone, so you can catch it. If you do, Birch reacts ("You… caught it?!") and then thanks you; if you beat it or it is knocked out without a catch, the FOSSIL PARK truck hauls it away, as before. Both paths end in the same thank-you scene.
- Tested in the emulator: the "caught" reaction lines play. Not tested: actually catching it in a battle (the test setup can't throw balls).

## Route 101: "life finds a way"
- Birch now says "I guess life… uh… finds a way." after the Tyrantrum, on both endings (caught or hauled away by the truck). The "FOSSIL PARK" is only a joke in those lines: there is no such place on the map.
- Tested in the emulator: catching the Tyrantrum with a Master Ball (R shortcut works), "Gotcha! TYRANTRUM was caught!", the nickname prompt and Birch's caught reaction, then the new line on the caught path. The hauled-away ending shares the same wording and was checked for text width only.
