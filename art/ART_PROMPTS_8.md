# Art prompts, part 8: portraits, skins, painted rooms, monster in-betweens

Prompts for ChatGPT. Same rules as the earlier prompt files:

- PNG, **transparent background** (except the portrait backdrops, which say so), **no text**, **no frames**, no ground shadow.
- Pixel-art style of the game: dark outlines, readable at small size, the same look as the existing pictures.
- Upload the reference picture(s) named in each prompt (they are in `art/game/`), so ChatGPT keeps the same faces and colours.
- Send each finished picture in a **new message** (pictures sent in the middle of my turn are not saved).
- One item at a time works best. Ask ChatGPT to keep the same size and the same cell grid in every sheet.

---

## 1. Hero portraits (12 heroes, 12 awakened versions)

Used on the hero select cards, the character sheet, Game Over / Victory and the Records pages.
A bust: head and shoulders, a little of the weapon or hood. Facing slightly to the right.

Size: ask for **512 x 512**, transparent background, the figure cut out cleanly (the game adds its own frame).

```
Use the attached pixel-art hero as the reference. Draw a PORTRAIT of the SAME hero: head and shoulders
only (bust), a little larger than life, facing slightly to the right, looking forward with the hero's
personality. Keep exactly the same face, hair, colours and costume as the reference, but with more
detail than the small sprite (richer shading, visible eyes, fabric and metal texture). Pixel-art style
with dark outlines, 512 x 512, transparent background, no text, no frame, no ground, no extra characters.
Hero:
```

Add one line after "Hero:" (upload the hero's `hero_<name>_idle.png`):

| Hero | File name to save | Line to add |
|---|---|---|
| Swordsman | `portrait_swordsman.png` | Young swordsman, spiky brown hair, blue scarf, silver plate shoulder and the edge of the star shield; confident, friendly look. |
| Archer | `portrait_archer.png` | Green hood and scarf, blond hair, bow limb and quiver straps visible; alert, a little cheeky look. |
| Berserker | `portrait_berserker.png` | Horned helmet, thick red beard, fur collar, the top of the axe head behind the shoulder; fierce grin. |
| Mage | `portrait_mage.png` | Big purple witch hat with a red gem, long lilac hair, the glowing staff crystal near the cheek; curious, bright eyes. |
| Rogue | `portrait_rogue.png` | Dark hood, teal scarf pulled over the mouth, silver hair, daggers crossed at the shoulders; sharp, narrowed eyes. |
| Paladin | `portrait_paladin.png` | Winged golden helmet, long blond hair, sun shield edge, red cape; calm, noble look. |
| Samurai | `portrait_samurai.png` | Red lacquered kabuto with a golden crescent crest, shoulder plates, katana hilt; stern, focused look. |
| Lancer | `portrait_lancer.png` | Steel helmet with a teal plume, spear tip beside the head; serious, disciplined look. |
| Spellblade | `portrait_spellblade.png` | Dark blue starry hood, long dark hair, a glowing runic blade edge by the face; cool, determined look. |
| Martial Artist | `portrait_martial_artist.png` | Hair in a bun, green headband ribbon, bandaged fists raised at the bottom; calm, focused look. |
| Necromancer | `portrait_necromancer.png` | Pale swept hair, worn brown coat with a skull clasp, a bone staff tip; cold, tired look. |
| Runesmith | `portrait_runesmith.png` | Thick copper braids, leather and iron shoulder, the runed hammer head at the side; stubborn, proud look. |

Awakened portraits (`portrait_<name>_awake.png`): upload BOTH the normal portrait and
`hero_<name>_awake_idle.png`, then use:

```
Use the first picture (the portrait) and the second picture (the awakened full-body sprite) as references.
Draw the SAME portrait, but in the hero's awakened form from the second picture: same face and pose,
upgraded gold-trimmed armour and clothes, small glowing runes, brighter eyes, a soft golden-white aura
behind the shoulders. 512 x 512, transparent background, no text, no frame, no ground.
```

---

## 2. Skins (cosmetic only, no stat changes)

A skin is a full replacement of one hero's pictures. A hero needs these pictures per skin
(the same names as the normal ones, with a skin suffix): idle, attack, skill, hurt, focus, guard,
defeated (7 battle poses) and the walking frames. So the work is big: start with **one hero and
one skin** as a test, then go on.

Gender note: the user's plan is maid skins for the female heroes and butler skins for the male
heroes. As drawn in the game today: female = Mage, Paladin, Spellblade, Martial Artist, Runesmith;
male = Swordsman, Archer, Berserker, Samurai, Lancer, Necromancer; Rogue is hooded and masked
(you choose). Tell me if any of these are wrong.

### 2a. One skin, one hero: the 7 battle poses

Upload the hero's seven normal pictures (`hero_<name>_idle.png`, `_attack`, `_skill`, `_hurt`,
`_focus`, `_guard`, `_defeated`) as references, in that order.

