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

## The bar as a real place (idea from the user, not built)

Today "The Bar" is a menu of cards. The user wants an actual bar scene where the mercenaries
you have met are sitting, and a bartender. Proposal:
- One painted bar interior (counter, shelves, a few tables, a fireplace). Each mercenary you have met
  sits or stands at a fixed spot; clicking one opens his or her talk list (same talks as now).
- Not-yet-met spots stay empty, so the room fills up as you win runs with mercenaries.
- **Bartender**: the player picks a man or a woman (a toggle in the bar, saved in the profile). Each has
  a few lines of their own (hello, tips about mercenaries, hints about unlocks). Needs two painted
  bartenders (idle + a talking pose) and the bar background. Placeholder until the art arrives.
- The stash (save an item, pick one at the start of a run) lives on the counter or a shelf.
- Art needed: bar interior (day/night optional), bartender man + woman, one "seated" pose per hero
  (12) or reuse the campfire-rest art.

## Skins (cosmetic costumes)

Built: `Gran Salon` for 11 heroes (Swordsman shows "Coming soon!"). The hero-select screen has a
`Skin:` button that cycles the costumes of the selected hero. Choice saved per hero in the profile
line `skins`. Costumes are pictures only (7 poses + 6 walk frames; no in-betweens yet, so motion is
a little snappier). An awakened hero in a run keeps the awakened art. Not shown in the Demon King mode.

**Unlock rule is provisional**: win a run with that hero (`profile.classWins`). Other options:
- bar affinity 5 with that hero (ties skins to mercenaries);
- curse levels (armor themes) or Demon King medals (monster costumes);
- buy with blessing points;
- achievements (e.g. one costume per class-boss achievement).
The rule lives in one function, `Game::skinUnlocked`.

## Decisions (fourth round: the bar, answered by the user)
- The bar is **one room**: a fixed painted background, the mercenaries you know sit in seats; click one to talk.
- The **bartender** can be a man or a woman. The player chooses the first time the bar opens (a short screen), and can change it later with a button in the bar.
- The bartender does all three: tells a **rumour** (one short hint per visit), **sells a drink** for gold (a small potion that goes with you to the next run), and **chats** (comments on recent wins).
- **Stash:** during a run an item can be sent to the bar's stash. 1 slot at the start, a 2nd at affinity 3 and a 3rd at affinity 5 (any mercenary). The bartender does not hand the item over: at the start of a new run the player **picks one stashed item** on the hero screen and it goes into the backpack.
- **Hiring from the bar:** you leave the bartender a message that you want a mercenary. That mercenary is then offered at a campfire in your **next run**. A mercenary not requested can also still be offered by chance, as now.
- Art needed: bar background (4 seats), bar furniture, bartender man and woman (4 poses and a portrait each), mercenary seated pose x12. See `art/ART_PROMPTS_9.md`.

## Decision: Dual-wield Swordsman design

The user chose the **second design** ("Espadas rediseñadas"): a broad leaf-shaped silver sword with a curved bronze guard in
one hand and a slim sword with burgundy inlay and a charcoal guard in the other. It replaces the first design (two plain long
swords). Concept pictures: `Espadas-Redisenadas.png` (rest, crossed attack, sweeping special). The movement set is requested in
`art/ART_PROMPTS_9.md`, section 8.
