# Interface review (screens as they are now)

Screens captured with `tools/ui_shots.cpp` (all main screens, 1412x918). Contact sheets are in `docs/ui_review/`.
Nothing was changed in the game for this review.

## What I saw, screen by screen

| Screen | Problems | Idea |
|---|---|---|
| Front menu | Plain dark background with sparks and a lot of empty space. No art, no version, no hero. | A painted background (a hero and the Demon Queen on either side), the buttons smaller and grouped. Show the version in a corner. |
| Heroes hub | 9 buttons of equal weight; the main one (Start Campaign) looks like Exit. The help line at the bottom is tiny. | Make Start Campaign / Continue bigger and highlighted; group the rest in a second column. |
| Mode, difficulty | Mode descriptions are tiny and low contrast. Locked difficulties are grey with no hint of why (the hint is at the bottom, tiny). Two columns of 14 buttons are hard to scan. | Bigger description text, lock icon + "Win X to unlock" on the locked button, curse levels as a slider or a collapsed list. |
| Hero select | Very small text (skills line, stats, long description under the cards). Card text is hard to read on small windows. | Larger skill names, one short line per hero; keep the long text in a side panel. |
| Awakening / Upgrades | Text paragraph under the cards is dense; the "+ / 20" buttons are small and the numbers are tiny. | Bigger + buttons (touch needs about 48 px), show the cost in the button, show before → after. |
| Skins | Hero name overlaps the sprite's feet in the preview. Locked costume text is only at the bottom. | Move the name below the sprite; lock icon on the card. |
| Secret Heroes | Good idea, but 7 grey silhouettes and a tiny hint. | Show the unlock hint inside the card, progress bar when the condition is countable. |
| Bar (room) | Best looking screen. The instruction at the top is a thin band that is hard to read. Back button floats over the floor. | Keep; add hover names on the seats, a small icon row (stash, trophies, door to the back room). |
| Bar keeper / mercenary | Keeper screen is a lot of empty space. Mercenary screen: the affinity list at the bottom is tiny and runs into the Back button. | Put the affinity table in the right panel, bigger; the keeper's portrait could be larger. |
| Trophies | 13 empty "?" cards, fine, but the first screen a new player sees is all question marks. | Show the boss silhouette instead of "?". |
| Options | Cramped panel, tiny help text, the save folder path is printed in full. | More padding; hide the path behind a "Show save folder" button. |
| Records | Achievement cards are clipped at the bottom and the Bestiary/Back buttons overlap the last card. High scores column is empty with a lot of wasted space. Card descriptions are tiny. | Fix the overlap, use the empty column for a summary, make cards taller. |
| Bestiary | Six big "?" cards with the same text; wastes the screen. | Show a silhouette per monster and the kill count. |
| Map / exploration | Bottom HUD text is tiny (potions, hints). | Bigger icons for potions, ether, bombs. |
| Character sheet / Shop / Campfire | The **TIP box overlaps the title** (CHARACTER, MERCHANT, CAMPFIRE) in all three. | Hide tips on full-screen panels or move them to the bottom. Real bug. |
| Battle | Clear, good. Skill buttons say "wait 2" but not why (turn 3 rule). The log text is small. | Fine; a larger log is optional. |
| Demon King | Rule choice cards are plain text; no icons for Roguelike / Roguelite / Persistent. | Add icons and a one-line consequence in bold. |

## Cross-screen issues

1. **Text size.** A lot of explanatory text is 9 to 11 px in game units, about 15 to 20 px on a normal window, which is too small on a phone or a laptop. Phones need about 48 px touch targets and 16 px minimum readable text.
2. **Contrast.** Grey text on dark brown (locked items, help lines) is low contrast.
3. **Hierarchy.** Many screens have equal-weight buttons; the main action should be bigger and brighter.
4. **Tips overlapping panels** (bug, see table).
5. **No icons.** Locks, hearts, coins and stars would replace many words and help translation (PT/FR text is longer).
6. **Consistency.** Back button position changes from screen to screen (bottom left, bottom centre, bottom right).

