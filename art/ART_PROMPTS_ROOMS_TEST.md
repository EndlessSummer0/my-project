# Painted rooms: a small test first (2 zones, 6 pictures)

Right now the exploration rooms are drawn by code (`src/room_decor.hpp`), so they look clean but not painted.
Before you spend time on all 9 zones, make **two zones** and let me put them in the game. If they look good next
to the heroes, you do the other 7 with the same prompts (they are in `art/ART_PROMPTS_8.md`, section 3).

**Zones for the test:** Mossy Cellar (the first one every player sees) and Golem Forge (very different colours,
so we learn whether the style holds up).

## How to work with ChatGPT
1. Start a NEW chat per zone. Attach `docs/room_shots/` pictures of the room (the code-drawn version) and one hero
   picture from the game as a **size and style reference**: the hero is about 40 game units tall, one tile is 40,
   so a hero is about one tile high.
2. Paste the three prompts of the zone one at a time (A tiles, B doors and wall pieces, C furniture and marks).
   Say "same style and colours as the previous picture" for B and C so the three sheets match.
3. Send each sheet as a PNG with transparent background. If it comes back with a solid background, ask again:
   "same picture on a transparent background, nothing else changes".

## Common block (already inside each prompt; paste it again if a result drifts)
```
Pixel-art style, dark outlines, soft top-left lighting, same colour mood as the zone. Pieces are
separate cut-outs with equal spacing on a transparent background, in a neat grid, no text, no
labels, no frames, no ground shadow outside the piece. Tiles must be exactly square, seamless
(left edge matches right edge, top matches bottom), and flat (no perspective), 120 x 120 px each.
```

### Zone: Mossy Cellar (zone 0 (Cellar))

Mood: damp stone cellar: dark green-grey flagstones, moss in the cracks, old wooden planks and barrels, water stains, mushrooms.

**Prompt A: floor and wall tiles** (save as `cellar_tiles.png`)

```
Draw a top-down tile sheet for the zone "Mossy Cellar" of a dark fantasy dungeon game: damp stone cellar: dark green-grey flagstones, moss in the cracks, old wooden planks and barrels, water stains, mushrooms. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: rough grey-green flagstones with moss in the joints, one with a rusty drain grate, one with puddle stains; wall: mossy brick with damp streaks, one with a wooden support beam, a corner piece with roots. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `cellar_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Mossy Cellar": damp stone cellar: dark green-grey flagstones, moss in the cracks, old wooden planks and barrels, water stains, mushrooms. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: heavy oak door with iron bands and a mossy frame (closed), the same door swung open showing darkness (open), a wooden gate with a rusty latch (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: a hanging rope lantern, a wooden shelf with jars, a barrel stack, a cracked wall with a vine. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `cellar_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Mossy Cellar" of a dark fantasy dungeon game: damp stone cellar: dark green-grey flagstones, moss in the cracks, old wooden planks and barrels, water stains, mushrooms. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a stall made of barrels and planks with a striped awning; campfire: low log benches, two bedrolls, a small cooking pot; treasure: a wooden dais with a mossy stone arch; boss: a rusted iron portcullis arch; altar floor ring in purple chalk; elite: two cracked wooden pillars; mystery: a toppled statue and mushroom ring; marks: moss patches, loose planks, a broken crate, puddles. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

### Zone: Golem Forge (zone 5 (Forge))

Mood: grey-brown forge: metal plates, molten channels, anvils, scrap, soot, orange glow.

**Prompt A: floor and wall tiles** (save as `forge_tiles.png`)

```
Draw a top-down tile sheet for the zone "Golem Forge" of a dark fantasy dungeon game: grey-brown forge: metal plates, molten channels, anvils, scrap, soot, orange glow. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: riveted iron floor plates, stone floor with soot and sparks marks, a grated plate with orange glow beneath; wall: dark brick with metal straps, brick with a pipe, a corner with a chimney base. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `forge_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Golem Forge": grey-brown forge: metal plates, molten channels, anvils, scrap, soot, orange glow. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: a heavy iron gear-door with rivets (closed), the same door open with furnace light (open), a steel gate with a pipe lever (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: hanging tongs and hammers, a gear wheel, a bellows, a water barrel with a ladle. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `forge_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Golem Forge" of a dark fantasy dungeon game: grey-brown forge: metal plates, molten channels, anvils, scrap, soot, orange glow. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: an iron counter with tools and ingots; campfire: anvil-stump benches, bedrolls, a forge-fire pit, the smith's corner with coal and a bucket; treasure: a steel chest dais with chain posts; boss: a giant furnace-mouth arch with gears; altar: an orange rune ring on iron; elite: pillars made of stacked gears; mystery: a pile of scrap with a glowing core; marks: scrap, sparks, oil stains, slag. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

## What I need back
Six PNG files: `cellar_tiles.png`, `cellar_doors.png`, `cellar_props.png`, `forge_tiles.png`, `forge_doors.png`,
`forge_props.png`. I will check, per sheet: cell sizes (120 x 120 tiles, 120 x 240 doors, 192 x 192 props), seamless
floor tiles (left/right and top/bottom edges), transparency, that nothing touches the cell border, and that the
pieces look the same size as the heroes. Nothing is embedded until you approve how the test looks in the game.

## What I do with them (so you know the plan)
- Build the room picture from the tiles (floor and wall), place doors, wall pieces and the furniture of each room
  type (merchant, campfire, treasure, boss, altar, elite, mystery) from the sheets, still **one picture per room
  made once**, so the frame rate does not change.
- Load a zone's sheets only while that zone is on screen and free them after, so memory does not grow.
- Keep the code-drawn rooms as the fallback for zones without painted sheets.