```
Use the attached pixel-art hero pictures as references (7 poses of the same hero: idle, attack,
skill, hurt, focus, guard, defeated). Redraw ALL 7 poses of the SAME hero wearing the costume
described below. Keep the same face, hair, body size, pose, weapon position and feet height in each
picture, so the new pictures can replace the old ones one by one. Costume only changes clothes and
small accessories; keep the weapon recognisable (restyled to match the costume if needed).
Output one sprite sheet: 7 poses in a single row, each in its own equal square cell, facing RIGHT,
transparent background, no text, no frames, no ground shadow, same pixel-art style.
Costume:
```

### 2b. Walking frames for a skin

Upload the hero's `step_` / walk pictures plus the new skin idle.

```
Use the first picture (the skin idle) and the other pictures (the walking frames of the normal
outfit). Draw 6 walking frames of the hero in the skin outfit, in the same order and size, facing
RIGHT, in a single row of equal square cells, transparent background, no text, no frames.
```

### 2c. Costume lines (add after "Costume:")

**Maid (female heroes):** classic black-and-white maid dress with a frilly apron and headband,
white stockings, practical boots; the hero's own hair and colours as trim.
**Butler (male heroes):** black tailcoat, white shirt and gloves, waistcoat, bow tie or cravat,
a pocket watch chain; the hero's own colours as trim.
**Swimsuit (all):** tasteful summer swimwear in the hero's main colour (swim trunks and open
shirt, or a one-piece with a wrap), flip-flops, a small float or sunglasses; weapon swapped for a
playful version if it fits (a beach-ball staff, a pool noodle spear). Keep it family-friendly.

Per hero, extra detail to add to the costume line:

| Hero | Maid / Butler | Swimsuit |
|---|---|---|
| Swordsman | Butler, blue tie, the sword becomes a thin silver cane-sword | Blue trunks, open white shirt, shield as a round float |
| Archer | Butler, green waistcoat, bow with a ribbon | Green shorts, straw hat, bow made of a fishing rod |
| Berserker | Butler, too-small tailcoat bursting at the seams, axe wrapped in a napkin | Red trunks with flames, snorkel on the helmet |
| Mage | Maid, purple dress, witch hat kept with a frilly ribbon | Purple one-piece with a star wrap, hat and a floating crystal |
| Rogue | Butler or maid (your choice), teal scarf kept, daggers as cutlery | Dark swimsuit with a teal scarf, water-pistol daggers |
| Paladin | Maid, white-and-gold dress, winged headband | White-and-gold swimsuit with a wing wrap, sun shield as a beach umbrella |
| Samurai | Butler, red-and-black tailcoat with a crest | Red fundoshi-style trunks with a happi coat, katana as a wooden sword |
| Lancer | Butler, teal tie, spear as a tidy broom handle | Teal trunks, spear as a diving pole |
| Spellblade | Maid, dark blue dress with star apron, rune blade as a letter opener | Dark blue one-piece with a starry sarong |
| Martial Artist | Maid, green dress with bun kept, bandaged fists in white gloves | Green wrap swimsuit, bandaged hands, a foam float |
| Necromancer | Butler, grey-brown tailcoat, skull cufflinks, bone cane | Brown trunks with a skeleton-print shirt, a bone shovel |
| Runesmith | Maid, copper dress with a leather apron, hammer as a rolling pin | Copper swimsuit with a leather apron, hammer as a mallet |

