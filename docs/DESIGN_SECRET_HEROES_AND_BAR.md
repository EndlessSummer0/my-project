# Design notes: secret heroes, the Tamer, mercenaries and the bar (agreed with the user, not built yet)

## Secret heroes (each unlocked by one achievement)
- **Dual-wield swordsman**: win a run with the Swordsman using only basic attacks.
- **Monster tamer**: see below. Unlock: beat a Demon King campaign without losing a defender, or kill 100 Slimes.
- **Shadow Duelist**: parries and counters. Unlock: win a run without taking damage in 3 fights.
- **Alchemist**: throws potions with random effects. Unlock: use 50 consumables in one run.
- **Bard**: songs buff the hero and weaken enemies. Unlock: finish a run without using any skill.
- **Gambler**: every attack is a coin flip. Unlock: open 5 chests in one run.
- **Fallen Hero** (an awakened Demon King's champion): win a Demon King campaign on Hard.

## Monster Tamer
- Tames a monster with a skill at low HP (and a chance on hits). At most **2** tamed monsters fight with the tamer.
- Tameable: Slime, Bat, Skeleton, Lizard, and their awakened versions.
- A fallen tamed monster can be revived with a potion sold by the merchant.
- Tamed monsters level up with the tamer.

## Mercenaries (Heroes Mode)
- At some campfires a mercenary rests next to the fire (needs "resting" art). Hire for gold; up to 2 per run; they stay for the run.
- A mercenary is a second fighter in battle, with their own HP; any of the 12 normal heroes except the one you play.
- Winning a run with a mercenary unlocks visiting them. Affinity grows with runs together and talks; max affinity lets you upgrade their equipment or awaken them.

## The bar (Heroes Mode hub)
- You own a tavern/camp. Visit, talk to mercenaries you unlocked, and hire them again there.
- Items from a run can be saved in the bar; at the start of a new run you pick one.

## Decisions (second round)
- Mercenaries appear in Normal, Hard (all curse levels) and Infinite Escalation. Not in Easy, Daily or Demon King mode.
- The bar unlocks with the first run won with a mercenary.
- A fallen mercenary gets back up when you rest at a campfire; they are gone for good when the run ends.
- Tamer: the 2 slots are shared between tamed monsters and mercenaries.
- The AI plays the mercenary; one button tells them "use your skill now".
- Mercenaries level up with the hero; loot is the player's.
- Bar talks: each mercenary has a short story told in 3 to 5 talks, one new talk per affinity level, in EN/ES/PT/FR. Portraits come later.

## Decisions (third round)
- Affinity: 5 levels. Each opens a talk. Level 5 unlocks gear upgrade and awakening.
- Early levels give small perks in runs (user said yes, "elaborate"). Proposal: L1 +3% HP, L2 +3% ATK, L3 first skill 1 turn sooner, L4 +5% HP/ATK, L5 gear upgrade + awakening.
- Mercenary strength: matches the player's level, plain class stats, small bonus at max affinity, can be awakened.
- Build order approved: (1) mercenaries + bar + stash + talks with placeholder art, (2) Tamer, (3) other secret heroes one per round, (4) skins when art is ready.
- Open question from the user: should the game move to an engine? (answered in chat: not now)
