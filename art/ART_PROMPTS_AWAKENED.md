# Awakened heroes: art prompts

The full, newer version (5 poses, plus all monsters, mini-bosses and bosses) is the Word file
`docs/Awakened_Art_Prompts.docx`. Use that one; this page keeps the first draft and the Demon King ideas.

Right now an awakened hero uses its normal pictures with a golden glow drawn by the game.
When you want real awakened art, use the prompts below. One hero at a time works best.

Rules for every picture (same as before):

- PNG with a **transparent background**, **no text**, **no frames**, no shadow on the ground.
- Facing **RIGHT**, full body, feet at the same height in every cell.
- Same pixel-art style and the same size as the normal hero, so the head and body line up.
- Send each finished picture in a **new message** (pictures sent in the middle of my turn are not saved).

Upload the hero's current idle picture with the prompt (they are in `art/game/`, for example
`hero_swordsman_idle.png`), so ChatGPT keeps the same face, body and colours.

## 1. Prompt for one awakened hero (4 poses)

```
Use the attached pixel-art hero as the reference. Draw the SAME hero in an "awakened" form:
the same face, body shape, height and main colour, but more powerful and more heroic.
Make one image: a sprite sheet with 4 poses in a single row, each pose in its own equal square cell,
same size and the same feet height in every cell, facing RIGHT:
1) idle, ready stance  2) weapon attack at full swing  3) using a special skill  4) recoiling from a hit.
Awakened look: upgraded armour and weapon with gold trim, small glowing runes, a soft golden-white
aura around the body, brighter eyes, a light cape or ribbons that float a little. Do not make the hero
bigger than the reference. Full body, transparent background, no text, no frames, no ground shadow.
Hero:
```

Add one line after "Hero:" from this list:

| Hero | File name | Awakened idea |
|---|---|---|
| Swordsman | `hero_swordsman_awake.png` | Blue and silver plate with gold edges, the longsword now has a glowing blue edge, shield with a winged crest. |
| Archer | `hero_archer_awake.png` | Green hood with gold leaves, a longbow made of pale glowing wood, arrows with green light trails. |
| Berserker | `hero_berserker_awake.png` | Red war paint that glows, bigger horns on the helmet, the two-handed axe has burning red cracks. |
| Mage | `hero_mage_awake.png` | Purple and blue robes with star patterns, a floating crystal above the staff, small orbiting sparks. |
| Rogue | `hero_rogue_awake.png` | Dark grey and teal cloak that turns to smoke at the ends, daggers with teal glowing blades. |
| Paladin | `hero_paladin_awake.png` | White and gold armour, a halo of light behind the head, the sun shield shines. |
| Samurai | `hero_samurai_awake.png` | Lacquered armour with gold edges, a katana with a soft white glow, cherry petals floating. |
| Lancer | `hero_lancer_awake.png` | Bright steel armour with wing shapes on the shoulders, a lance with a glowing spear tip. |
| Spellblade | `hero_spellblade_awake.png` | Armour with arcane runes, a sword with a purple magic edge, floating rune circles. |
| Martial Artist | `hero_martial_artist_awake.png` | A clean gi with gold belt, glowing fists, a faint tiger-and-crane aura. |
| Necromancer | `hero_necromancer_awake.png` | Dark robes with green glowing bones, a skull staff with green flame, small floating skulls. |
| Runesmith | `hero_runesmith_awake.png` | Heavy apron and armour with carved runes that glow orange, a big hammer with a rune stone. |

After that, if you want, the walk steps can be done the same way (6 steps in a row, "walking to the right").

## 2. Prompt for ChatGPT to help set it up

Paste this first in a new ChatGPT chat, then send the reference pictures one by one:

```
I am making pixel-art sprites for my 2D dungeon game. I will send you one hero picture at a time.
For each one, make an "awakened" version of the SAME hero as a sprite sheet: 4 poses in a single row
(idle, attack, skill, hurt), each pose in its own equal square cell, facing right, feet at the same
height in every cell. Keep the face, body size, height and main colour exactly like my picture, only
add gold trim, glowing runes, a soft golden-white aura, brighter eyes and an upgraded weapon.
Always: PNG, transparent background, no text, no frames, no ground shadow, no extra characters.
If a pose would come out bigger than the others, make it smaller so all 4 have the same scale.
Before drawing, tell me in one line what you will change for this hero, then draw it.
```

When the pictures are back, send them to me and I will cut them, line them up with the normal hero
and add them to the game (the game will then use them instead of the glow).

## 3. Ideas: awakening in Demon King mode

Awakened heroes do not change Demon King mode yet. Some ways it could work:

1. **Awakened invaders (threat).** From invasion 15 (or Hard), one hero in a group can come
   awakened: +3 to every stat and a golden glow. Beating one gives more Dungeon Points and a
   better Vault item. The invasion preview shows "Awakened" so the player can prepare.
2. **Awakened champion for the Final Assault.** The Final Assault champion is always awakened.
   A new medal: "Break the Light" (defeat an awakened champion).
3. **Corrupted awakening (for the player).** Spend Blessing points (or a new "Dark Essence" made
   from defeated awakened heroes) to "corrupt" one of your monsters: it gets the same +20% damage
   and 1 turn faster skills, with a purple glow instead of gold.
4. **Shared progress.** Each hero awakened in Heroes Mode makes that class appear as an awakened
   invader in Demon King mode, and each one defeated there gives a few Blessing points back.
   This links both modes without making either one too easy.
5. **Throne bonus.** If the Demon Queen and King defeat an awakened hero on the throne, the
   player picks one King perk for free.

Tell me which ones you like and I will build them.
