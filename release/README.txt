Delve or Defend - Windows build
(formerly "Dungeon of the Demon Queen")

Cursed V4 build (game code commit acea3aa)
  Start Campaign is easier to find. Difficulty and locked choices explain their requirements.
  Combat terms have tooltips, and first-time tips highlight the relevant controls.

Double-click DelveOrDefend.exe to play. It starts in full screen.
Press F11 (or Alt+Enter) to switch between full screen and a window.
No DLLs or other files are needed: SFML, OpenAL (sound) and the font are all built into the exe.
Your settings, achievements and saved run are kept in %APPDATA%\DungeonOfTheDemonQueen
(the old folder name is kept so your saves carry over; the Options screen shows the folder), so the exe can be in any folder.

Heroes Mode menu
  Start Campaign -> pick a mode (Story, Infinite, Daily) -> a difficulty -> your hero and relic -> Start Run.
  Difficulties unlock one by one: win Story on Easy to open Normal, Normal to open Hard,
    Hard to open Hard Curse 1, and so on up to Hard Curse 10. Winning Curse 10 opens Infinite Escalation.
    Each curse level adds one rule and 15% score.
  You start with Swordsman, Archer and Berserker. Win Story mode to unlock more:
    Normal or higher -> Mage, Rogue, Paladin
    Hard or higher -> Samurai, Lancer, Spellblade
    Hard, Curse 5 (or Infinite Escalation) -> Martial Artist, Necromancer, Runesmith
  Blessing points: win Story on Hard with a curse. The higher the score and the curse, the more you get.
  Hero Awakening: spend 300 Blessing points to awaken a hero: +3 to every attribute, 20% more damage,
    skills ready one turn sooner and a golden glow. Turn it on or off on the hero screen.
    Each skill also gets stronger: for example Power Strike always stuns, Fireball burns every foe,
    Iaijutsu cuts twice. The Hero Awakening screen lists both skills for each hero.
    At levels 3, 6 and 9 an awakened hero picks the normal perk and then one awakened perk:
    a stat perk (more HP, a starting shield...) or a new way to fight (a skill hits harder or
    recharges faster, thorns, healing on kills...). The character sheet shows them.
  Upgrade Heroes: spend Blessing points to raise a hero's starting attributes
    (up to +5 each, or +10 for awakened heroes). They apply to every run except the Daily.
  Achievements: 60 for Heroes Mode (some for beating a boss with a certain hero) and 24 medals
    for Demon King mode, 6 per page.
  Records -> Bestiary: every monster you have defeated, its weak spots, how to beat it and how many you've slain.
  Records -> Hero builds: which attributes to raise for each class, with a tip for its skills.
  Records -> Awakened builds: for each awakened hero, the attributes to raise, the best
    awakened perk at levels 3, 6 and 9, and how to play it.
  Cursed Altar: each pact card now says what you lose, what you gain and how long it lasts.
  Heroes and monsters have painted attack, special, hurt and defeated poses in battle.
  Skill buttons count down the turns until they are ready ("wait 2", "wait 1").
  Rogue: the opening Stab and Shadowstep give +30% crit chance instead of a sure crit.
  Monster attacks and specials show their painted effects (claws, fire, magic and more).
  Hero attacks and skills move more smoothly: the frames between poses are sharp, with no ghost outlines.
  Demon King: more hero groups attack in late invasions (2 from invasion 6, 3 from 12, 4 from 20,
    5 from 28, 6 in the last one). Between groups your defenders get back half their HP.
    Invading heroes drink potions (20% HP each, it takes their turn), and Regeneration rooms heal them 40%.
  New bosses: the Vampire Lord and the Mimic King join the depth 18 mini-bosses, and the
    Great Goblin Shaman joins the depth 6 ones. On depth 18 the Shaman always comes along.
    After his Blood Feast the Vampire Lord dodges every critical hit for 3 turns
    (against a Rogue it also lowers crit chance and removes the +30% opening crit bonus).
  At half health the Red Dragon turns into the Magma Dragon: it heals 20% and gets 20% stronger.
  At half health the Demon Queen calls the Demon King: he heals her and they fight together.
  New sounds: every hero has its own weapon sounds (steel, bow, axe, daggers, mace, katana, spear,
    fists, hammer, bone magic), spells have a charge, a launch and an impact, and each element sounds
    different. Monsters sound like what they are made of (slime, bone, stone, spirit...), and every
    boss and mini-boss has its own call before its big move. Misses, blocks and crits each sound
    different from a normal hit. The campfire crackles, the smith's hammer rings on the anvil,
    and Demon King invasions sound a horn, a room-lost toll and a throne alarm.
  New music: exploring has low strings and a slow heartbeat, cursed altars add an uneasy layer,
    the campfire and shops play a warmer version of the hero theme, and the Demon Queen's battle
    turns that theme against you, growing fiercer in her second phase. Demon King mode has one
    theme that grows from quiet planning to the invasion to the fight at the throne, without
    starting over. After a battle, the exploring music carries on where it stopped.
  Rooms look different now: each zone has its own look (damp wood in the cellar, niches in the
    catacombs, roots in the swamp, banners in the throne room...) and each room has its own
    furniture: shelves at the merchant, benches and the smith's corner at the campfire, a niche
    for treasure, a great arch for bosses, marks round cursed altars. The way between the doors
    always stays clear.
  Daily challenge: choose Daily as the mode. Everyone gets the same dungeon and hero that day, so you can compare scores with friends.
  New Story runs have five rooms between boss gates. Mini-bosses wait on depths 6 and 18,
  the Red Dragon on 12 and the Demon Queen on 24. Older saves keep their route.
  New Hard Story runs start with 2 unspent attribute points on Curse 5-10; Curse 0-4 and other
  modes start with 4. After the Dragon, enemies grow stronger with depth and curse tier (up to
  +17% HP/+13% attack for ordinary enemies and +20%/+11% for bosses at Curse 10). Existing
  saves keep their current points and rules. Standard runs earn 4
  points per level. An optional Veteran Trial for awakened heroes is available from Curse 3.
  Veteran runs strengthen enemies as you descend; at Curse 8-10, levels 10+ grant 3 points
  per level. In new Veteran Story runs, an awakened Slime King raises a one-action ward at
  half health, and an awakened Lich warns before weakening your next action on its first Phase.
  "?" rooms hold a short story with a choice. At a campfire you can rest, train or use the Blacksmith to upgrade an item.
  Options: language (English, Espanol, Portugues, Francais), music and sound volume,
  battle speed, screen shake, full screen / window.
  Continue: go on with your saved run (it is saved when you go back to the menu or quit).

