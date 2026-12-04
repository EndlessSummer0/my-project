# Art prompts for ChatGPT

The 12-monster sheet (slime … Demon Queen) is already good and can go into the game as it is.
These prompts are for everything else the game still needs.

## How to use

1. Start a new ChatGPT chat and **attach the 12-monster image** so it copies the same style.
2. Paste the **STYLE RULES** block first. Then paste **one** prompt at a time and wait for each picture.
3. Download every picture as **PNG** (not a screenshot) and send them to me with the file name shown.
4. If a picture comes back with a white or checkered background, a cut-off character, or text on it,
   ask: "Same picture again, but with a transparent background, nothing cut off and no text."

---

## STYLE RULES (paste this first)

```
I am making a 2D fantasy dungeon game. I will ask you for several images, one at a time.
Every image must follow these rules:
- Same art style as the monster sheet I attached: detailed 16-bit pixel art, dark 1-pixel outline,
  rich colours, soft light from the top-left, chibi-ish proportions (big head, sturdy body).
- TRANSPARENT background (real alpha PNG). No white, no checkerboard, no floor, no ground shadow,
  no frame, no border.
- No text, no letters, no numbers, no labels, no watermark anywhere.
- When an image has several items, put each one in its own equal-size cell of an invisible grid,
  centred, with plenty of empty space around it. Items must never touch or overlap.
- Show every character and object complete: never cut off feet, weapons, wings or tails.
- Keep the same size and look for the same character across all images.
Reply "OK" and wait for my first request.
```

---

## 1. Playable heroes (6 images, the most important)

Each hero stands on the **left** of the battle and **faces right**.
One image per hero, **4 poses in one row**, same size, feet on the same line:
**idle - weapon attack - using a skill - getting hit**.

Paste this prompt once for each hero, replacing the last line with that hero's description:

```
Make one image: a sprite sheet of ONE hero facing RIGHT, 4 poses in a single row, each pose in its
own equal square cell, same size and the same feet height in every cell:
1) idle, ready stance  2) weapon attack at full swing  3) using a special skill  4) recoiling from a hit.
Full body, transparent background, no text.
Hero:
```

Hero descriptions (keep their main colour, the game uses it for the class name):

- **Swordsman** (file `hero_swordsman.png`): young knight in **blue** and steel armour, short cape, longsword and round shield.
  Skill pose: raising the sword overhead for a mighty strike, glowing blade.
- **Archer** (`hero_archer.png`): ranger in a **green** hood and leather armour, longbow, quiver on the back.
  Skill pose: drawing the bow with a glowing green poison arrow.
- **Berserker** (`hero_berserker.png`): wild warrior in **red**, fur shoulder pad, horned helmet, big two-handed axe.
  Skill pose: roaring with a red rage aura.
- **Mage** (`hero_mage.png`): wizard in **purple and blue** robes with a pointy hat and a wooden staff with a glowing crystal.
  Skill pose: casting, a ball of fire in the free hand.
- **Rogue** (`hero_rogue.png`): assassin in a **dark grey and teal** hood, mask over the mouth, two daggers.
  Skill pose: crouched lunge, stabbing with both daggers.
- **Paladin** (`hero_paladin.png`): holy knight in **white and gold** armour, red cape, mace and a round shield with a golden sun.
  Skill pose: raising the mace while golden holy light shines down.

## 2. Battle backgrounds (9 images)

```
Make one wide landscape image (3:2), pixel-art background for a side-view battle scene in a dungeon,
same style as the monster sheet. NO characters, NO monsters, NO text.
Camera at standing height, looking straight at a back wall. The bottom third is flat stone floor where
characters will stand (keep it clear and fairly plain). The middle stays a bit darker so characters
stand out. Location:
```

- `bg_cellar.png`: mossy cellar, green moss on old bricks, barrels, two wall torches.
- `bg_catacombs.png`: bone catacombs, skulls stacked in wall niches, grey stone, candles.
- `bg_swamp.png`: flooded swamp cave, green murky water puddles, roots and mushrooms.
- `bg_crypt.png`: haunted crypt, stone coffins, cobwebs, cold blue ghost light.
- `bg_ogrehall.png`: ogre hall, big wooden pillars, animal skulls, a large fire pit.
- `bg_forge.png`: golem forge, anvils, lava channels in the floor, glowing runes.
- `bg_lair.png`: dragon's lair, huge cave, piles of gold coins, red-orange glow.
- `bg_hell.png`: hellgate, cracked black rock, rivers of lava, a demonic gate, red sky glow.
- `bg_throne.png`: throne room of ash, dark purple and gold hall, banners, an empty spiked throne far behind.

## 3. People and objects in the rooms (1 image)

```
Make one image with these 5 objects, each in its own cell, side view, transparent background, no text:
1) a friendly hooded travelling merchant standing behind a small wooden stall with potions
2) a campfire with logs and stones, burning
3) a closed wooden treasure chest with gold trim
4) the same chest open, full of gold coins
5) a big wooden dungeon door with iron bands in a stone arch
```

File: `props.png`

## 4. Item icons (1 image)

```
Make one image: 20 game item icons in a 5 x 4 grid, each centred in its own square cell, pixel art,
transparent background, no text:
Row 1: longsword, longbow, two-handed battle axe, wizard staff with crystal, pair of daggers, holy mace
Row 2: light leather armour, heavy plate armour, gold ring with a gem, red health potion,
       blue mana potion, round black bomb with fuse
Row 3: rolled magic scroll with a wax seal, small leather satchel with a red cross, lucky gold coin,
       red dragon scale, crown made of ash and embers, glowing demon heart
Row 4: wolf-tooth hunter's charm necklace, pot of red war paint
```

File: `items.png`

## 5. Map icons (1 image)

```
Make one image: 6 round map icons in one row, same size, each in its own cell, transparent background,
no text: crossed swords (battle), skull with crossed swords and a red glow (elite battle),
coin bag (merchant), campfire (rest), treasure chest (treasure), horned demon skull with a crown (boss).
```

File: `map_icons.png`

## 6. Skill effects (1 image)

These are moved, rotated, scaled and faded by the game's code.

```
Make one image: 14 magic and weapon effect sprites in a 5 x 3 grid, each in its own cell,
transparent background, no text, glowing pixel art:
1) white curved sword slash arc   2) three red claw marks   3) flying arrow, pointing right
4) green poison arrow, pointing right   5) fireball flying right with a flame tail
6) ice shard flying right   7) purple arcane energy orb   8) thrown dagger, pointing right
9) round black bomb with a lit fuse   10) explosion burst   11) grey smoke cloud
12) vertical beam of golden holy light   13) round blue-gold magic shield bubble
14) red shockwave ring (war cry)
```

File: `effects.png`

## 7. Optional extras

- **Menu background**: `Wide landscape pixel-art image, dark gothic castle entrance at night, glowing
  gate, mist, no text, no characters.` (`bg_menu.png`)
- **Hero portraits** for the menu cards: `6 square pixel-art head-and-shoulder portraits in one row,
  the same 6 heroes, transparent background, no text.` (`portraits.png`)

---

**Leave out the game title and any other text.** Image generators often misspell words, so the game draws all text itself.

## Playable hero art

Use the original painted hero sheets as the visual reference for every new class. Match their compact proportions, three-quarter side view, dark outlines, and painted material shading. Keep the costume and weapon consistent across all poses, align the feet in the walk cycle, and check the sprite at its actual size in combat and on the class menu. Use six walk drawings and six intermediate frames, plus distinct battle poses for the class’s skills. Keep the source sheet and the prepared game sprites.