### 2d. More skin ideas

- **School uniform:** blazer, tie, bag; weapons as club gear.
- **Festival yukata:** summer kimono, paper fan, lantern.
- **Pirate:** coat, bandana, eyepatch.
- **Holiday:** winter scarf and snow jacket, Santa hat; Halloween costume (witch, vampire, ghost sheet).
- **Formal ball:** gown or dress suit with a mask.
- **Cafe staff:** waiter or waitress apron and tray.
- **Armour variants:** gold, shadow, ice or lava recolours of the hero's own armour (easier to draw).
- **Chibi:** big head, tiny body version.
- **Animal ears and tail:** cat, fox or wolf accessories.

### 2e. Monster skins

Same idea, but themed to the monster (upload `mon_<kind>` and its 4 pose pictures):

```
Use the attached monster pictures as references (idle, attack, special, hurt, defeated). Redraw ALL
of them with the monster dressed in the costume below: same body, size, pose and feet height, same
facing (action poses face LEFT, the idle faces RIGHT), transparent background, no text, no frames.
One sprite sheet, equal square cells in one row, in the order given.
Costume:
```

Ideas: Slime wearing a tiny maid headband or a chef hat; Bat in a bow tie; Skeleton as a butler
with a monocle and a tray; Lizard in a swimsuit with a float ring; Shaman as a festival
performer; Wraith in a ghost sheet with a party hat; Ogre as a cook with a giant ladle; Golem
with a flower pot and a scarf; Mimic as a gift box; Dragon wearing a scarf and holiday lights.

---

## 3. Painted exploration rooms (one set per zone, each unique)

Today the rooms are drawn in code (`src/room_decor.hpp`). These prompts paint real pictures.

The game's room is 20 x 9 tiles of 40 game units. Ask for pictures at **3x** the game size
(120 px per tile) so they stay sharp. The player sees the room from straight above, with a slight
front view for objects. Every sheet is **transparent background, no text, no frames**.

For every zone there are **3 prompts**:

- **A: floor and wall tiles.** 3 floor tile variants that repeat without visible seams, plus
  2 wall brick tiles and a wall corner.
- **B: doors and wall decoration.** Door closed, open and exit (the green arrow door is drawn by
  the game on top), plus 4 wall decorations.
- **C: furniture and marks.** The pieces for the room types (merchant, campfire, treasure,
  boss, altar, elite, mystery) and ground marks, all unique to that zone.

Common instructions to add to every prompt (copy this block under each prompt):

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

### Zone: Bone Catacombs (zone 1 (Catacombs))

Mood: dusty burial tunnels: warm grey stone, skulls in niches, bone piles, cobwebs, candle stubs.

**Prompt A: floor and wall tiles** (save as `catacombs_tiles.png`)

```
Draw a top-down tile sheet for the zone "Bone Catacombs" of a dark fantasy dungeon game: dusty burial tunnels: warm grey stone, skulls in niches, bone piles, cobwebs, candle stubs. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: worn grey-beige stone slabs with scattered finger bones, one with a carved cross, one with dust and cracks; wall: stone blocks with a row of small skull niches, a plain block wall, a corner with a cobweb. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `catacombs_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Bone Catacombs": dusty burial tunnels: warm grey stone, skulls in niches, bone piles, cobwebs, candle stubs. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: arched stone door with a skull keystone (closed), the same door open into a dark tunnel (open), an iron-barred gate (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: an empty burial niche with a skull, a niche with a candle, a stack of bones in an alcove, a stone plaque with scratched tallies. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `catacombs_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Bone Catacombs" of a dark fantasy dungeon game: dusty burial tunnels: warm grey stone, skulls in niches, bone piles, cobwebs, candle stubs. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a skeleton-bone market table with a cloth and lantern; campfire: a bone-ring fire pit, stone benches, bedrolls; treasure: a stone sarcophagus lid dais; boss: a huge arched crypt gate; altar: bone-dust ritual ring; elite: broken marble columns; mystery: a stack of coffins and a glowing symbol; marks: bone piles, skulls, cobwebs, candle wax. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