## Sources (web search; general guidance, not specific analyses of those games)

- https://www.toptal.com/designers/gui/game-ui : hierarchy, readability, feedback.
- https://respawn.outlookindia.com/gaming/gaming-guides/ui-and-ux-in-games-building-menus-huds-and-feedback-systems : menu, HUD and feedback basics; test minimum and maximum font sizes, check colour contrast.
- https://gamedeveloper.com/design/how-we-create-a-games-interface : interface design process.
- https://unbreaded.itch.io/catachasm/devlog/724716/how-i-made-my-game-easier-to-understand : a roguelike devlog on making screens easier to understand.
The search found nothing specific about Slay the Spire, Hades or Darkest Dungeon menus and nothing about phone touch-target sizes, so the 48 px figure is from general platform guidance I know, not from these sources.

## Suggested order

1. Bug fixes first (tip over titles, Records overlap, merc affinity text). Small and safe.
2. A text-size and contrast pass over every screen (one shared setting if possible).
3. Hero hub and front menu hierarchy.
4. Icons for locks, hearts, coins.
5. Painted front-menu background (needs art).
6. Phone layout (touch sizes) once the SDL3 decision is made.

## Beginner-friendly interface (second search, focused on new players)

What the sources say, and what it means for this game:

| Idea | Source | For Delve or Defend |
|---|---|---|
| Teach in context, step by step; non-essential things come after the player knows the game | [Apple WWDC 2017, session 811](https://developer.apple.com/videos/play/wwdc2017/811) | Show a tip the first time a screen or mechanic appears (`settings.contextTips`, `profile.seenTips` already exist). Hide Records, Skins, Secret Heroes behind a "later" feel until the first win. |
| The main action is the most dominant element of the main menu | [Apple WWDC 2017, session 811](https://developer.apple.com/videos/play/wwdc2017/811) | "Start Campaign" bigger and brighter than Options / Exit. |
| Contextual tutorials are triggered by normal play (new zone, new weapon) instead of a long fixed tutorial | [Roblox onboarding techniques](https://create.roblox.com/docs/en-us/production/game-design/onboarding-techniques) | First battle, first shop, first campfire, first perk each get one short tip, once. |
| Introduce mechanics a bit at a time; use breadcrumbs against information overload | [Unity first-time-user tips](https://unity.com/how-to/10-first-time-user-experience-tips-games) | Show only 3 classes' worth of choices first? No: keep all cards, but lock-hint text says how to unlock. |
| Tooltips: short, one point each; skippable; mix with interactive practice | [Wayline, UX game tutorials](https://www.wayline.io/blog/ux-game-tutorials-player-retention), [Wayline, roguelike flows](https://www.wayline.io/blog/rogues-doom-ux-flows-save-tutorials) | Hover/long-press on any underlined word (Stun, Weak, Burn, Stamina...) shows a one-line meaning. |
| Text-only tutorials do not work; interact instead of telling | [GDevelop](https://gdevelop.io/blog/improve-game-tutorials), [UX Planet](https://uxplanet.org/mobile-onboarding-interact-don-t-tell-f0c35da2b2b4) | Tips must point at the real button (highlight ring), not a wall of text. |
| Slay the Spire: underlined keywords with hover tooltips; enemies show their next action | [Mobalytics keyword guide](https://mobalytics.gg/slay-the-spire-2/guides/keywords) | We already show enemy intents; add the keyword tooltips. |
| A dedicated difficulty screen before the first run, named to make the game fun for new players | [Game Developer, rebranding difficulty modes](https://gamedeveloper.com/design/rebranding-difficulty-modes) | The Heroes difficulty step should mark Normal as "Recommended for new players" and say in one line what Hard / Curse change. |

Gaps (the search found nothing on these, so they are my own judgement, not sourced): turn-based RPG specific advice, how to mark a recommended difficulty, GDC accessibility talks, Into the Breach and Darkest Dungeon pop-ups.
