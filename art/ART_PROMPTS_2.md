# Art prompts, part 2 (what is still missing)

Use the same ChatGPT chat as before, so it remembers the style.
If you start a new chat, first attach the monster sheet and paste the STYLE RULES from `ART_PROMPTS.md`.

Paste **one prompt at a time**. Download each picture as a **PNG file** and send it to me with the file name shown.
If a picture has a white or checkered background, cut-off parts or text, ask:
"Same picture again, but with a transparent background, nothing cut off and no text."

---

## 1. Berserker sheet (`hero_berserker.png`)

```
Make one image: a sprite sheet of ONE hero facing RIGHT, 4 poses in a single row, each pose in its
own equal square cell, same size and the same feet height in every cell:
1) idle, ready stance  2) weapon attack at full swing  3) using a special skill  4) recoiling from a hit.
Full body, transparent background, no text. Same size and style as the other hero sheets.
Hero: the Berserker from before: wild bearded warrior in red, fur shoulder pads, horned helmet,
big two-handed battle axe. Skill pose: roaring with fists clenched and a red rage aura.
```

---

## 2. Walking animations (6 images, one per hero)

Heroes walk around the rooms between fights. Each one needs a short walk loop.
**Attach that hero's 4-pose sheet first** so ChatGPT draws the same character.

```
Make one image: a WALK CYCLE sprite sheet of the hero in the attached picture, side view,
facing RIGHT, 6 frames in a single row, each frame in its own equal square cell.
Same character, same size, same colours and same feet height as the attached sheet.
Frames: 1) right foot forward  2) passing (legs together, body slightly up)  3) left foot forward
4) passing  5) right foot forward  6) passing. Arms and cape swing naturally, weapon held relaxed.
It must loop smoothly. Full body, transparent background, no text.
```

Files: `walk_swordsman.png`, `walk_archer.png`, `walk_berserker.png`, `walk_mage.png`, `walk_rogue.png`, `walk_paladin.png`.

If 6 frames come out messy, ask for **4 frames** instead (right foot forward, passing, left foot forward, passing).

---

## 3. Missing relic icons (`relics.png`)

```
Make one image: 5 game item icons in one row, each centred in its own square cell, same pixel-art
style and size as the item icons before, transparent background, no text:
1) a red dragon scale  2) a dark crown made of ash with glowing embers  3) a glowing red demon heart
4) a necklace with a wolf tooth (hunter's charm)  5) a small clay pot of red war paint
```

---

## 4. Map icons (`map_icons.png`)

```
Make one image: 6 round map icons in one row, same size, each in its own cell, same pixel-art style,
transparent background, no text:
1) crossed swords (battle)  2) skull with crossed swords and a red glow (elite battle)
3) coin bag (merchant)  4) campfire (rest)  5) treasure chest (treasure)
6) horned demon skull with a crown (boss)
```

---

## 5. Flying effects (`effects.png`)

```
Make one image: 10 effect sprites in a 5 x 2 grid, each in its own equal cell, glowing pixel art,
transparent background, no text:
1) wooden arrow pointing right  2) green poison arrow pointing right
3) fireball flying right with a flame tail  4) ice shard flying right  5) purple magic orb
6) thrown dagger pointing right  7) explosion burst  8) grey smoke cloud
9) round blue-gold magic shield bubble  10) red shockwave ring
```

---

## 6. Optional extras (only if you want them)

**Monster walk animations.** The game can already bob and slide the monsters, so these are not needed.
If you want them, attach the monster sheet and ask for one monster at a time:

```
Make one image: a 4-frame WALK (or FLY, for flying monsters) cycle of the <MONSTER NAME> from the
attached sheet, side view, facing LEFT, 4 frames in one row, each in its own equal square cell,
same look and size as in the sheet, loops smoothly, transparent background, no text.
```

**Room floors** (the rooms you walk around in, seen from above). One image per area:

```
Make one image: a square, SEAMLESS tileable floor texture seen from directly above, pixel art,
same style, no objects, no characters, no text, edges must tile perfectly when repeated.
Floor: <AREA>
```

Areas and file names:

| Area | File |
|---|---|
| mossy stone bricks | `floor_cellar.png` |
| grey bone-strewn stones | `floor_catacombs.png` |
| muddy swamp stones with puddles | `floor_swamp.png` |
| cold blue crypt tiles | `floor_crypt.png` |
| wooden planks with straw | `floor_ogrehall.png` |
| dark metal plates with glowing cracks | `floor_forge.png` |
| cave rock with scattered gold coins | `floor_lair.png` |
| black cracked rock with lava lines | `floor_hell.png` |
| dark purple marble with gold lines | `floor_throne.png` |

**Menu background** (`bg_menu.png`):

```
Wide landscape pixel-art image, dark gothic castle entrance at night, glowing gate, mist,
no text, no characters.
```

---

## Checklist of files to send me

**Already have:** monsters, heroes (Swordsman, Archer, Mage, Rogue, Paladin), 9 backgrounds, room objects, item icons.

**Still needed:**

- [ ] `hero_berserker.png`
- [ ] 6 × `walk_<hero>.png`
- [ ] `relics.png`
- [ ] `map_icons.png`
- [ ] `effects.png`
- [ ] optional: monster walks, floors, `bg_menu.png`

Also tell me which **Paladin** to use. The winged-helmet one from the big single sheet is my pick.

---

## Monsters that look straight at the screen (5 new pictures)

The Slime, Wraith, Golem, Demon and Demon Queen are painted looking straight at the camera.
In battle they stand on the **right**, so they should turn toward the hero on the **left**.
Flipping a front view changes nothing, so these 5 need new pictures.

Attach the old 12-monster image and paste the **STYLE RULES** block first. Then paste one prompt at a time:

```
Redraw the [MONSTER] from the attached monster sheet as a single character.
Same design, colours, size and style. Change only the pose: a three-quarter side view,
body and face turned to the LEFT, as if facing an enemy standing to its left, ready to fight.
Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame.
```

Replace `[MONSTER]` with one of these. Save each picture under the file name shown:

| `[MONSTER]` | Extra detail to add at the end | File name |
|---|---|---|
| green slime | its eyes and the front of its body lean to the left | `mon_slime.png` |
| hooded purple wraith | its clawed hands reach toward the left | `mon_wraith.png` |
| stone golem with the blue rune | it steps forward with the left fist raised | `mon_golem.png` |
| red horned demon | the hand with the pink fireball is held out toward the left | `mon_demon.png` |
| Demon Queen | the hand with the purple magic flame is held out toward the left | `mon_queen.png` |
