# Part 7 handoff for Claude

## Heroes mode

New runs give every class four unspent attributes at creation and four per level. The player chooses where to put those points. The boss schedule now leaves five rooms between gates. The internal gate indexes are 6, 12, 18 and 24. The map displays them at depths 7, 13, 19 and 25. The existing encounter and enemy-strength curves are mapped over the longer run. Runs saved before this change retain their four-depth gates. The new `heroRoute` key records the gate spacing for future loads.

## Demon King

- Room assignment shows that room's defenders and eligible reserve candidates. A depleted defender can stay labeled “Needs healing” while a replacement takes the live slot. If the slot fills, healing returns the recovered unit to reserve. These checks also apply to auto-recovery and saved rosters.
- Recruit details use the existing monster abilities and elemental weakness masks. The room and raid preview layouts give long translations more room.
- Fiend prices dropped to 95 DP for Mimic, 225 DP for Demon and 525 DP for Red Dragon. Mimic now costs less than a Stone Golem, whose HP and DEF are higher. Demon and Dragon still cost a premium for their attack and HP, respectively. The price adjustment only applies to Demon King recruiting.
- Save values 0–2 still refer to War, Darkness and Dominion. Death, Blood and Chaos use values 3–5 and take effect at their highest selected tier. Death makes one seeded revival roll per defender per invasion. Blood uses direct HP damage. Chaos chooses a deterministic room bonus that the player can see before committing.
- The Demon King bestiary uses its own lifetime profile counters and the existing artwork. It records recruits, evolutions, battle outcomes and invader results. The Heroes bestiary has its own counters.
- Daily Demon King uses a local-date seed, a separate save slot, a free starter from a choice of three and a fixed ten-wave schedule. The first attempt is official. Seeded Chaos and regular combat still apply. Between-invasion events are disabled in Daily to preserve its schedule.

The Part 7 base branch contains the brief. The Part 6 implementation was merged into the working branch so that the existing party combat and resource-use improvements were part of the baseline.
