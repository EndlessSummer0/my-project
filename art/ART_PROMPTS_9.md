# Art prompts, part 9: what is still missing (see STATUS below)

Prompts for ChatGPT. Same rules as before: PNG, **transparent background**, **no text**, **no frames**,
no ground shadow, pixel-art style with dark outlines, readable at small size.

How to use (keep it simple):

- Paste the **Start line** first, then one prompt at a time.
- Upload the reference picture named in the prompt, so faces and colours stay the same.
- If something is unclear, ChatGPT should **ask me before drawing**.
- Send each finished picture in a **new message** to Claude (pictures sent mid-turn are not saved).

```
Start line: You are drawing art for a pixel-art dark fantasy dungeon game. Always: transparent background,
no text, no frame, no ground shadow, dark outlines, same style as the pictures I attach. If anything is
unclear, ask me a short question before drawing. Draw only what I ask, one sheet per message.
```

## STATUS (updated): what is done and what is still to draw

**Delivered already, skip these sections:** 1 (Swamp and Crypt rooms), 2a (the bar background: the empty-floor one is in use),
2b (bar furniture and icons sheet), 2c (bartenders), 3 and 3b (seated and campfire poses), the Tamer's pet idles (inside 5),
and 6 (the Swordsman special patch).

**Still to draw, in this order of use:**
1. **Section 8**: movement set of the Dual-wield Swordsman (redesigned swords) and the Tamer, then the pets' attack, hurt and defeated.
2. **Section 7**: the 4 missing poses (attack, special, hurt, defeated) of the 7 monster skin pilots.
3. **Section 5**: concept sheets of the other 5 secret heroes (Shadow Duelist, Alchemist, Bard, Gambler, Fallen Hero).
4. **Section 4 (optional)**: more small icons, only if a new menu needs them. The 14 icons delivered are enough for now.
5. Later, if you want them: skins for the other 8 monsters and the other bosses (same prompt as section 7), and the Bestiary portraits.

## What we already have (do not redraw)

All 12 heroes, 12 base monsters, 7 mini-bosses and 4 bosses with 24-frame animations; hero portraits (normal
and awakened); Gran Salon skins; Salas V2 for Cellar, Catacombs, Hall, Forge, Lair, Hellgate and Throne.

## 1. Rooms still missing: Swamp Den and Haunted Crypt (Salas V2, delivery 2 of 5)

The prompts already exist in `art/ART_PROMPTS_8.md`, section 3 (zones **Swamp Den** and **Haunted Crypt**,
prompts A tiles, B doors, C furniture). Send those two zones, six pictures in total:
`swamp_tiles.png`, `swamp_doors.png`, `swamp_props.png`, `crypt_tiles.png`, `crypt_doors.png`, `crypt_props.png`.
Attach one finished room from another zone (for example the Forge) as the style reference.

## 2. The bar (Heroes Mode hub)

A warm tavern the hero owns. Mercenaries you unlocked appear here. Cosy, lantern light, wood and stone.

### 2a. Bar background (save as `bar_bg.png`)

```
Draw the inside of a small fantasy tavern as a wide background, 1536 x 1024, front view. A long wooden
bar counter on the right with bottles and mugs, a stone fireplace on the left, round tables with stools in
the middle, a staircase going up at the back, hanging lanterns, barrels, a wanted board on the wall, a
quiet warm orange glow. Leave the floor in front of the counter and tables EMPTY so characters can be
placed on top later. Pixel-art style, dark outlines, soft top-left lighting. No text, no characters.
```

Seats in the picture: leave **4 clear seat spots** (two tables with a stool each, two bar stools) at
about 25%, 45%, 65% and 85% across, with the floor/stool top at about 72% down the picture. Mercenaries
sit there, one per spot, so the picture needs no people in it.

### 2b. Bar furniture, separate pieces (save as `bar_props.png`)