### Zone: Swamp Den (zone 2 (Swamp))

Mood: wet green-teal swamp: water, reeds, roots, fireflies, rotten wood.

**Prompt A: floor and wall tiles** (save as `swamp_tiles.png`)

```
Draw a top-down tile sheet for the zone "Swamp Den" of a dark fantasy dungeon game: wet green-teal swamp: water, reeds, roots, fireflies, rotten wood. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: dark wet earth stone with shallow water patches and reeds, muddy cobbles with roots, mossy flat stones; wall: wet green brick with hanging vines, brick with fungus, a corner wrapped in roots. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `swamp_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Swamp Den": wet green-teal swamp: water, reeds, roots, fireflies, rotten wood. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: a rotten plank door with root-covered frame (closed), the same door open onto green mist (open), a rope-and-log gate (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: hanging dried herbs, a lantern with fireflies, a fish skeleton on a hook, a mushroom cluster. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `swamp_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Swamp Den" of a dark fantasy dungeon game: wet green-teal swamp: water, reeds, roots, fireflies, rotten wood. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a hut-stall on stilts with hanging herbs; campfire: mossy log benches, hammocks as bedrolls, a fire in an iron pot; treasure: a root-wrapped stone alcove; boss: a giant tree-root arch; altar: green glowing ritual circle in mud; elite: two broken tree trunks; mystery: a ring of stones in water with a spiral; marks: puddles, reeds, roots, lily pads, frogs. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

### Zone: Haunted Crypt (zone 3 (Crypt))

Mood: cold blue crypt: dark blue-grey marble, tombs, candles with pale light, mist.

**Prompt A: floor and wall tiles** (save as `crypt_tiles.png`)

```
Draw a top-down tile sheet for the zone "Haunted Crypt" of a dark fantasy dungeon game: cold blue crypt: dark blue-grey marble, tombs, candles with pale light, mist. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: dark blue-grey marble slabs with thin cracks, one with an engraved cross, one with a faint rune circle; wall: blue-grey stone blocks with carved arches, a plain block wall, a corner with a pillar base. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `crypt_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Haunted Crypt": cold blue crypt: dark blue-grey marble, tombs, candles with pale light, mist. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: stone crypt door with a carved angel (closed), the same door open with pale light (open), a silver-barred gate (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: a tall candle stand with blue flame, a stone coffin standing in an alcove, a tattered banner, a hanging chain. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `crypt_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Haunted Crypt" of a dark fantasy dungeon game: cold blue crypt: dark blue-grey marble, tombs, candles with pale light, mist. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a stone altar-table with candles and a black cloth; campfire: marble benches, a brazier with blue-white coals, bedrolls; treasure: a tomb-lid dais with an arch of bones; boss: a grand double crypt gate with statues; altar: a pale-blue rune ring; elite: broken statue columns; mystery: a stack of coffins and a ghostly lantern; marks: tombstones, candles, mist, cracks, fallen petals. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

### Zone: Ogre Hall (zone 4 (Ogre Hall))

Mood: warm brown timber feast hall: huge beams, red rugs, barrels, hay, gold trim, big and crude furniture.

**Prompt A: floor and wall tiles** (save as `hall_tiles.png`)

```
Draw a top-down tile sheet for the zone "Ogre Hall" of a dark fantasy dungeon game: warm brown timber feast hall: huge beams, red rugs, barrels, hay, gold trim, big and crude furniture. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: large wooden floorboards with nails and gaps, flagstones with straw, a floor with a worn red carpet edge; wall: stacked timber logs, brick with a beam, a corner post with iron bands. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `hall_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Ogre Hall": warm brown timber feast hall: huge beams, red rugs, barrels, hay, gold trim, big and crude furniture. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: huge double wooden doors with iron studs (closed), the same doors open to firelight (open), a log gate with a heavy bar (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: a boar head trophy, crossed giant clubs, a hanging iron cauldron, a tattered war banner. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `hall_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Ogre Hall" of a dark fantasy dungeon game: warm brown timber feast hall: huge beams, red rugs, barrels, hay, gold trim, big and crude furniture. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a long feast table with piles of goods and a lantern; campfire: oversized log benches, hay beds, a stew pot over coals; treasure: a gilded chest dais with two bone-tusk posts; boss: a giant throne-like timber arch with skulls; altar: red-chalk ritual ring on boards; elite: thick carved pillars with chains; mystery: a barrel pyramid with a glowing symbol; marks: hay, bones, spilled mugs, a fallen beam end. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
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