Mercenaries and the Bar (Heroes Mode, Normal and above)
  At some campfires one of the other heroes rests by the fire and offers to join you for gold
    (up to 2 mercenaries per run). They fight beside you, take part of the hits, level up with you,
    and stand up again when you rest. Win a run with a mercenary to open The Bar on the main menu.
  The Bar is one room: the mercenaries you know sit at their seats, and a bartender (a man or a
    woman, you choose the first time) tells rumours, sells a drink for gold and chats. Click a
    mercenary to talk: every affinity level opens a new talk, and small bonuses for your runs.
  Leave the bartender a message to hire a mercenary and they will wait at a campfire in your next run.
  The wall banner is the Trophy Wall: a painted plaque for each of the 13 bosses you have beaten.
  The bartender laughs after a rumour and holds out the mug when you buy a drink; a bell rings
  when a mercenary you asked for is waiting. The room is darker at night (your local time).
  Stash: send an item from your bag to the bar (1 place, a 2nd at affinity 3, a 3rd at affinity 5)
    and pick it on the hero screen to start the next run with it.
Skins and Secret Heroes (hero screen)
  Skins: the Grand Hall costume for all 12 heroes (win a run with that hero to unlock it), and a new
    look for 16 monsters and bosses (defeat 25 of a monster, or 3 of a boss, to unlock it). Turn
    each one on or off on the Skins screen. They only change the pictures. Awakened monsters
    keep their awakened picture.
  Secret Heroes: a gallery of seven heroes that are coming in later updates (not playable yet).