```
One sheet, a neat grid of separate cut-out pieces on a transparent background, each in its own equal
cell (192 x 192 px), no overlaps: a round table, a stool, a long bench, a barrel, a mug, a stack of
crates (this is the STASH where the hero stores one item between runs), a notice board, a hanging
lantern, a small stage corner for a bard, a door with a bell. Pixel-art tavern style, dark outlines,
soft top-left lighting, no text, no characters.
```

### 2c. The bartender: one man and one woman (the player chooses)

Same size as the heroes (about 40 game units tall, facing right, feet on the same line). Do the man
first, then the woman, with the same costume style and apron.

```
Pixel-art game NPC, full body, facing right, transparent background, no text, no frame, no shadow.
A friendly tavern BARTENDER (MAN): broad, short beard, rolled sleeves, white shirt, brown apron, a cloth
over the shoulder. One sheet with 4 views in a row: idle (hands on the counter), polishing a mug,
pouring a drink, waving hello. Same pixel-art style, outline and size as the heroes (attached reference:
the Paladin and the Archer idle pictures).
```

```
Same as above but a BARTENDER (WOMAN): hair tied back, rolled sleeves, white blouse, dark red apron,
a bar towel in one hand. Same 4 views, same size, same style.
```

Also ask for a small **bartender portrait** (bust, 512 x 512) for each, for the bar talk window.

## 3. Mercenaries: campfire rest pose and bar seated pose (12 heroes)

Two pictures per hero. **Seated at the bar** is new: the same hero sitting on a stool or chair, a mug
nearby, relaxed, facing right, same size as the campfire one. Do the campfire ones first, then the seated ones.

```
Use the attached pixel-art hero as the reference. Draw the SAME hero SEATED on a stool in a tavern, a mug
on the table or counter beside them, relaxed and friendly, facing slightly right, weapon leaning
nearby. Keep exactly the same face, hair, colours and costume. Same size and outline style as the
reference. Draw the stool with them. Transparent background, no text, no ground shadow. Hero:
```

Save as `merc_sit_<hero>.png`.

## 3b. Campfire rest pose (12 heroes)

At some campfires a hero rests beside the fire and offers to join. One picture per hero: sitting or
leaning, relaxed, weapon set down beside them, facing right toward the fire. Same size and colours
as that hero's idle picture (upload `hero_<name>_idle.png`).

```
Use the attached pixel-art hero as the reference. Draw the SAME hero RESTING at a campfire: sitting on
the ground (or leaning on a log), weapon laid beside them, relaxed but alert, facing right. Keep exactly
the same face, hair, colours and costume. Same size and outline style as the reference. Transparent
background, no text, no fire (the game draws the fire), no ground shadow. Hero:
```

Save as `merc_rest_<hero>.png` for: swordsman, archer, berserker, mage, rogue, paladin, samurai, lancer,
spellblade, martial artist, necromancer, runesmith (4 heroes per message works best).

## 4. Small icons for the new menus (one sheet, 96 x 96 each)

```
One sheet, a grid of 96 x 96 px pixel-art icons on a transparent background, dark outlines, no text:
5 affinity hearts in a row (level 1 pale and small, level 5 golden and glowing); a wooden crate (stash);
a mug; a handshake (hire); a sword with a gold spark (gear upgrade); a golden glow star (awakening);
a speech bubble (talk); a "use skill now" lightning bolt; a padlock; a small tamer's paw print.
```

## 5. Secret heroes (concept sheets first, I approve before the poses)

The **Dual-wield swordsman** and the **Monster tamer** prompts are in `art/ART_PROMPTS_8.md`, section 5a.
These are the five still missing. Same size and style as the 12 heroes (attach the Rogue and the Mage
as references). Each sheet: idle, attack, skill.

```
Pixel-art game hero, full body, facing right, transparent background, no text, no frame, no ground shadow.
SHADOW DUELIST: slim, long dark coat, half mask, one thin rapier held back in a parrying stance, a
faint violet afterimage behind. Views: idle, attack (a quick riposte), skill (a parry with a violet flash).
```

```
Same rules. ALCHEMIST: goggles, leather apron, bandolier of glowing coloured flasks in green, red and
blue, a bubbling flask in hand. Views: idle, attack (throws a flask), skill (a big mixed flask bursting
in rainbow colours).
```