### Zone: Dragon's Lair (zone 6 (Lair))

Mood: burnt orange rock cave: gold hoard, charred bones, scorch marks, lava glow.

**Prompt A: floor and wall tiles** (save as `lair_tiles.png`)

```
Draw a top-down tile sheet for the zone "Dragon's Lair" of a dark fantasy dungeon game: burnt orange rock cave: gold hoard, charred bones, scorch marks, lava glow. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: scorched orange-brown rock slabs with soot, cracked stone with gold flecks, rock with a glowing ember crack; wall: rough cave wall with scorch marks, wall with embedded gold coins, a corner of dragon-rib bones. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `lair_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Dragon's Lair": burnt orange rock cave: gold hoard, charred bones, scorch marks, lava glow. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: a huge rough rock gate with claw marks (closed), the same gate open with red light (open), a stone gate with a giant bone latch (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: a giant dragon skull, a scorched shield, a heap of coins in an alcove, a giant claw scratch. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `lair_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Dragon's Lair" of a dark fantasy dungeon game: burnt orange rock cave: gold hoard, charred bones, scorch marks, lava glow. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a gold-coin pile with a tiny stall and a lantern; campfire: charred boulders as benches, bedrolls of scales, a fire pit; treasure: a pile of gold coins with a jewelled chest; boss: a huge cave mouth ringed with fangs; altar: a glowing orange rune ring on burnt rock; elite: charred pillars of stacked bones; mystery: a half-melted statue; marks: coins, charred bones, scorch, ember cracks. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

### Zone: Hellgate (zone 7 (Hell))

Mood: red-black hell: cracked black stone, lava veins, chains, spikes, glowing runes, embers.

**Prompt A: floor and wall tiles** (save as `hell_tiles.png`)

```
Draw a top-down tile sheet for the zone "Hellgate" of a dark fantasy dungeon game: red-black hell: cracked black stone, lava veins, chains, spikes, glowing runes, embers. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: black stone slabs with glowing lava cracks, obsidian with a red rune, a spiked plate; wall: dark red-black brick with lava veins, brick with chains, a corner with a horned pillar. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `hell_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Hellgate": red-black hell: cracked black stone, lava veins, chains, spikes, glowing runes, embers. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: a gate of black iron with horned skulls (closed), the same gate open to red fire (open), a spiked portcullis (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: hanging chains with hooks, a demon face relief, a glowing rune plaque, a pair of horns on a spike. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `hell_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Hellgate" of a dark fantasy dungeon game: red-black hell: cracked black stone, lava veins, chains, spikes, glowing runes, embers. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a black-iron stall with a red awning and hanging chains; campfire: obsidian benches, bedrolls of dark cloth, a hellfire brazier; treasure: a black altar-dais with spikes around; boss: a giant demon-mouth arch; altar: a red-gold court ritual ring; elite: pillars of fused skulls; mystery: a floating black cube on a pedestal; marks: lava cracks, ash, chains, bones. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

### Zone: Throne of Ash (zone 8 (Throne))

Mood: purple-black throne hall: carved stone, purple banners with gold trim, ash, pillars.

**Prompt A: floor and wall tiles** (save as `throne_tiles.png`)

```
Draw a top-down tile sheet for the zone "Throne of Ash" of a dark fantasy dungeon game: purple-black throne hall: carved stone, purple banners with gold trim, ash, pillars. One image, a grid of 3 columns x 2 rows of square 120 x 120 px cells, in this order: 3 FLOOR tile variants (that repeat seamlessly) in the top row, then 2 WALL brick tiles and 1 wall CORNER in the bottom row. Contents: polished dark purple stone with a gold inlay border, a plain dark slab with ash, a tile with a gold diamond pattern; wall: carved purple-black stone with arches, a wall with banner hooks, a corner pillar. Pixel-art style, dark outlines, soft top-left lighting. Transparent background around the grid, no text, no labels, no frames, no perspective.
```

