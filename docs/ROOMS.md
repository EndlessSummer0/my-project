# Exploration rooms

The hero's exploration rooms are painted in code when a room loads (`Game::buildBackground` in
`src/world.hpp`, with the new pieces in `src/room_decor.hpp`). They are still one picture per
room, made once, so the frame rate doesn't change. Only the exploration view changed: battles
use their painted backgrounds as before (`drawBattleStage` was not touched).

No new sprites were supplied for rooms, so everything here is drawn with simple shapes, like the
earlier room decorations.

## Rules

- **The way through stays clear.** Clutter (old and new) stays off the door row between the
  two doors, off the service in the centre (merchant, campfire, altar, chest, mystery) and off
  the boss's spot. A faint worn line marks the way between the doors.
- **Decoration only.** Nothing blocks the hero or the monsters. Monsters still appear in the
  same places, and collisions, routes, rewards, battles and saves are unchanged.
- **No game random numbers.** The room picture uses its own random numbers (from the run seed,
  depth and room type), so a reloaded room looks the same and spawns and loot don't change.
- **State shows on the props.** The chest (closed or open) and the altar (used or not) are
  still drawn by their own pictures. The background around them looks right either way. A
  Cursed Elites room shows no altar shape until the real altar appears after the fight.

## By room type

| Room | What was added |
|---|---|
| Battle | the clear way between doors; the zone's decorations by the walls |
| Elite | four broken pillars beside the way, fallen column pieces, an iron plate and iron bands at the exit |
| Merchant | shelves of jars on the wall, a hanging lamp (one small light), crates, sacks, a barrel and a rug |
| Campfire | two low log benches and two bedrolls round the fire (no second flame); the blacksmith's corner with soot, coal, an anvil, a bucket and tools on the wall |
| Treasure | a raised dais under the chest, a low half-wall of stones and two posts behind it, a few coins |
| Boss | a great arch with a raised portcullis in the top wall behind the boss, a heavy frame round the exit, chains, claw marks, stains and cracked corners; the centre stays empty |
| Cursed Altar | a broken ring of marks round the altar and cracks under it, coloured to match the altar: purple (obsidian), pale blue (crypt), gold and red (court: Hell and Throne) |
| Cursed Elites | what is left of a ritual: candle stubs with dead wicks, wax, dried stains and chalk marks, kept away from the centre |
| Hidden Passage | a thin seam and a loose brick in the top wall, and faint footprints in the dust leading to it |
| Mystery | a strange corner: a ring of small standing stones round a glowing spiral, and a toppled statue; the "?" stays |

## By zone

| Zone | What was added |
|---|---|
| Mossy Cellar | patches of damp floorboards, loose planks, a rotten crate, water stains, moss down the wall |
| Catacombs | burial niches with skulls in the top wall, bone piles by the walls |
| Swamp | roots growing in from the walls and through the bricks (puddles were there already) |
| Crypt | headstones against the top wall (tombs and candles were there already) |
| Ogre Hall | thick wooden posts and a lintel on the wall, beam shadows across the floor, fallen beam ends |
| Forge | riveted metal plates by the walls, kept off the molten channels |
| Dragon's Lair | charred boulders by the walls |
| Hell | cracked black slabs by the walls |
| Throne | a carved border round the floor, purple banners with gold trim |

## Checks

- `tools/room_shots.cpp <folder> [w h] [themes] [rooms]` saves every room type in every zone,
  plus an opened chest and a used altar (108 pictures). Before and after pictures, at full
  screen (1920x1080) and in a small 800x520 window, are in `docs/room_shots/`.
- Room loading (load plus first frame, all 90 rooms three times, software rendering):
  median 33.0 ms before, 34.3 ms after; slowest 74 ms before, 93 ms after. The room fades in
  meanwhile. Per frame nothing changes except one extra small light in merchant rooms.
- The fixed Demon King battle ends the same; game checks pass with identical balance and loot
  lines; the playthrough (which reloads every room) passes; ASan/UBSan found nothing in all 108
  rooms.
- **Not checked:** how it looks on a real Windows PC and screen (only the Linux test renderer),
  and in fullscreen on screens with other shapes than 16:9.