```
Same rules. BARD: feathered cap, bright cloak, a lute on the back, a lively smile. Views: idle,
attack (strikes a chord with a sound wave), skill (a song with floating golden notes).
```

```
Same rules. GAMBLER: top hat, waistcoat, a cheeky grin, two dice and cards in hand, a coin spinning
above one finger. Views: idle, attack (flips a coin and strikes), skill (a fan of cards flying out).
```

```
Same rules. FALLEN HERO: a once-bright knight now dark, cracked silver armour with a black cape, a
broken crown helm, red-glowing eyes, a notched sword trailing dark ash. Views: idle, attack, skill
(a dark red slash).
```

After a concept is approved: the full set of 7 poses (idle, attack, skill, hurt, focus, guard, defeated)
plus the 6 walking frames, and a **flat dark-blue silhouette** of each for the locked menu card.

### Tamed monsters (for the Tamer)

```
Draw four small FRIENDLY tamed pets in the same pixel-art style as the game's monsters (attach the
Slime, Bat, Skeleton and Lizard idle pictures): each wearing a small leather collar with a red charm,
softer eyes, a little smaller than the wild version, facing right. One sheet, 4 cells in a row, then
the same four with a faint golden glow (awakened). Transparent background, no text.
```

## 6. Fix: Swordsman skin special (Gran Salon)

The special pose was too like the attack pose. Upload the current special picture and ask:

```
Redraw ONLY the SPECIAL pose of this hero. It must look clearly different from the attack: a wide
jump with a spinning slash, a bright arc of light, blades far from the body. Keep the same face,
colours, costume and size. Transparent background, no text, no shadow.
```


---

## 2a (new version). Bar background WITHOUT tables

The first bar background has two round tables with lanterns. The user wants a bar with **no tables**. Everything else in the first one is good (the fireplace, the stairs, the counter on the right, the warm light). The seated mercenary poses (`merc_sit_*`) already bring their own small stool and side table, so the floor must stay **empty**.

```
Same bar as before, as a 1536 x 1024 pixel-art background (same style, same warm light, same colours).
Keep: the fireplace on the left, the barrels, the stairs in the middle, the notice board, the hanging
lanterns, and the long wooden counter on the right with the shelves and bottles behind it.
Change: NO tables, NO stools, NO chairs and NO benches on the floor. No people. The floor in the
front half of the picture (from about 60% down to the bottom) must be a wide, clear, empty stone
floor, with nothing standing on it, so that I can place characters on it. A little floor detail
(cracks, a rug at the edge) is fine, but keep the middle of that strip plain.
Do not draw any stools in front of the counter either. No text, no frames.
```

Send two files if you can:
1. `bar_bg.png`, the empty version above.
2. The same picture with the counter drawn once more on top (no changes), only if it is easy. If not, skip it, the game handles that part.

Seat positions I will use (fractions of the width, feet at about 75% down): 0.22, 0.47, 0.65, 0.84. Keep the floor clear around those places.

---

## 7. Monster skins: the 4 missing poses of the 7 pilot creatures

You already drew the idle pose of 7 skins (Slime, Bat, Skeleton, Mimic, Dragon, Bone Lord, Queen). Each one still needs
**attack, special, hurt and defeated**. Do one creature per message.

**Start line (paste first, once):**
"I will send you skin concepts for game monsters. For each one I attach the finished skin idle picture and the game's
normal poses. Draw the missing poses in the SAME costume. If anything is unclear, ask me before drawing. I will ask you
for one creature at a time."

**What to attach for each creature (all are in the game / from your pilot zips):**
1. The skin idle you already made (`mon_<kind>_skin_concept_idle.png`).
2. The game's normal pictures of that monster: `mon_<kind>` (idle) and its four poses
   `mon_<kind>_attack`, `_special`, `_hurt`, `_defeated`.

**Prompt (copy, then fill the two {…} parts):**