**Prompt B: doors and wall decoration** (save as `throne_doors.png`)

```
Draw a sheet of dungeon doors and wall decorations for the zone "Throne of Ash": purple-black throne hall: carved stone, purple banners with gold trim, ash, pillars. One image, 4 columns x 2 rows of equal cells. Top row: 3 doors, each 120 x 240 px (tall), in this order, plus one spare empty cell: a grand black-and-gold double door with a crown emblem (closed), the same doors open to purple light (open), a golden-barred gate (exit). Bottom row: 4 wall decorations, each 120 x 120 px, in this order: a purple banner with a gold sigil, a tall candelabra, a carved queen statue in a niche, a hanging black chain chandelier. Front view, pixel-art style with dark outlines, soft lighting from the top-left, same colours as the zone. Transparent background, no text, no labels, no frames.
```

**Prompt C: furniture and marks** (save as `throne_props.png`)

```
Draw a sheet of separate furniture pieces and floor marks for the zone "Throne of Ash" of a dark fantasy dungeon game: purple-black throne hall: carved stone, purple banners with gold trim, ash, pillars. Seen from above with a slight front view, like a top-down RPG. One image, a neat grid of cut-out pieces on a transparent background, about 4 columns, each piece in its own equal cell (192 x 192 px), no overlaps, not cut at the edges. The pieces, in order: merchant: a royal black-and-gold stall with a purple canopy; campfire: carved stone benches, silk bedrolls, a purple-flame brazier; treasure: a gilded chest on a red velvet dais with two lamps; boss: a towering throne arch with a carpet; altar: a gold and crimson court ritual ring; elite: carved pillars with broken capitals; mystery: a cracked mirror on a stand; marks: ash, gold dust, torn cloth, carpet edge. Pixel-art style, dark outlines, soft top-left lighting, same colours as the zone. No text, no labels, no frames, no characters.
```

Reminder under each prompt: add the common-instructions block from the start of this section.

Order I suggest: do the Mossy Cellar first (A, B, C), check it in the game, then the other 8 zones.

---

## 4. Monster in-between frames

Heroes have 4 in-between frames for each pose (attack, skill, hurt); monsters only have the 4
painted poses (attack, special, hurt, defeated) and the code moves them. These prompts make the
in-betweens so monsters move as smoothly as the heroes do.

Upload: the monster's idle picture (`mon_<kind>.png`, faces RIGHT) and the pose picture (`mon_<kind>_attack.png`,
`_special.png` or `_hurt.png`, which face LEFT). Do one pose at a time.

```
Use the first picture (idle) and the second picture (the {POSE} pose) as references: the same
monster, the same size and the same feet height. Draw 4 in-between frames showing the body moving
smoothly from the idle position to the {POSE} pose, as ONE bent drawing each (no ghost copies, no
cross-fade, no motion blur). Frame 1 is a quarter of the way, frame 4 is just before the final
pose. Face LEFT, like the pose picture. Output one image: 4 frames in a single row of equal
square cells, transparent background, no text, no frames, no ground shadow, the same pixel-art
style as the references.
{MONSTER NOTE}
```

Monster notes to add (what moves, so the frames look right):