Demon King: eight defenders can awaken (the Slime King, Bone Lord, Swamp Matriarch, Lich, Ogre Chief,
  Forge Titan, Pit Lord and the Vampire Lord, which the Bat becomes). A Hard campaign can also be
  played with Infinite Escalation: invaders grow stronger with every invasion you win.

Controls
  Anywhere:  mouse or arrows + Enter, Esc = back / pause, F11 = full screen, M = mute
  Explore:   WASD / ZQSD / arrows or click to move, H = potion, C = character sheet
  Battle:    1 Attack, 2 / 3 Skills (from turn 3), 4 Defend, 5 Items, 6 Flee
             Tab / Q / E or click a monster to change the target
  Character: tabs Attributes / Equipment / Skills. Click a bag item to equip it,
             right-click or Delete to drop it.

Controller (Xbox layout; PlayStation pads work through Steam or DS4Windows)
  Left stick / d-pad move and choose, A confirm, B back, Start pause,
  X potion (explore) / Defend (battle), Y character (explore) / Items (battle),
  LB / RB change target or character tab.

Tip: every enemy shows its next move. Defend against heavy attacks!

If Windows SmartScreen says "Windows protected your PC", click "More info" -> "Run anyway"
(the exe is not code-signed, which is normal for hobby games).

Demon King
  Select Demon King Mode on the title screen, then Open campaign.
  Choose a defeat rule, then a difficulty. Build connected rooms and recruit defenders.
  Check the preview and review five invasions per page in Invasion History.
  Store up to 12 captured items in the Vault. Equip one item per defender through Gear.
  Match defender families for room bonuses. Some invasions end with an event choice.
  Heroes and Demon King have separate achievement tabs.
  The Demon Queen and the Demon King guard the Throne after its defenders.
  Upgrade rooms up to level 3 and face the Final Assault on invasion 30.
  Invaders now grow stronger faster as you win, more so on Hard. Expect to lose some campaigns.
  Choose 1x, 2x, or 4x speed. Skip stops for any required Command input.
  Invading heroes move and fight in parties. In Command, choose a target and then a move.
  Command pauses for each defender's move. Toggle Watch for AI control.
  Defenders gain levels and can evolve. The King unlocks perk choices.
  Death can revive defenders, Blood heals from direct damage and Chaos buffs seeded rooms.
  The Demon King Bestiary records monsters and invaders across campaigns.
  Downed defenders are marked as needing healing and free up their room slot.
  Daily Demon King has a date-seeded, 10-invasion challenge. The first attempt counts toward the daily record.
  The regular campaign uses demonking.txt. The daily uses demonking-daily.txt.
  Saved campaigns: up to 3 Demon King campaigns are kept side by side. Opening Demon King mode
    lists them: pick one to continue, press Delete twice to erase one, or start a New campaign in a
    free slot. A new campaign never replaces a saved one (only when all 3 slots are full and you
    start over from a finished campaign does the setup screen ask to replace it).
    A campaign from an older version shows up as slot 1.
  Winning the Final Assault (invasion 30) shows a victory screen: Keep playing, start a New campaign,
    or go back to the Main menu. The campaign stays saved.
  Rooms show places used and free, and why a defender can't go there (full, too big, or
    already has an awakened defender). Recruiting shows the DP left and where the defender goes.

Defense 28 preview (new Hard Demon King campaigns only)
  From PowerShell in the extracted folder:
    $env:DQ_HARD_DEFENSE = "28"
    .\DelveOrDefend.exe
  Test using a disposable Windows account. Create a new Hard campaign, play an
  invasion, return to the menu, and use Open campaign to verify that it continues.
  This cross-built preview still needs a native Windows playtest.
  Daily now asks for confirmation before recording an attempt and safeguards unreadable saves.
  Context tips can be disabled in Options.

Art update: new item icons and painted combat poses for awakened heroes.

Awakening: earn cursed points in Demon King campaign and spend them in the throne room.
Awakened enemies appear in cursed Story and from the second mini-boss in Infinite Escalation.

Artwork: new campfire, merchant, blacksmith and three altar designs.
The campfire and blacksmith each have a new 24-frame animation.