```
Use the skin idle picture (first attachment) as the design: same costume, colours, props and silhouette details.
Use the game's normal poses (the other attachments) as the reference for the pose, size, body position and feet height.
Draw FOUR new pictures of this creature in the skin costume: ATTACK, SPECIAL, HURT and DEFEATED.
- Same body proportions, same size and same feet height as the game's normal poses, so that I can swap them in.
- These four action poses face LEFT (the skin idle faces RIGHT, as the game's idle does).
- Keep the costume pieces attached and readable in every pose (nothing disappears, no new items).
- Poses: {POSES}
- Transparent background, no text, no frames, no shadow, no floor.
Give me ONE sheet: 4 equal square cells in one row, in this order: attack, special, hurt, defeated.
Each cell the same size as the game's normal pose pictures. Also give each pose as its own PNG if you can.
```

**{POSES} for each creature (paste the matching line):**

| Creature (skin) | {POSES} |
|---|---|
| Slime (Amber terrarium) | attack: body squashes back then stretches forward; special: swells up and wobbles; hurt: flattens, jelly ripples; defeated: melted into a flat puddle, the amber glass cracked |
| Bat (Crimson tapestry wing) | attack: wings fold back, dives forward; special: wings spread wide, spinning; hurt: tumbles back, wings crumple; defeated: on its back, wings limp |
| Skeleton (Shipwreck guardian) | attack: sword arm pulls back and swings; special: raises the bones overhead; hurt: bones rattle apart a little, leans back; defeated: in a pile of bones, costume on top |
| Mimic (Clockmaker's chest) | attack: lid opens wide, tongue lashes; special: chest rattles and shakes, gears show; hurt: lid slams, jolts back; defeated: lid hanging open, gears spilled, tongue out |
| Dragon (Obsidian and dusk) | attack: head back, bites forward; special: chest swells, breath; hurt: rears, wings flare; defeated: collapsed on the ground, wings spread |
| Bone Lord (Keeper of night relics) | attack: weapon swings across; special: raises the relic overhead, glow; hurt: staggers back; defeated: kneeling then fallen, relics scattered |
| Queen (Night stained-glass queen) | attack: staff swings, cape flares; special: arms raised, dark rings; hurt: staggers, crown tilts; defeated: fallen to her knees, crown rolled aside |

**File names to save:** `mon_<kind>_skin_attack.png`, `_skin_special.png`, `_skin_hurt.png`, `_skin_defeated.png`
(`<kind>` = slime, bat, skeleton, mimic, dragon, bone_lord, queen).

**Before the other creatures (8 more monsters and the other bosses):** tell me first if you want skins for all of them. The
prompt is the same, only the costume changes. The costume ideas are in part 8, section 2e.

---

## 8. Movement set for the Dual-wield Swordsman and the Monster Tamer

**What I already have:** the concept sheets of both: the Monster Tamer (3 poses with a slime and a bat) and the Dual-wield
Swordsman, plus the pet pictures (4 monsters, normal and awakened, idle only). The Dual-wield Swordsman has **two designs**:
the first one (two plain long swords, in the visual-revision zip) and the **redesigned one** ("Espadas rediseñadas": a broad
leaf-shaped silver sword with a curved bronze guard, and a slim sword with burgundy inlay and a charcoal guard). Its README says
the redesign **replaces** the first one, so use the redesigned sheet and ignore the first. These are concepts. What is missing is the full movement set, so the heroes can fight and walk in the game.

**Start line (paste first, once):**
"I will give you two approved hero concepts and some reference heroes from my game. I need the full set of battle poses and
walking frames of each, in the same style and size as the references. If anything is unclear, ask me before drawing. I will
ask for one hero at a time."

**Attach for each hero:** (1) its concept sheet (for the Dual-wield Swordsman: the redesigned one, `Espadas-Redisenadas.png`; the Tamer: `Concepto-Domador`), (2) two reference game heroes for style and size (the Archer and the Rogue:
idle, attack and walk pictures).

**Prompt (copy, then fill the {…} part):**

```
Use the concept sheet as the design: same face, hair, clothes, weapons and colours.
Use the reference heroes only for the pixel-art style, the dark outline, the size (about 40 game units tall) and the feet line.
Draw {HERO} as a game hero facing RIGHT, transparent background, no text, no frame, no ground shadow, no floor.
Each picture on its own 256 x 256 canvas, the feet on the same horizontal line in every picture (the floor point is at x=128,
y=231), the body centred on x=128, nothing cut off.
SHEET 1, 7 cells in a row, in this order:
1 idle (breathing stance), 2 attack (basic attack, at the hit moment), 3 skill ({SKILL}), 4 hurt (struck, leaning back),
5 focus (concentrating, charging a power), 6 guard (defensive stance), 7 defeated (fallen to the ground).
SHEET 2, 6 cells in a row: a walking cycle, 6 frames, same hero, same size, the steps in order (contact, down, passing, contact
other leg, down, passing).
Also give every cell as its own PNG named hero_{NAME}_idle.png, _attack, _skill, _hurt, _focus, _guard, _defeated and
walk_{NAME}_0..5.png.
```

**{HERO}, {SKILL} and {NAME}:**

| | {HERO} | {SKILL} | {NAME} |
|---|---|---|---|
| Dual-wield Swordsman | the dual-wield swordsman: short spiky red hair, dark armoured coat with crimson trim; in his right hand a broad leaf-shaped silver sword with a curved bronze guard, in his left hand a slim sword with burgundy inlay and a dark charcoal guard | spinning double slash with a thin red arc | dual |
| Monster Tamer | the monster tamer: brown fur-collar coat, green scarf, a shepherd's staff with feathers | arm stretched forward, calling the pets (a green glow near the hand) | tamer |

**Locked silhouette** (shown in the hero menu until unlocked): ask for each one afterwards: "the same idle picture as a flat solid
dark blue silhouette, no inner detail, transparent background" (`hero_{NAME}_locked.png`).

**Pets of the Tamer (second step, after the Tamer is approved):** the 8 pet pictures are idle only. For each of the 4 pets
(Slime, Bat, Skeleton, Lizard), normal and awakened, I also need **attack, hurt and defeated**, same size, facing right, same
design as the pet idle (attach the pet idle and the Tamer). One sheet of 3 cells per pet and version, and each cell as a PNG:
`pet_<kind>[_awake]_attack.png`, `_hurt.png`, `_defeated.png`.

**The other 5 secret heroes** (Shadow Duelist, Alchemist, Bard, Gambler, Fallen Hero) still need their concept sheets first
(section 5 of this file). The movement set comes after you approve each concept.

---

## Taberna V4: dos piezas que faltan

### A) Placa de trofeo del Rey Mimo (Mimic King)
Adjunta `Trofeos-Taberna.png` (las 12 placas) y `mon_mimic_king` (la imagen del jefe).

> Usando EXACTAMENTE el estilo de las 12 placas adjuntas (marco de madera oscura con borde de bronce, medallón redondo con fondo oscuro, placa de latón vacía abajo), dibuja UNA placa más para el **Rey Mimo (Mimic King)**: el retrato del jefe adjunto, de busto, mirando de frente o 3/4, dentro del medallón. Mismo tamaño y proporciones, 128x128 px de lienzo, pixel art, fondo transparente, sin texto, sin letras en la placa de latón, sin marco extra. Entrégala como PNG individual `trophy_mimic_king.png`.

### B) Tabernera: pose de risa limpia (`bartender_woman_laugh`)
Adjunta la `bartender_woman_laugh.png` actual y `bartender_woman_idle.png`.

> Repinta la pose de risa de la tabernera: misma composición, misma ropa y mismo tamaño (256x256, fondo transparente, pivote en los pies a (128,232)), pero con la cara LIMPIA: mejillas y párpados en tonos planos de pixel art, sin puntitos ni ruido sueltos, ojos cerrados con una línea clara, boca abierta riendo. Sin texto. Entrégala como PNG `bartender_woman_laugh.png`.