| Monster | Attack | Special | Hurt |
|---|---|---|---|
| Slime | Body squashes back, then stretches forward | Swells up, wobbles | Flattens, jelly ripples |
| Bat | Wings fold back, dives forward | Wings spread wide, spins | Tumbles back, wings crumple |
| Skeleton | Sword arm pulls back and swings | Raises bones overhead | Bones rattle apart a little, leans back |
| Lizard | Coils and lunges with the claws | Tail whip arc | Rears back, mouth open |
| Shaman | Staff thrusts forward | Raises the staff, arms wide | Staggers back, mask tilts |
| Wraith | Leans in, arms reach | Cloak flares, arms wide | Recoils, cloak flutters |
| Ogre | Club lifted, then slammed down | Chest-pounding roar | Lurches back, shoulders drop |
| Golem | Fist rises, then punches | Arms cross, glows | Cracks, steps back |
| Dragon | Head back, bites forward | Chest swells, breath | Rears, wings flare |
| Demon | Wings spread, claws slash | Arms raised, flames | Doubles over, wings fold |
| Queen | Staff swings, cape flares | Arms raised, dark rings | Staggers, crown tilts |
| Mimic | Lid opens wide, tongue lashes | Chest rattles and shakes | Lid slams, jolts back |
| Mini-bosses and bosses (Slime King, Bone Lord, Swamp Matriarch, Lich, Ogre Chief, Forge Titan, Pit Lord, Vampire Lord, Great Goblin Shaman, Mimic King, Demon King) | Use the nearest monster above and keep the character's own weapon or crown | same | same |

File names to save: `mon_<kind>_attack_<n>.png`, `_special_<n>`, `_hurt_<n>` with n = 0..3 (the game's
hero pictures use `pose_<class>_<pose>_<n>`; the monster ones will follow the same idea). Awakened
versions are done the same way from the awakened pictures if you want them later.

---

## 5. Other ideas: secret heroes, awakened defenders, Infinite Escalation icon

### 5a. Secret heroes (concept sheets first, then the 7 battle poses)

Same size and style as the 12 normal heroes (idle, attack, skill, hurt, focus, guard, defeated; facing right,
about 40 game units tall, feet on the same line). Do the concept sheet first; I will approve it before the poses.

**Dual-wield swordsman** (a sword in each hand):

```
Pixel-art game hero, full body, facing right, transparent background, no text, no frame, no ground shadow.
A lean twin-blade swordsman: short dark-red hair, black and crimson coat with a high collar, a
short sword in EACH hand held low in a crossing stance, one blade silver, the other with a faint red
edge. Same pixel-art style, dark outline and size as the other heroes of the game (attached reference:
the Swordsman and the Rogue). Show 3 views on one sheet: idle, attack (both blades crossing in front),
skill (spinning slash with a thin red arc).
```

**Monster tamer** (tames the weakest dungeon monsters and fights with them; answers pending):

```
Pixel-art game hero, full body, facing right, transparent background, no text, no frame, no ground shadow.
A wild monster tamer: a rope whip or tamer's staff, a leather coat with many pouches, a small collar
charm. At the hero's feet a tiny tamed slime; on the shoulder a tiny tamed bat. Same pixel-art style,
dark outline and size as the other heroes (attached reference: the Archer and the Mage). One sheet: idle,
attack (whip crack), skill (the tamed slime and bat leap forward). Keep the tamed pets as separate cut-out
pieces so the game can animate them on their own.
```

Locked silhouette (shown in the menu until unlocked): ask for each secret hero "the same picture as a flat
solid dark blue silhouette, no inner detail, transparent background".

### 5b. Awakened Demon King defenders (new: Bone Lord, Matriarch, Vampire Lord, Ogre Chief, Pit Lord)

Slime King, Lich and Forge Titan already use the awakened look. Upload each monster's idle picture and use:

```
Use the attached pixel-art monster as the reference. Draw the SAME monster in its AWAKENED form:
same pose and silhouette, but with gold-trimmed armour or markings, glowing eyes, small floating runes
and a soft golden-white aura. Pixel-art style with dark outlines, 512 x 512, transparent background,
no text, no frame, no ground.
Monster:
```

Add one line after "Monster:": **Bone Lord** (gold cracks and a pale blue flame in the ribcage; he stands back up);
**Swamp Matriarch** (glowing green veins, floating spores); **Vampire Lord** (crimson cape lining, bat-wing aura);
**Ogre Chief** (war paint glowing orange, a banner of bones on his back); **Pit Lord** (molten gold horns, embers).
Save as `mon_<name>_awake.png`.

### 5c. Infinite Escalation badge

```
A small pixel-art badge icon, 128 x 128, transparent background, no text: a dark purple demon-skull
medallion inside a golden infinity symbol, red embers rising from it, dark outline, same style as the
game's achievement icons.
```

Save as `icon_infinite_escalation.png`.
