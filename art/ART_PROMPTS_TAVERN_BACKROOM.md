# Tavern back room: art prompts for ChatGPT

The back room is a second room of the bar (a door leads to it). It holds the training dummy, the dice table
and the armorer's rack. The pieces for those three already exist (`art/source/bar/tavern_v4/`), so the
background must be **empty** and leave floor space for them.

Attach as style reference: `art/source/bar/bar_bg.png` (the main bar). The new room must look like the same
tavern: same warm orange light, wood and stone, pixel-art, dark outlines, soft top-left lighting.

General rules for every picture: PNG, no text, no letters on signs, no frames, no characters, no furniture
that is not asked for.

## 1. Back room background (save as `bar_back_bg.png`)

```
Draw the inside of the back room of a small fantasy tavern as a wide background, 1536 x 1024, straight front
view, in the same pixel-art style, colours and warm lantern light as the attached picture of the main bar
(wood beams, stone wall, dark outlines, soft top-left lighting, warm orange glow). This is a quieter, more
private room where the owner trains, gambles and keeps weapons: a bare stone wall at the back with wooden
wall panels in the lower half, a few hanging lanterns, a barred window with a little moonlight, a rug on the
floor in the middle, a small wall shelf with candles, scratches and old arrow marks on the stone on the left
side, empty hooks on the wall on the right side, a stack of closed crates in the far right corner. A wooden
door on the far left of the back wall (this is the door back to the main bar).
IMPORTANT: leave the wooden floor completely EMPTY in three wide areas, because separate pieces will be
placed on top later: the left third (a training dummy goes there), the middle third (a round dice table
goes there), the right third (a weapon rack goes there). The floor line (where feet and table legs touch the
floor) must be at about 74% of the picture height. No tables, no dummies, no weapon racks, no characters, no
text.
```

Check: floor edge about 74% down, three clear areas, the door on the left, same colour mood as `bar_bg.png`.

## 2. Door piece for the main bar wall (save as `bar_door_back.png`, transparent)

```
One single pixel-art tavern door, front view, to be placed on the wall of the main bar: a dark wooden door with
iron hinges, a small round window with a warm glow behind it, a short iron handle, a stone frame around it,
a little brass bell hanging at the side. Transparent background, 192 x 256 px, same pixel-art style and warm
light as the attached bar picture, dark outlines, no text, no characters.
```

## 3. Optional: the main bar at higher tavern levels (only if you want the room to look better as it levels up)

Make two extra copies of the main bar background, same layout, same size (1536 x 1024), so the seats and
counter stay where they are:

```
Take the attached bar background and keep the layout exactly the same (counter, fireplace, banner, empty floor).
Make the tavern look more prosperous: [LEVEL 2: a few extra candles, a new rug under the empty floor area, a
rack of bottles] / [LEVEL 4: carved wooden beams, a larger chandelier with many candles, polished floor, gold
trim on the banner, extra bottles on the shelf]. Do not add furniture or people on the empty floor in front
of the counter. Pixel-art style, no text.
```

(Save as `bar_bg_l2.png` and `bar_bg_l4.png`.)

## What I need back

`bar_back_bg.png`, `bar_door_back.png`, and optionally `bar_bg_l2.png` / `bar_bg_l4.png`. I will check size,
edges and the floor line before importing them, and load each background only while its room is open, so the
memory use does not grow.
