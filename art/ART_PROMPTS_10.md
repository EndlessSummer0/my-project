# Art prompts, part 10: what is still missing after the big delivery

Same rules as always: PNG, **transparent background**, **no text**, **no frames**, no ground shadow, pixel-art style with
dark outlines, readable at small size. One creature or one sheet per message.

## What arrived and is already in the game (do not redraw)
- Gran Salón for all 12 heroes (the Swordsman's special patch included), the Taberna V3 background.
- Skins for 16 monsters and bosses: Slime, Bat, Skeleton, Lizard, Golem, Dragon, Demon, Queen, Mimic, Slime King, Bone Lord,
  Swamp Matriarch, Lich, Ogre Chief, Goblin Elder, Mimic King (idle + attack + special + hurt + defeated).
- The seven secret heroes (silhouettes for the gallery now; full sets saved for when they become playable) and the Tamer's pets.

## What arrived but is not in the game yet (no new art needed, I only have to build it)
`bar_props.png` (round table, stool, bench, barrel, mug, stash crates, notice board, lantern, bard stage, door bell) and
`bar_menu_icons.png` (affinity 1 to 5, stash, mug, hire, upgrade, awakening, talk, use skill, locked, tamer paw).

---

## A. Monster skins still missing (7 creatures): first the costume idle, then the 4 poses

Missing: **Shaman, Wraith, Ogre, Forge Titan, Pit Lord, Vampire Lord, Demon King**. Do it in two steps per creature, like the others.

**Start line (paste first, once):**
"I will ask you for alternative costumes ("skins") of game monsters, one at a time. For each one I attach the game's normal
pictures. Keep the same creature, size and pose; only the costume, colours and small props change. If anything is unclear,
ask me before drawing."

**Step 1: the costume idle (attach the game's `mon_<kind>` idle).**
```
Draw ONE new costume for this creature, using the attached normal picture as the exact base: same body, same size, same
pose, same feet height, same facing (RIGHT). Change only the costume, colours and small props: {COSTUME}.
Transparent background, no text, no frame, no shadow, no floor. Output one PNG, 384 x 384, feet on the bottom line
(feet pivot x=192, y=334).
```

| Creature | {COSTUME} (change anything you do not like) |
|---|---|
| Shaman | "Moonlit bog shaman": moss cloak, pale glowing mushrooms on the staff and shoulders, teal and violet colours |
| Wraith | "Frost veil": icy pale shroud with silver threads, blue-white glow in the eyes, frozen cracks |
| Ogre | "Iron-bound brute": rusty plate scraps, a chain belt, a new club with iron bands, grey-green skin |
| Forge Titan | "Cooled obsidian forge": dark cooled slag armour with blue-white ember cracks instead of orange |
| Pit Lord | "Ashen gladiator": bone-white armour plates, a crimson sash, ash-grey skin, silver horns |
| Vampire Lord | "Masquerade": midnight-blue tailcoat with a red lining, a silver half-mask, a white ruffled collar |
| Demon King | "Eclipse crown": black and gold armour, violet flames instead of red, a darker crown |

**Step 2: the four action poses (after I approve the idle).** Attach the approved skin idle and the game's normal poses
`mon_<kind>_attack`, `_special`, `_hurt`, `_defeated`.
```
Use the skin idle (first attachment) as the design: same costume, colours and props. Use the game's normal poses (the other
attachments) as the reference for pose, size, body position and feet height. Draw FOUR pictures in the skin costume:
ATTACK, SPECIAL, HURT and DEFEATED. They face LEFT (the idle faces RIGHT). Same size and same feet height as the normal
poses, nothing disappears or is added. Transparent background, no text, no frames, no shadow, no floor.
Give me ONE sheet of 4 equal 384 x 384 cells in one row (attack, special, hurt, defeated) and each pose as its own PNG
(feet pivot x=192, y=334).
```
Save as `mon_<kind>_skin_idle.png`, `mon_<kind>_skin_attack.png`, `_special`, `_hurt`, `_defeated`
(`<kind>` = shaman, wraith, ogre, forge_titan, pit_lord, vampire_lord, demon_king).

---

## B. Tavern: new art for the ideas we choose

I have not built any of these yet. Tell me which ones you want and I will build them in that order.

1. **Trophy wall** (a wall of the bar shows what you have beaten). One sheet, 12 small trophies, 128 x 128 each, in a
   3 x 4 grid: a mounted head or plaque for the Red Dragon, Demon Queen, Demon King, Slime King, Bone Lord, Swamp Matriarch,
   Lich, Ogre Chief, Forge Titan, Pit Lord, Vampire Lord, Great Goblin Shaman. Each is a wooden plaque with a stylised head
   or emblem, seen from the front, with a small brass plate (no text on the plate). Same warm tavern light as the bar picture.
2. **Sparring corner** (fight a mercenary to raise affinity). Two props, 256 x 256: a straw training dummy with a wooden
   post and a rack with two practice swords and a shield. Transparent, same style as the bar props.
3. **Dice and card table** (a small gold game with the bartender). One prop, 256 x 256: a round table with three dice,
   a fan of cards and a few coins, a stool beside it. No text on the cards.
4. **Pet corner** (the Tamer's pets sleep here once the Tamer is playable). One sheet, 4 cells of 192 x 192: a cushion bed
   with a sleeping Slime, a sleeping Bat hanging from a small wooden perch, a Skeleton curled up with a bone, a Lizard
   curled up on a warm stone. Cute, not scary.
5. **Bartender expressions** (man and woman, same size and pivot as the existing bartender pictures, 256 x 256 each):
   laughing, and handing over a mug with a smile. Total 4 pictures.
6. **Weapon rack for gear upgrades** (affinity 5). One prop, 256 x 256: a wall rack with 4 weapons, one of them glowing
   softly gold (the upgraded one). Transparent.

Order I suggest: 1 (trophy wall), 6 (weapon rack), 2 (sparring), 5 (bartender), 3 (dice), 4 (pets).
