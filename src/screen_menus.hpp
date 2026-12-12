// Menus, records, inventory, encounters and run results.
// Included in order by screens.hpp; not a standalone header.

// ---------- Drawing: menus and screens ----------
void Game::dimScreen(sf::Uint8 a) {
    sf::RectangleShape dim({viewRect.width + 2.f, viewRect.height + 2.f});
    dim.setPosition(viewRect.left - 1.f, viewRect.top - 1.f);
    dim.setFillColor(sf::Color(0, 0, 0, a));
    window.draw(dim);
}

void Game::drawBackdrop() {
    gradientRect(window, viewRect, sf::Color(30, 16, 24), sf::Color(8, 6, 10));
    constexpr int N = 30;
    sf::VertexArray va(sf::TriangleFan, N + 2);
    const sf::Vector2f c(WIN_W / 2.f, WIN_H + 60.f);
    va[0] = sf::Vertex(c, sf::Color(120, 40, 20, 160));
    for (int i = 0; i <= N; ++i) {
        const float a = static_cast<float>(i) / N * 2.f * PI;
        va[i + 1] = sf::Vertex(c + sf::Vector2f(std::cos(a) * 520.f, std::sin(a) * 300.f), sf::Color(0, 0, 0, 0));
    }
    window.draw(va, sf::BlendAdd);
    drawParticles(ambient, true);
}

void Game::drawTitle(const std::string& s, float y, unsigned size, sf::Color col) {
    const unsigned fs = fitSize(s, size, 740.f);
    const float p = 0.5f + 0.5f * std::sin(time * 2.f);
    drawText(window, s, WIN_W / 2.f, y + 3.f, fs, sf::Color(0, 0, 0, 150), true);
    sf::Text glow = makeText(s, fs);
    const sf::FloatRect b = glow.getLocalBounds();
    glow.setOrigin(b.left + b.width / 2.f, 0.f);
    glow.setPosition(WIN_W / 2.f, y);
    glow.setFillColor(NONE);
    // The thickness must stay fixed: SFML keeps a copy of every letter for every outline
    // thickness, so animating it filled the font texture (memory leak, letters turned to blocks).
    glow.setOutlineThickness(std::round(6.f * g_textScale));
    glow.setOutlineColor(alpha(col, 0.12f + 0.1f * p));
    window.draw(glow, sf::BlendAdd);
    drawText(window, s, WIN_W / 2.f, y, fs, col, true);
}

// A framed card that lights up when focused.
static void drawCard(sf::RenderTarget& t, sf::FloatRect r, bool focus, bool enabled = true,
                     sf::Color border = sf::Color(150, 115, 65)) {
    gradientRect(t, r, focus ? sf::Color(95, 70, 45, 240) : sf::Color(55, 40, 32, 230),
                 focus ? sf::Color(55, 38, 25, 240) : sf::Color(30, 22, 20, 230));
    sf::RectangleShape box({r.width, r.height});
    box.setPosition(r.left, r.top);
    box.setFillColor(enabled ? NONE : sf::Color(0, 0, 0, 110));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(focus ? sf::Color(255, 215, 120) : border);
    t.draw(box);
}

// "Hard" or "Hard, Curse 3".
static std::string diffLabel(int d, int curse) {
    std::string s = T(DIFFICULTIES[d].name);
    if (d == CURSE_DIFFICULTY && curse > 0) s += ", " + F("Curse {0}", curse);
    return s;
}

void Game::drawMenu() {
    if (frontMenu) {
        drawBackdrop();
        drawTitle(T("DELVE  OR  DEFEND"), 67.f, 40, sf::Color(235, 190, 90));
        const char* labels[] = {"Heroes Mode", "Demon King Mode", "Achievements", "Options", "Exit"};
        const int ids[] = {W_HOME_HEROES, W_HOME_KING, W_HOME_MEDALS, W_OPTIONS, W_QUIT};
        for (int i = 0; i < 5; ++i)
            drawButton(window, hubButton(i), T(i == 0 ? "Start Campaign" : labels[i]), focused(ids[i]), true,
                       i == 0 ? T("Heroes Mode") : "", i == 0 ? 23 : 16, i == 0);
        return;
    }
    if (mode == MODE_DEMON_KING) {
        drawBackdrop();
        drawTitle(T("Demon King"), 84.f, 41, sf::Color(190, 164, 245));
        RS regent;
        regent.transform.translate(400.f, 236.f).scale(2.f, 2.f);
        drawEnemySprite(window, regent, EnemyKind::Queen, time);
        drawText(window, F("Best defense streak: {0}", profile.demonKingBest), 400.f, 270.f, 15, sf::Color::White, true);
        drawButton(window, MENU_SEL[1], T("Main Menu"), focused(W_HOME_BACK));
        drawButton(window, {326.f, 409.f, 148.f, 34.f}, T("Daily Demon King"), focused(W_KING_DAILY), true, "", 13);
        const char* buttons[] = {"Open campaign", "Options", "Achievements", "Exit"};
        const int ids[] = {W_KING_NEW, W_OPTIONS, W_HOME_MEDALS, W_QUIT};
        for (int i = 0; i < 4; ++i) drawButton(window, menuButton(i), T(buttons[i]), focused(ids[i]));
        return;
    }
    drawHeroesMenu();
}

void Game::drawOptions() {
    if (optionsFrom == State::Paused) { drawScene(pausedFrom); dimScreen(190); }
    else drawBackdrop();
    drawPanel(window, {150.f, 40.f, 500.f, 446.f});
    drawTitle(T("OPTIONS"), 52.f, 30, sf::Color(235, 190, 90));
    const char* labels[7] = {"Language", "Music volume", "Sound volume", "Battle speed", "Screen shake", "Display", "Context tips"};
    const std::string values[7] = {
        LANG_NAMES[settings.lang],
        std::to_string(settings.music) + "%",
        std::to_string(settings.sfx) + "%",
        T(SPEED_NAMES[settings.speed]),
        settings.shake ? T("On") : T("Off"),
        settings.fullscreen ? T("Fullscreen") : T("Window"),
        settings.contextTips ? T("On") : T("Off")};
    const auto pointer = window.mapPixelToCoords(sf::Mouse::getPosition(window), gameView);
    for (int i = 0; i < 7; ++i) {
        const sf::FloatRect r = optionRow(i);
        const bool foc = focused(W_OPT_LANG + i);
        drawCard(window, r, foc);
        drawTextFit(window, T(labels[i]), r.left + 14.f, r.top + 9.f, 16, 200.f, sf::Color(235, 225, 210));
        const float cx = r.left + r.width - 115.f;
        for (int direction : {-1, 1}) {
            sf::FloatRect arrow = optionArrow(i, direction);
            const bool hovered = !keyboardNav && arrow.contains(pointer);
            if (hovered && sf::Mouse::isButtonPressed(sf::Mouse::Left)) arrow.top += 2.f;
            drawButton(window, arrow, direction < 0 ? "<" : ">", hovered || (keyboardNav && foc));
        }
        if (i == 1 || i == 2) {
            const int v = i == 1 ? settings.music : settings.sfx;
            drawBar(window, cx - 70.f, r.top + 22.f, 140.f, 6.f, static_cast<float>(v), 100.f, sf::Color(220, 170, 70));
            drawText(window, values[i], cx, r.top + 2.f, 14, sf::Color::White, true);
        } else {
            drawTextFit(window, values[i], cx, r.top + 9.f, 16, 160.f, sf::Color::White, true);
        }
    }
    drawButton(window, OPT_BACK, T("Back"), focused(W_OPT_BACK));
    drawTextFit(window, T("Left / right or click to change. Settings are saved automatically."), WIN_W / 2.f, 385.f,
                UI_HELP_SIZE, 470.f, UI_HELP_COLOR, true);
    drawTextFit(window, F("Save folder: {0}", saveFolder()), WIN_W / 2.f, 400.f, 10, 480.f, sf::Color(130, 125, 120), true);
    if (muted) drawText(window, T("Sound is muted (M)"), WIN_W / 2.f, 421.f, 12, sf::Color(255, 150, 120), true);
}

// Bestiary: every monster kind with its picture, kills, weak spots and a note.
// Monsters never defeated stay hidden.
void Game::drawBestiary() {
    int known = 0;
    for (int k : profile.bestiary) if (k > 0) ++known;
    drawTitle(T("BESTIARY"), 22.f, 28, sf::Color(235, 190, 90));
    drawText(window, F("Monsters discovered: {0} / {1}", known, ENEMY_KINDS), WIN_W / 2.f, 58.f, 13, sf::Color(200, 190, 170), true);
    const auto elems = [](int mask) {
        std::string out;
        for (int e = 0; e < ELEM_COUNT; ++e)
            if (mask & bit(static_cast<Elem>(e))) out += (out.empty() ? "" : ", ") + std::string(T(ELEM_NAMES[e]));
        return out.empty() ? std::string("-") : out;
    };
    for (int k = 0; k < REC_PER_PAGE; ++k) {
        const int i = (recPage - 1) * REC_PER_PAGE + k;
        if (i >= ENEMY_KINDS) break;
        const EnemyStats& st = ENEMIES[i];
        const int kills = profile.bestiary[i];
        const sf::FloatRect r = recCard(k);
        drawCard(window, r, false, kills > 0, kills > 0 ? st.deathColor : sf::Color(80, 70, 60));
        if (kills == 0) {
            drawText(window, "?", r.left + 44.f, r.top + 30.f, 40, sf::Color(110, 100, 90), true);
            drawText(window, "???", r.left + 96.f, r.top + 10.f, 17, sf::Color(140, 130, 120));
            drawWrapped(window, T("Defeat this monster to learn about it."), r.left + 96.f, r.top + 38.f, 12, r.width - 106.f, 14.f,
                        sf::Color(120, 115, 108), 3);
            continue;
        }
        RS rs;
        const float sc = st.boss ? 1.1f : 1.45f;
        rs.transform.translate(r.left + 46.f, r.top + 56.f - (st.boss ? 6.f : 0.f)).scale(sc, sc);
        drawEnemySprite(window, rs, static_cast<EnemyKind>(i), time + i * 0.7f);
        drawTextFit(window, F("Defeated: {0}", kills), r.left + 46.f, r.top + r.height - 18.f, 11, 84.f, sf::Color(230, 220, 200), true);
        const float tx = r.left + 96.f, tw = r.width - 104.f;
        drawTextFit(window, T(st.name), tx, r.top + 4.f, 16, tw, st.deathColor);
        drawTextFit(window, T(BESTIARY_NOTES[i]), tx, r.top + 24.f, 11, tw, sf::Color(170, 160, 150));
        drawTextFit(window, F("Weak: {0}", elems(st.weak)) + "   " + F("Resists: {0}", elems(st.resist)), tx, r.top + 40.f, 11, tw,
                    sf::Color(150, 215, 160));
        drawWrappedFit(window, T(BESTIARY_TACTICS[i]), tx, r.top + 56.f, 12, tw, r.height - 58.f, sf::Color(225, 212, 190));
    }
}

// Hero builds: for every class, the attributes to raise and a short tip on its skills and perks.
struct BuildTip { Attr first, second, third; const char* tip; };
const BuildTip BUILD_TIPS[CLASS_COUNT] = {
    {STR, CON, ATTR_COUNT, "Shield Bash makes Power Strike stun. Defend before heavy hits."},
    {DEX, CON, ATTR_COUNT, "Venom Arrow first, then Volley. Hunter's Mark hurts poisoned foes more."},
    {STR, CON, ATTR_COUNT, "Low HP gives Rage. Bloodlust heals with Frenzy; Undying saves you once."},
    {INT, CON, ATTR_COUNT, "Fireball for groups. Frost Lance freezes big hitters."},
    {DEX, CON, ATTR_COUNT, "Poison or stun first: Backstab hits them for 2.5x. Smoke Bomb saves you."},
    {INT, STR, CON, "Divine Shield first: Holy Smite then hits 1.9x and heals you."},
    {DEX, CON, ATTR_COUNT, "Still Mind, then Iaijutsu, for a sure critical. Precision adds crit."},
    {STR, CON, ATTR_COUNT, "Pierces armor: great on tough foes. Sweeping Lance clears groups."},
    {STR, INT, CON, "Runic Ward first: Arcane Edge hits 1.95x with a barrier."},
    {DEX, CON, ATTR_COUNT, "Attack for Tiger, Defend for Crane. Flowing Counter punishes big hits."},
    {INT, CON, ATTR_COUNT, "Grave Touch marks foes for Bones. Skeletons grow with Magic Power."},
    {STR, CON, ATTR_COUNT, "Attack builds Strike runes, Defend builds Guard runes. Spend them in pairs."},
    {INT, CON, DEX, "Weakened common monsters can join your pack. Keep a free companion slot for Tame; Pack Command strengthens their next attack."},
};
// A longer guide for each class (Hero builds pages).
const char* const BUILD_GUIDES[CLASS_COUNT] = {
    "A safe start. Power Strike can stun, so use it on the strongest foe. Defend on warned heavy hits (blocks 80%). Rally heals and cures poison or burn.",
    "Starts with Venom Arrow, then Volley for groups. Dexterity raises damage and crit. Hunter's Mark makes poisoned foes take more damage.",
    "Gets stronger at low HP (Rage). Frenzy costs HP but hits very hard. War Cry weakens the biggest hitter. Undying saves you once.",
    "Fireball for groups, Frost Lance to freeze a big hitter. Low HP: raise Constitution early and kill healers first.",
    "Poison, stun or freeze a foe first: Backstab then hits it for 2.5x. Smoke Bomb makes foes miss most attacks for 2 turns.",
    "Use Divine Shield first: Holy Smite then hits 1.9x and heals you. Very strong against undead and demons.",
    "Use Still Mind, then Iaijutsu, for a sure critical hit. Precision perks add more crit. Good against single bosses.",
    "Skewer pierces armor: great on Golems and Titans. Sweeping Lance hits every foe in a group.",
    "Runic Ward gives a barrier; Arcane Edge then hits 1.95x. Mixes Strength and Intelligence.",
    "Attack to enter Tiger stance (more damage), Defend for Crane (more defense). Flowing Counter punishes warned big hits.",
    "Grave Touch marks foes; marked kills give Bone charges. Spend them on skeletons or Bone Ward. Skeletons grow with Magic Power.",
    "Attacks build Strike runes, Defend builds Guard runes. Rune Break spends Strike runes, Mirror Sigil spends Guard runes.",
    "Tame weakened Slimes, Bats, Skeletons or Lizards. Your two companion slots are shared with hired mercenaries. Rest revives fallen pets; a potion can revive one in battle.",
};

// Awakened builds (Records): the awakened perk to take at levels 3, 6 and 9, and how to play.
struct AwakeBuild { int pick[3]; const char* guide; };
const AwakeBuild AWAKE_BUILDS[CLASS_COUNT] = {
    {{1, 0, 1}, "Power Strike always stuns: open with it on the biggest hitter. Crushing Blow makes it hit hard too, and Headsman finishes weak foes."},
    {{1, 1, 1}, "Volley fires 2 more arrows and the Venom Arrow poison spreads to every foe. Quick Draw readies skills a turn sooner; Deadeye adds crit damage."},
    {{1, 0, 1}, "Frenzy costs half the HP and always heals you, so use it often. Blood Hunger and Carnage keep you alive at low HP, where Rage hits hardest."},
    {{1, 0, 1}, "Fireball burns every foe and Frost Lance always freezes. Clear Mind cuts mana costs so you can cast nearly every turn."},
    {{1, 1, 1}, "Backstab always hits as if the foe were helpless. Ambush makes the first hit huge, and the poison smoke softens the rest of the group."},
    {{1, 1, 0}, "Holy Smite hits every foe and Divine Shield also heals. Aegis of Dawn starts each fight shielded; Retribution punishes big hitters."},
    {{1, 1, 1}, "Iaijutsu cuts twice. Swift Draw readies it a turn sooner, and Bushido crits plus Final Cut finish bosses fast."},
    {{1, 1, 1}, "Skewer ignores half the armor and Sweeping Lance weakens every foe it hits. Charge opens each fight with a big blow."},
    {{1, 1, 1}, "Arcane Edge leaves a small shield and Runic Ward cures ailments. Mana Blade powers your basic attacks between casts."},
    {{1, 1, 1}, "Palm Strike weakens the foe in any stance and Flowing Counter adds a shield. Iron Fist boosts basic attacks; Mirror Stance returns damage."},
    {{1, 1, 0}, "Raised skeletons stay 2 more turns. Bone Rush readies Raise Skeleton sooner, Soul Harvest heals on each kill and Bone Armor shields you."},
    {{1, 1, 1}, "Rune Break counts one extra rune. Rune Hammer boosts the attacks that build runes, and Quick Etching makes skills cheaper."},
    {{0, 1, 1}, "Your pets scale with your level. Tame weak common monsters when a slot is free, then use Pack Command to strengthen their next strike."},
};

void Game::drawAwakeBuilds() {
    drawTitle(T("AWAKENED BUILDS"), 22.f, 28, sf::Color(255, 210, 110));
    drawTextFit(window, F("Awakened heroes get +{0} to every attribute and pick an awakened perk at levels 3, 6 and 9.", AWAKEN_ATTR_BONUS),
                WIN_W / 2.f, 58.f, 13, 680.f, sf::Color(200, 190, 170), true);
    const bool wasAwakened = g_heroAwakened;
    for (int k = 0; k < REC_PER_PAGE; ++k) {
        const int i = (recPage - 1 - BESTIARY_PAGES - BUILD_PAGES) * REC_PER_PAGE + k;
        if (i >= CLASS_COUNT) break;
        const ClassStats& c = CLASSES[i];
        const BuildTip& b = BUILD_TIPS[i];
        const AwakeBuild& a = AWAKE_BUILDS[i];
        const bool awake = profile.awakened >> i & 1u;
        const sf::FloatRect r = recCard(k);
        drawCard(window, r, false, true, awake ? sf::Color(235, 190, 90) : sf::Color(120, 100, 70));
        RS rs;
        rs.transform.translate(r.left + 42.f, r.top + 58.f).scale(1.5f, 1.5f);
        g_heroAwakened = awake;
        drawHeroSprite(window, rs, static_cast<ClassType>(i), 0.f, false, time + i);
        g_heroAwakened = wasAwakened;
        const float tx = r.left + 86.f, tw = r.width - 94.f;
        drawTextFit(window, awake ? std::string(T(c.name)) : F("{0} (not awakened)", T(c.name)), tx, r.top + 4.f, 15, tw,
                    awake ? sf::Color(255, 215, 120) : sf::Color(190, 170, 140));
        std::string stats = std::string(T(ATTR_SHORT[b.first])) + " > " + T(ATTR_SHORT[b.second]);
        if (b.third != ATTR_COUNT) stats += std::string(" > ") + T(ATTR_SHORT[b.third]);
        drawTextFit(window, F("Raise: {0}", stats), tx, r.top + 23.f, 12, tw, sf::Color(140, 220, 150));
        std::string perks;
        for (int t = 0; t < 3; ++t) {
            if (t) perks += " > ";
            perks += T(AWAKE_PERKS[i][t][a.pick[t]].name);
        }
        const std::string perkLine = F("Perks: {0}", perks);
        float guideY = 56.f;
        if (textWidth(perkLine, 10) <= tw) drawTextFit(window, perkLine, tx, r.top + 39.f, 12, tw, sf::Color(255, 205, 120));
        else {   // long names (some languages): two lines
            drawWrapped(window, perkLine, tx, r.top + 38.f, 11, tw, 12.f, sf::Color(255, 205, 120), 2);
            guideY = 64.f;
        }
        drawWrappedFit(window, T(a.guide), tx, r.top + guideY, 12, tw, r.height - guideY - 2.f, sf::Color(205, 195, 180));
    }
}

void Game::drawBuildTips() {
    drawTitle(T("HERO BUILDS"), 22.f, 28, sf::Color(235, 190, 90));
    drawTextFit(window, F("{0} attribute points per level. Skill upgrades at levels 3, 6 and 9.", POINTS_PER_LEVEL), WIN_W / 2.f, 52.f, 13, 680.f,
                sf::Color(200, 190, 170), true);
    drawTextFit(window, T("Veteran Trial (Curse 8+): 3 attribute points per level from level 10."), WIN_W / 2.f, 65.f, 10, 680.f,
                sf::Color(200, 190, 170), true);
    for (int k = 0; k < REC_PER_PAGE; ++k) {
        const int i = (recPage - 1 - BESTIARY_PAGES) * REC_PER_PAGE + k;
        if (i >= CLASS_COUNT) break;
        const ClassStats& c = CLASSES[i];
        const BuildTip& b = BUILD_TIPS[i];
        const bool open = classUnlocked(i);
        const sf::FloatRect r = recCard(k);
        drawCard(window, r, false, open, open ? c.color : sf::Color(80, 70, 60));
        RS rs;
        rs.transform.translate(r.left + 42.f, r.top + 58.f).scale(1.5f, 1.5f);
        if (!open) g_alpha = 0.45f;
        drawHeroSprite(window, rs, static_cast<ClassType>(i), 0.f, false, time + i);
        g_alpha = 1.f;
        const float tx = r.left + 86.f, tw = r.width - 94.f;
        drawTextFit(window, T(c.name), tx, r.top + 4.f, 16, tw, open ? c.color : sf::Color(150, 140, 130));
        std::string stats = std::string(T(ATTR_SHORT[b.first])) + " > " + T(ATTR_SHORT[b.second]);
        if (b.third != ATTR_COUNT) stats += std::string(" > ") + T(ATTR_SHORT[b.third]);
        drawTextFit(window, F("Raise: {0}", stats), tx, r.top + 25.f, 12, tw, sf::Color(140, 220, 150));
        drawWrappedFit(window, T(BUILD_GUIDES[i]), tx, r.top + 43.f, 12, tw, r.height - 45.f, sf::Color(205, 195, 180));
    }
}

void Game::drawRecords() {
    drawBackdrop();
    drawPanel(window, {30.f, 14.f, 740.f, 498.f});
    const int next = (recPage + 1) % REC_PAGES;
    drawButton(window, REC_PAGE, next == 0 ? T("Records") : next == 1 ? T("Bestiary") : next == 1 + BESTIARY_PAGES ? T("Hero builds")
               : next == 1 + BESTIARY_PAGES + BUILD_PAGES ? T("Awakened builds") : T("Next page"), focused(W_REC_PAGE));
    if (recPage > 0) {
        const bool awakePage = recPage > BESTIARY_PAGES + BUILD_PAGES;
        if (awakePage) drawAwakeBuilds();
        else if (recPage > BESTIARY_PAGES) drawBuildTips();
        else drawBestiary();
        drawText(window, F("Page {0} / {1}", awakePage ? recPage - BESTIARY_PAGES - BUILD_PAGES : recPage > BESTIARY_PAGES ? recPage - BESTIARY_PAGES : recPage,
                           awakePage ? AWAKE_BUILD_PAGES : recPage > BESTIARY_PAGES ? BUILD_PAGES : BESTIARY_PAGES), WIN_W / 2.f, 444.f, 12, sf::Color(190, 175, 150), true);
        drawButton(window, REC_BACK, T("Back"), focused(W_REC_BACK));
        return;
    }
    drawTitle(T("RECORDS"), 22.f, 28, sf::Color(235, 190, 90));
    // achievements, two columns
    drawText(window, T("Achievements"), 50.f, 64.f, 16, sf::Color(230, 190, 90));
    for (int i = 0; i < ACH_DAILY; ++i) {
        const bool got = profile.ach >> i & 1u;
        const float x = 50.f + (i % 2) * 190.f, y = 88.f + (i / 2) * 53.f;
        const sf::FloatRect r(x, y, 183.f, 50.f);
        drawCard(window, r, false, true, got ? sf::Color(220, 180, 80) : sf::Color(80, 70, 60));
        drawTextFit(window, T(ACHIEVEMENTS[i].name), x + 8.f, y + 3.f, 13, r.width - 16.f,
                    got ? sf::Color(255, 215, 100) : sf::Color(130, 125, 120));
        drawWrappedFit(window, T(ACHIEVEMENTS[i].desc), x + 8.f, y + 17.f, 11, r.width - 16.f, 33.f,
                       got ? sf::Color(210, 200, 185) : sf::Color(170, 161, 151));
    }
    // high scores
    drawText(window, T("High scores"), 442.f, 64.f, 16, sf::Color(230, 190, 90));
    if (profile.scores.empty())
        drawText(window, T("No runs yet."), 442.f, 92.f, 13, sf::Color(150, 145, 140));
    for (int i = 0; i < static_cast<int>(profile.scores.size()); ++i) {
        const ScoreEntry& s = profile.scores[i];
        const float y = 90.f + i * 40.f;
        drawText(window, std::to_string(i + 1) + ".", 442.f, y, 15, sf::Color(200, 190, 170));
        drawText(window, std::to_string(s.score), 468.f, y, 15, s.won ? sf::Color(255, 215, 90) : sf::Color::White);
        const std::string line = std::string(T(CLASSES[s.cls].name)) + "  " + F("Lv {0}", s.level) + "  " +
                                 F("Depth {0}", s.depth) + "  " + diffLabel(s.diff, s.curse) + "  " + T(MODE_NAMES[s.mode]) +
                                 (s.won ? std::string("  ") + T("WON") : "");
        drawTextFit(window, line, 468.f, y + 18.f, 11, 278.f, sf::Color(170, 165, 155));
    }
    drawText(window, F("Elite monsters defeated: {0}", profile.eliteKills), 442.f, 420.f, 12, sf::Color(170, 165, 155));
    if (profile.curseUnlocked > 0)
        drawText(window, F("Highest curse unlocked: {0} / {1}", profile.curseUnlocked, MAX_CURSE), 442.f, 438.f, 12,
                 sf::Color(200, 140, 255));
    drawButton(window, REC_BACK, T("Back"), focused(W_REC_BACK));
}

// Short "+3 Attack, +5% Crit" summary of an item.
static std::string itemStats(const Item& it) {
    std::string s;
    for (int k = 0; k < STAT_COUNT; ++k) {
        if (!it.stat[k]) continue;
        if (!s.empty()) s += ", ";
        s += "+" + std::to_string(it.stat[k]) + (k == ST_CRIT || k == ST_DODGE ? "% " : " ") + T(STAT_NAMES[k]);
    }
    return s;
}

void Game::drawItemCard(const Item& it, sf::FloatRect r, bool focus, const Item* compare) {
    drawCard(window, r, focus, true, it.valid() ? shade(RARITY_COLORS[it.rarity], -60) : sf::Color(80, 70, 60));
    if (!it.valid()) {
        drawText(window, T("(empty)"), r.left + r.width / 2.f, r.top + r.height / 2.f - 9.f, 13, sf::Color(120, 115, 110), true);
        return;
    }
    const sf::Color rc = RARITY_COLORS[it.rarity];
    const ArtPic* ic = g_art.iconPic(itemIcon(it));
    if (ic) drawIcon(window, *ic, {r.left + r.width - 15.f, r.top + 13.f}, 22.f);
    drawTextFit(window, T(itemName(it)), r.left + 8.f, r.top + 4.f, 14, r.width - (ic ? 36.f : 16.f), rc);
    int line = 0;
    for (int k = 0; k < STAT_COUNT && line < 4; ++k) {
        if (!it.stat[k]) continue;
        const int diffv = compare && compare->valid() ? it.stat[k] - compare->stat[k] : 0;
        std::string s = "+" + std::to_string(it.stat[k]) + (k == ST_CRIT || k == ST_DODGE ? "% " : " ") + T(STAT_NAMES[k]);
        const float y = r.top + 22.f + (line / 2) * 15.f;
        const float x = r.left + 8.f + (line % 2) * (r.width / 2.f - 4.f);
        drawTextFit(window, s, x, y, 11, r.width / 2.f - 10.f,
                    compare && compare->valid() ? (diffv > 0 ? sf::Color(130, 255, 140) : diffv < 0 ? sf::Color(255, 140, 120)
                                                                                                    : sf::Color(220, 215, 205))
                                                : sf::Color(220, 215, 205));
        ++line;
    }
    (void)compare;
}

// Floating panel next to an item: full stats and how it compares with what is equipped.
void Game::drawItemTooltip(const Item& it, float x, float y, const Item* compare) {
    if (!it.valid()) return;
    const float w = 250.f, h = 140.f;
    x = std::clamp(x, 10.f, WIN_W - w - 10.f);
    y = std::clamp(y, 10.f, WIN_H - h - 10.f);
    drawPanel(window, {x, y, w, h}, sf::Color(20, 16, 20, 245), RARITY_COLORS[it.rarity]);
    drawTextFit(window, T(itemName(it)), x + 10.f, y + 8.f, 15, w - 20.f, RARITY_COLORS[it.rarity]);
    drawText(window, F("{0} {1}", T(RARITY_NAMES[it.rarity]), T(SLOT_NAMES[it.slot])), x + 10.f, y + 28.f, 11,
             sf::Color(170, 165, 155));
    float ly = y + 46.f;
    const GlossaryTerm* glossary = nullptr;
    for (int k = 0; k < STAT_COUNT; ++k) {
        const int cur = compare && compare->valid() ? compare->stat[k] : 0;
        if (!it.stat[k] && !cur) continue;
        if (const auto* term = drawGlossary(window, T(STAT_NAMES[k]), {x + 10.f, ly, 130.f, 15.f}, 12, mouse(),
                                             true))
            glossary = term;
        drawText(window, std::to_string(it.stat[k]), x + 150.f, ly, 12, sf::Color::White);
        const int d = it.stat[k] - cur;
        if (compare && d != 0)
            drawText(window, (d > 0 ? "+" : "") + std::to_string(d), x + 190.f, ly, 12,
                     d > 0 ? sf::Color(130, 255, 140) : sf::Color(255, 130, 110));
        ly += 15.f;
        if (ly > y + h - 22.f) break;
    }
    drawText(window, F("Value: {0} gold", itemValue(it)), x + 10.f, y + h - 20.f, 11, sf::Color(255, 215, 80));
    if (glossary) {
        const float hintY = y >= 35.f ? y - 25.f : y + h + 3.f;
        drawPanel(window, {x, hintY, w, 22.f});
        drawTextFit(window, glossaryExplanation(*glossary), x + 8.f, hintY + 3.f, 11, w - 16.f, UI_HELP_COLOR);
    }
}

void Game::drawCharacter() {
    drawExploration();
    drawHUD();
    dimScreen(150);
    const sf::FloatRect P = CHAR_PANEL;
    drawPanel(window, P, sf::Color(26, 20, 24, 245));
    drawTitle(charLevelUp ? T("LEVEL UP!") : T("CHARACTER"), P.top + 8.f, 26, sf::Color(255, 210, 90));
    const char* tabs[3] = {"Attributes", "Equipment", "Skills"};
    for (int i = 0; i < 3; ++i) {
        const sf::FloatRect r = charTabRect(i);
        const bool sel = charTab == i;
        drawButton(window, r, T(tabs[i]), focused(W_TAB + i) || sel, true, "", 14);
        if (sel) window.draw(rect({r.width - 10.f, 3.f}, sf::Color(255, 215, 120), {r.left + r.width / 2.f, r.top + r.height + 3.f}));
    }
    drawTextRight(window, std::string(T(info().name)) + "  " + F("Lv {0}", hero.level), P.left + P.width - 24.f, P.top + 62.f,
                  15, info().color);
    const bool mage = info().usesMana;

    if (charTab == 0) {
        const int left = hero.statPoints - pendingTotal();
        drawText(window, F("Points to spend: {0}", left), P.left + 24.f, P.top + 86.f, 15,
                 left > 0 ? sf::Color(255, 215, 90) : sf::Color(170, 165, 160));
        const bool dexW = info().dexWeapon;
        const std::string effects[ATTR_COUNT] = {
            dexW ? T("+1 Attack") : T("+2 Attack"),
            dexW ? T("+2 Attack, +1% crit, +0.5% dodge") : T("+0.5 Attack, +1% crit, +0.5% dodge"),
            mage ? T("+2 Magic, +5 Mana, +0.5 Magic Res") : T("+2 Magic, +0.5 Magic Res"),
            mage ? T("+8 HP, +0.5 Defense") : T("+8 HP, +3 Stamina, +0.5 Defense")};
        for (int i = 0; i < ATTR_COUNT; ++i) {
            const float y = charMinus(i).top;
            drawText(window, T(ATTR_NAMES[i]), P.left + 24.f, y - 2.f, 17, sf::Color(235, 225, 210));
            drawTextFit(window, effects[i], P.left + 24.f, y + 20.f, 11, 300.f, sf::Color(165, 160, 150));
            drawButton(window, charMinus(i), "-", focused(W_MINUS + i), pending[i] > 0, "", 22);
            const int v = hero.attr[i] + pending[i];
            drawText(window, std::to_string(v), charMinus(i).left + 57.f, y + 5.f, 20,
                     pending[i] > 0 ? sf::Color(120, 255, 140) : sf::Color::White, true);
            drawButton(window, charPlus(i), "+", focused(W_PLUS + i), left > 0, "", 22);
        }
        Hero preview = hero;
        for (int i = 0; i < ATTR_COUNT; ++i) preview.attr[i] += pending[i];
        deriveStats(preview);
        const float cx = 520.f;
        drawText(window, T("Stats"), cx, P.top + 86.f, 15, sf::Color(230, 190, 90));
        struct Row { const char* name; int now, next; const char* suffix; };
        const Row rows[] = {
            {"Health", hero.maxHp, preview.maxHp, ""},
            {mage ? "Mana" : "Stamina", hero.maxMp, preview.maxMp, ""},
            {"Attack Power", hero.atk, preview.atk, ""},
            {"Magic Power", hero.mag, preview.mag, ""},
            {"Defense", hero.def, preview.def, ""},
            {"Magic Res", hero.mr, preview.mr, ""},
            {"Crit", hero.crit, preview.crit, "%"},
            {"Dodge", hero.dodge, preview.dodge, "%"},
        };
        float ry = P.top + 112.f;
        for (const Row& r : rows) {
            drawTextFit(window, T(r.name), cx, ry, 13, 115.f, sf::Color(190, 185, 175));
            drawText(window, std::to_string(r.next) + r.suffix, cx + 122.f, ry, 13,
                     r.next > r.now ? sf::Color(120, 255, 140) : sf::Color::White);
            if (r.next > r.now) drawText(window, "+" + std::to_string(r.next - r.now), cx + 162.f, ry, 12, sf::Color(120, 255, 140));
            ry += 24.f;
        }
        drawText(window, F("Gold: {0}", hero.gold), cx, ry + 8.f, 13, sf::Color(255, 215, 80));
        drawButton(window, CHAR_RESET, T("Undo"), focused(W_CH_RESET), pendingTotal() > 0, "", 14);
        drawButton(window, CHAR_OK, pendingTotal() > 0 ? T("Confirm") : T("Close"), focused(W_CH_OK), true, "", 14);
    } else if (charTab == 1) {
        for (int s = 0; s < SLOT_COUNT; ++s) {
            const sf::FloatRect r = equipRect(s);
            drawText(window, T(SLOT_NAMES[s]), r.left, r.top - 14.f, 11, sf::Color(200, 170, 110));
            drawItemCard(hero.equip[s], {r.left, r.top, r.width, r.height - 8.f}, focused(W_EQUIP + s), nullptr);
        }
        drawText(window, F("Bag ({0}/{1})", static_cast<int>(hero.bag.size()), BAG_SIZE), 380.f, 82.f, 13, sf::Color(200, 170, 110));
        for (int i = 0; i < BAG_SIZE; ++i) {
            const sf::FloatRect r = bagRect(i);
            if (i < static_cast<int>(hero.bag.size()))
                drawItemCard(hero.bag[i], r, focused(W_BAG + i), &hero.equip[hero.bag[i].slot]);
            else
                drawCard(window, r, false, true, sf::Color(60, 52, 45));
        }
        const bool tip = (focusId >= W_BAG && focusId < W_BAG + static_cast<int>(hero.bag.size())) ||
                         (focusId >= W_EQUIP && focusId < W_EQUIP + SLOT_COUNT && hero.equip[focusId - W_EQUIP].valid());
        if (!tip) {
            drawWrapped(window, T("Click or Enter: equip.  Right-click or Delete: drop.  Green stats are better than what you wear."),
                        60.f, 370.f, 11, 300.f, 14.f, sf::Color(160, 155, 150), 3);
            drawText(window, F("Potions {0}   Ethers {1}   Bombs {2}", hero.cons[C_POTION], hero.cons[C_ETHER], hero.cons[C_BOMB]),
                     60.f, 420.f, 12, sf::Color(220, 215, 205));
        }
        // drink a potion without leaving the screen; HP is shown on the button's left
        const bool canDrink = hero.cons[C_POTION] > 0 && hero.hp < hero.maxHp;
        drawButton(window, CHAR_POTION, F("Drink Potion ({0})", hero.cons[C_POTION]), focused(W_CH_POTION), canDrink, "", 14);
        drawTextRight(window, F("HP {0}/{1}", hero.hp, hero.maxHp), CHAR_POTION.left - 10.f, CHAR_POTION.top + 9.f, 15,
                      hero.hp < hero.maxHp ? sf::Color(255, 140, 120) : sf::Color(120, 255, 140));
        if (profile.barUnlocked && !kingActive)
            drawButton(window, CHAR_STASH, stashSend ? F("Send to bar: ON ({0}/{1})", stashCount(), stashSlots())
                                                     : F("Send to bar: off ({0}/{1})", stashCount(), stashSlots()),
                       focused(W_CH_STASH) || stashSend, true, "", 12);
        drawButton(window, CHAR_CLOSE, T("Close"), focused(W_CH_OK), true, "", 14);
        if (focusId >= W_BAG && focusId < W_BAG + static_cast<int>(hero.bag.size())) {
            const Item& it = hero.bag[focusId - W_BAG];
            drawItemTooltip(it, 60.f, 362.f, &hero.equip[it.slot]);
        } else if (focusId >= W_EQUIP && focusId < W_EQUIP + SLOT_COUNT) {
            drawItemTooltip(hero.equip[focusId - W_EQUIP], 60.f, 362.f, nullptr);
        }
    } else {
        const float physCrit = heroCritMultiplier(false);
        const int hybridPower = (heroAttackPower() + heroSpellPower()) / 2;
        const std::string power = hero.cls == ClassType::Paladin || hero.cls == ClassType::Spellblade
            ? F("Attack {0}  /  Magic {1}  /  Hybrid {2}", heroAttackPower(), heroSpellPower(), hybridPower)
            : F("Attack {0}  /  Magic {1}", heroAttackPower(), heroSpellPower());
        const std::string crit = F("{0}% crit chance  /  {1}% physical, 150% magic crit damage",
                                   hero.crit, static_cast<int>(std::round(physCrit * 100.f)));
        drawTextFit(window, power + "    " + crit, 60.f, 186.f, 11, 680.f, sf::Color(180, 174, 163));   // above the "Level 3" label
        for (int i = 0; i < 2; ++i) {
            const SkillDef& sk = info().skills[i];
            const float y = 89.f + i * 48.f;
            drawText(window, T(sk.name), 60.f, y, 15, sf::Color(255, 215, 140));
            drawText(window, F("({0} {1}, cooldown {2})", skillCost(i), T(resName()), skillCooldown(i)), 62.f + textWidth(T(sk.name), 15) + 8.f,
                     y + 2.f, 11, sf::Color(170, 165, 155));
            drawWrapped(window, T(sk.desc), 60.f, y + 20.f, 12, 680.f, 13.f, sf::Color(215, 210, 200), 2);
        }
        for (int t = 0; t < PERK_TIERS; ++t) {
            const std::string lvl = F("Level {0}", PERK_LEVELS[t]);
            drawText(window, lvl, 60.f, perkViewRect(t, 0).top - 14.f, 11, sf::Color(200, 170, 110));
            if (awakeActive()) {   // this tier's awakened perk (or the two options), next to the level label
                const float ax = 60.f + textWidth(lvl, 11) + 14.f;
                const int ch = hero.aperk[t];
                const std::string line = ch >= 0 ? F("Awakened perk: {0}", awakePerkText(t, ch))
                                                 : F("Awakened perk: {0} or {1}", T(AWAKE_PERKS[static_cast<int>(hero.cls)][t][0].name),
                                                     T(AWAKE_PERKS[static_cast<int>(hero.cls)][t][1].name));
                drawTextFit(window, line, ax, perkViewRect(t, 0).top - 14.f, 11, 740.f - ax,
                            ch >= 0 ? sf::Color(255, 215, 110) : sf::Color(150, 130, 90));
            }
            for (int c = 0; c < 2; ++c) {
                const sf::FloatRect r = perkViewRect(t, c);
                const bool chosen = hero.perk[t] == c;
                const bool locked = hero.perk[t] < 0;
                drawCard(window, r, focused(W_PERKVIEW + t * 2 + c), true,
                         chosen ? sf::Color(255, 210, 90) : sf::Color(80, 70, 60));
                const PerkDef& p = info().perks[t][c];
                drawTextFit(window, T(p.name), r.left + 10.f, r.top + 6.f, 14, r.width - 20.f,
                            chosen ? sf::Color(255, 215, 100) : locked ? sf::Color(200, 190, 175) : sf::Color(120, 115, 110));
                drawWrapped(window, T(p.desc), r.left + 10.f, r.top + 26.f, 11, r.width - 20.f, 13.f,
                            chosen || locked ? sf::Color(200, 195, 185) : sf::Color(110, 105, 100), 3);
            }
        }
        drawWrapped(window, std::string(T("Passive")) + ": " + T(info().passive), 60.f, 456.f, 11, CHAR_CLOSE.left - 72.f, 13.f,
                    sf::Color(170, 165, 155), 3);   // long passives wrap instead of running under Close
        drawButton(window, CHAR_CLOSE, T("Close"), focused(W_CH_OK), true, "", 14);
    }
}

void Game::drawPerkChoice() {
    drawExploration();
    drawHUD();
    dimScreen(170);
    if (perkAwake) {   // the awakened perk for this tier, picked after the normal one
        drawTitle(T("AWAKENED PERK"), 60.f, 32, sf::Color(255, 225, 120));
        drawText(window, F("Level {0}: your awakened power grows. Choose one perk.", PERK_LEVELS[perkTier]), WIN_W / 2.f, 110.f, 15,
                 sf::Color(230, 215, 170), true);
    } else {
        drawTitle(T("SKILL UPGRADE"), 60.f, 32, sf::Color(255, 210, 90));
        drawText(window, F("Level {0}: choose one upgrade. The choice is permanent.", PERK_LEVELS[perkTier]), WIN_W / 2.f, 110.f, 15,
                 sf::Color(210, 200, 185), true);
    }
    for (int c = 0; c < 2; ++c) {
        const sf::FloatRect r = perkCard(c);
        const bool foc = focused(W_PERK + c);
        drawCard(window, r, foc, true, perkAwake ? sf::Color(255, 215, 110) : sf::Color(200, 160, 80));
        std::string name, desc;
        if (perkAwake) {
            const std::string full = awakePerkText(perkTier, c);
            const std::size_t cut = full.find(" - ");
            name = full.substr(0, cut);
            desc = cut == std::string::npos ? std::string() : full.substr(cut + 3);
        } else {
            name = T(info().perks[perkTier][c].name);
            desc = T(info().perks[perkTier][c].desc);
        }
        RS rs;
        rs.transform.translate(r.left + r.width / 2.f, r.top + 60.f).scale(1.6f, 1.6f);
        g_heroSkillPose = c == 1;
        drawHeroSprite(window, rs, hero.cls, 0.f, false, time + c, false, c == 0 ? Pose::Swing : Pose::Cast,
                       foc ? std::fmod(time, 1.f) : 0.f);
        drawTextFit(window, std::to_string(c + 1) + ") " + name, r.left + r.width / 2.f, r.top + 110.f, 20, r.width - 20.f,
                    foc ? sf::Color(255, 220, 120) : sf::Color(240, 220, 180), true);
        g_heroSkillPose = false;
        const auto* term = drawGlossary(window, desc, {r.left + 18.f, r.top + 145.f, r.width - 36.f, 57.f},
                                        14, mouse(), keyboardNav && foc);
        if (term) drawTextFit(window, glossaryExplanation(*term), r.left + 18.f, r.top + 207.f, 11,
                              r.width - 36.f, UI_HELP_COLOR);
    }
    if (!perkAwake && awakePerkPending(perkTier)) {   // tell awakened heroes a second pick follows
        sf::RectangleShape plate({720.f, 28.f});
        plate.setPosition(WIN_W / 2.f - 360.f, 397.f);
        plate.setFillColor(sf::Color(20, 14, 10, 230));
        plate.setOutlineThickness(1.f);
        plate.setOutlineColor(sf::Color(200, 160, 80));
        window.draw(plate);
        drawTextFit(window, T("Next: choose your awakened perk."), WIN_W / 2.f, 402.f, 16, 700.f, sf::Color(255, 215, 110), true);
    }
}

// Little symbols for the map's room types.
void Game::drawNodeIcon(NodeType t, sf::Vector2f c, float s, bool lit) {
    RS rs;
    rs.transform.translate(c).scale(s, s);
    const sf::Color glow = lit ? sf::Color(255, 210, 120, 60) : sf::Color(255, 210, 120, 20);
    window.draw(circ(22.f, glow, {0.f, 0.f}), RS(sf::BlendAdd).transform * rs.transform);
    if (t == NodeType::Cursed) {
        // the elite icon, bathed in purple curse light
        window.draw(circ(26.f, sf::Color(170, 70, 255, lit ? 90 : 40), {0.f, 0.f}), RS(sf::BlendAdd).transform * rs.transform);
        if (const ArtPic* p = g_art.nodePic(NodeType::Elite)) {
            drawIcon(window, *p, c, 46.f * s, lit ? sf::Color(225, 160, 255) : sf::Color(175, 130, 205));
            return;
        }
    }
    if (const ArtPic* p = g_art.nodePic(t)) {
        drawIcon(window, *p, c, 46.f * s, lit ? sf::Color::White : sf::Color(200, 195, 190));
        return;
    }
    switch (t) {
        case NodeType::Fight:
            window.draw(seg({-12.f, 12.f}, {12.f, -12.f}, 3.f, sf::Color(220, 220, 230)), rs);
            window.draw(seg({12.f, 12.f}, {-12.f, -12.f}, 3.f, sf::Color(220, 220, 230)), rs);
            window.draw(seg({-14.f, 6.f}, {-6.f, 14.f}, 3.f, sf::Color(150, 100, 50)), rs);
            window.draw(seg({14.f, 6.f}, {6.f, 14.f}, 3.f, sf::Color(150, 100, 50)), rs);
            break;
        case NodeType::Elite:
        case NodeType::Cursed: {
            RS r2 = rs;
            r2.transform.scale(0.8f, 0.8f);
            drawEnemySprite(window, r2, EnemyKind::Skeleton, time, false);
            window.draw(poly({{-10.f, -22.f}, {-6.f, -30.f}, {0.f, -24.f}, {6.f, -30.f}, {10.f, -22.f}}, sf::Color(255, 200, 60)), rs);
            break;
        }
        case NodeType::Shop: {
            RS r2 = rs;
            r2.transform.scale(-0.8f, 0.8f);
            drawMerchant(window, r2, time);
            break;
        }
        case NodeType::Rest: {
            RS r2 = rs;
            r2.transform.translate(0.f, 6.f);
            drawCampfire(window, r2, time, false);
            break;
        }
        case NodeType::Treasure: {
            drawChest(window, rs, time, false);
            break;
        }
        case NodeType::Altar:
            drawCursedAltar(window, rs, time, false);
            break;
        case NodeType::Mystery:
            drawText(window, "?", c.x, c.y - 18.f * s, static_cast<unsigned>(29.f * s), sf::Color(209, 165, 255), true);
            break;
        case NodeType::Passage:
            window.draw(poly({{-13.f, 14.f}, {-13.f, -4.f}, {-6.f, -15.f}, {6.f, -15.f}, {13.f, -4.f}, {13.f, 14.f}},
                             sf::Color(71, 45, 87), sf::Color(179, 130, 207), 2.f), rs);
            break;
        case NodeType::Boss: {
            RS r2 = rs;
            r2.transform.scale(0.7f, 0.7f);
            drawEnemySprite(window, r2, bossAtDepth(depth + 1), time, false);
            break;
        }
    }
}

void Game::drawMap() {
    drawBackdrop();
    drawTitle(F("Depth {0}", depth + 1), 26.f, 32, sf::Color(235, 190, 90));
    drawText(window, T("Choose your path"), WIN_W / 2.f, 72.f, 16, sf::Color(200, 195, 190), true);
    // the path so far, as a line of small icons
    const int shown = std::min(static_cast<int>(path.size()), 12);
    const int first = static_cast<int>(path.size()) - shown;
    const float spacing = 52.f, x0 = WIN_W / 2.f - (shown - 1) * spacing / 2.f;
    for (int i = 0; i < shown; ++i) {
        const sf::Vector2f c(x0 + i * spacing, 140.f);
        if (i > 0) window.draw(seg(c - sf::Vector2f(spacing - 14.f, 0.f), c - sf::Vector2f(14.f, 0.f), 2.f, sf::Color(120, 95, 60)));
        window.draw(circ(14.f, sf::Color(40, 30, 28), c, sf::Color(150, 115, 65), 1.5f));
        drawNodeIcon(static_cast<NodeType>(path[first + i]), c, 0.5f, false);
    }
    if (shown > 0) {
        const sf::Vector2f last(x0 + (shown - 1) * spacing, 160.f);
        window.draw(poly({last, last + sf::Vector2f(-6.f, 10.f), last + sf::Vector2f(6.f, 10.f)}, sf::Color(255, 215, 120)));
    }
    const int n = static_cast<int>(options.size());
    for (int i = 0; i < n; ++i) {
        const sf::FloatRect r = nodeCard(i, n);
        const bool foc = focused(W_NODE + i);
        const sf::Vector2f top(r.left + r.width / 2.f, r.top);
        window.draw(seg({WIN_W / 2.f, 178.f}, top, foc ? 3.f : 2.f, foc ? sf::Color(255, 215, 120) : sf::Color(110, 85, 55)));
        const NodeType original = options[i].type;
        const NodeType t = hero.passage && (original == NodeType::Fight || original == NodeType::Elite)
                           ? NodeType::Passage : original;
        drawCard(window, r, foc, true, t == NodeType::Boss     ? sf::Color(200, 70, 60)
                                       : t == NodeType::Elite  ? sf::Color(220, 170, 60)
                                       : t == NodeType::Cursed ? sf::Color(175, 90, 235)
                                                               : sf::Color(150, 115, 65));
        drawNodeIcon(t, {r.left + r.width / 2.f, r.top + 48.f}, foc ? 1.25f + 0.05f * std::sin(time * 6.f) : 1.1f, foc);
        const bool dragonTrial = t == NodeType::Boss && hero.altarTrial == AltarTrial::Dragons &&
                                 bossAtDepth(depth + 1) == EnemyKind::Dragon;
        const char* name = dragonTrial ? "Three Red Dragons" : NODE_NAMES[static_cast<int>(t)];
        drawTextFit(window, std::to_string(i + 1) + ") " + T(name), r.left + r.width / 2.f, r.top + 86.f,
                    17, r.width - 16.f, sf::Color(255, 220, 160), true);
        drawTextFit(window, T(THEMES[options[i].theme].name), r.left + r.width / 2.f, r.top + 108.f, 11, r.width - 16.f,
                    sf::Color(170, 160, 150), true);
        const bool awakened = awakenedEncounter(t, depth + 1) > 0;
        if (awakened)
            drawTextFit(window, T("Awakened encounter"), r.left + r.width / 2.f, r.top + 9.f, 11,
                        r.width - 16.f, sf::Color(220, 156, 249), true);
        const char* desc = dragonTrial ? "Guaranteed Legendary gear if you win." : NODE_DESCS[static_cast<int>(t)];
        drawWrapped(window, T(desc), r.left + 10.f, r.top + 124.f, 10, r.width - 20.f, 12.f,
                    sf::Color(200, 195, 185), 3);
    }
    for (int next = depth + 1; next <= hero.oracleUntil; ++next) {
        std::string doors;
        for (const MapNode& door : planOptionsAt(next)) {
            if (!doors.empty()) doors += " / ";
            doors += T(NODE_NAMES[static_cast<int>(door.type)]);
        }
        drawTextFit(window, F("Depth {0}: {1}", next, doors), WIN_W / 2.f, 189.f + 20.f * (next - depth - 1), 13,
                    690.f, sf::Color(220, 168, 238), true);
    }
    drawText(window, F("HP {0}/{1}   {2} gold   Potions {3}", hero.hp, hero.maxHp, hero.gold, hero.cons[C_POTION]), WIN_W / 2.f,
             440.f, 14, sf::Color(220, 215, 205), true);
    if (!endless())
        drawText(window, F("The Demon Queen waits at depth {0}.", queenDepth()), WIN_W / 2.f, 464.f, 12, sf::Color(170, 140, 200), true);
    else
        drawText(window, F("Score so far: {0}", runScore(false)), WIN_W / 2.f, 464.f, 12, sf::Color(200, 170, 90), true);
}

void Game::drawShop() {
    drawExploration();
    drawHUD();
    dimScreen(170);
    drawPanel(window, {40.f, 14.f, 720.f, 492.f});
    drawTitle(T("MERCHANT"), 22.f, 28, sf::Color(235, 190, 90));
    if (const auto* coin = g_art.iconPic(ICON_COINBAG)) drawIcon(window, *coin, {70.f, 73.f}, 20.f);
    drawText(window, F("{0} gold", hero.gold), 86.f, 64.f, 16, sf::Color(255, 215, 80));
    for (int i = 0; i < 4 + static_cast<int>(shopItems.size()); ++i) {
        const sf::FloatRect r = shopGood(i);
        const bool foc = focused(W_BUY + i);
        std::string name, desc;
        const int price = shopPrice(i);
        sf::Color nc(240, 230, 210);
        bool sold = false;
        if (i < CONS_COUNT) {
            name = T(CONS_NAMES[i]);
            desc = i == C_POTION ? F("Heals {0} HP", potionHeal()) : i == C_ETHER ? F("Restores 30 {0}", T(resName()))
                                                                                  : F("{0} fire damage to all foes", 22 + depth * 4);
            desc += "  " + F("(you have {0})", hero.cons[i]);
        } else if (i == 3) {
            name = T("Scroll of Forgetting");
            desc = T("Get back every attribute point you spent");
            sold = shopBought[3];
        } else {
            const Item& it = shopItems[i - 4];
            name = T(itemName(it));
            desc = itemStats(it);
            nc = RARITY_COLORS[it.rarity];
            sold = shopBought[i];
        }
        const bool afford = hero.gold >= price && !sold;
        drawCard(window, r, foc, afford);
        const ArtPic* ic = g_art.iconPic(i < CONS_COUNT ? ICON_POTION + i : i == 3 ? ICON_SCROLL : itemIcon(shopItems[i - 4]));
        const float tx = ic ? 40.f : 10.f;
        if (ic) drawIcon(window, *ic, {r.left + 21.f, r.top + r.height / 2.f}, std::min(30.f, r.height - 6.f),
                         sold ? sf::Color(110, 110, 110, 160) : sf::Color::White);
        drawTextFit(window, name, r.left + tx, r.top + 4.f, 14, r.width - 80.f - tx, sold ? sf::Color(120, 115, 110) : nc);
        drawTextFit(window, desc, r.left + tx, r.top + 24.f, 11, r.width - 80.f - tx, sf::Color(190, 185, 175));
        drawTextRight(window, sold ? std::string(T("SOLD")) : F("{0} g", price), r.left + r.width - 10.f, r.top + 12.f, 15,
                      sold ? sf::Color(150, 145, 140) : afford ? sf::Color(255, 215, 80) : sf::Color(200, 100, 90));
    }
    drawText(window, F("Sell (your bag {0}/{1})", static_cast<int>(hero.bag.size()), BAG_SIZE), 420.f, 70.f, 13,
             sf::Color(200, 170, 110));
    if (hero.bag.empty()) drawText(window, T("Nothing to sell."), 420.f, 96.f, 12, sf::Color(140, 135, 130));
    for (int i = 0; i < static_cast<int>(hero.bag.size()); ++i) {
        const sf::FloatRect r = shopBag(i);
        const Item& it = hero.bag[i];
        drawCard(window, r, focused(W_SELL + i));
        drawTextFit(window, T(itemName(it)), r.left + 10.f, r.top + 3.f, 13, r.width - 80.f, RARITY_COLORS[it.rarity]);
        drawTextFit(window, itemStats(it), r.left + 10.f, r.top + 21.f, 10, r.width - 80.f, sf::Color(180, 175, 165));
        drawTextRight(window, "+" + F("{0} g", itemValue(it) * 2 / 5), r.left + r.width - 10.f, r.top + 11.f, 14,
                      sf::Color(255, 215, 80));
    }
    drawButton(window, SHOP_LEAVE, T("Leave"), focused(W_SHOP_LEAVE));
    if (focusId >= W_BUY + 4 && focusId < W_BUY + 4 + static_cast<int>(shopItems.size())) {
        const Item& it = shopItems[focusId - W_BUY - 4];
        drawItemTooltip(it, 410.f, shopGood(focusId - W_BUY).top - 20.f, &hero.equip[it.slot]);
    }
    drawTextFit(window, T("Items you buy go to your bag. Equip them from the character screen (C)."),
                60.f, 470.f, UI_HELP_SIZE, 500.f, UI_HELP_COLOR);
}

void Game::drawRest() {
    drawExploration();
    drawHUD();
    dimScreen(160);
    drawTitle(T("CAMPFIRE"), 90.f, 32, sf::Color(255, 190, 100));
    drawText(window, T("The fire is warm. You can only do one thing here."), WIN_W / 2.f, 136.f, 15, sf::Color(210, 200, 185), true);
    const std::string titles[2] = {T("Rest"), T("Train")};
    const std::string descs[2] = {F("Heal {0} HP ({1}%)", restHeal(), cursed(CU_REST) ? 30 : 40), T("Gain 2 attribute points")};
    for (int i = 0; i < 2; ++i) {
        const sf::FloatRect r = restCard(i);
        const bool foc = focused(W_REST + i);
        drawCard(window, r, foc, true, sf::Color(200, 140, 70));
        RS rs;
        rs.transform.translate(r.left + r.width / 2.f, r.top + 64.f).scale(1.8f, 1.8f);
        if (i == 0) drawCampfire(window, rs, time);
        else drawHeroSprite(window, rs, hero.cls, 0.f, false, time, false, Pose::Swing, std::fmod(time * 0.8f, 1.f));
        drawText(window, std::to_string(i + 1) + ") " + titles[i], r.left + r.width / 2.f, r.top + 110.f, 20,
                 foc ? sf::Color(255, 220, 120) : sf::Color(240, 220, 180), true);
        drawTextFit(window, descs[i], r.left + r.width / 2.f, r.top + 142.f, 13, r.width - 20.f, sf::Color(210, 205, 195), true);
    }
    {
        const sf::FloatRect r = restCard(2);
        const bool foc = focused(W_SMITH_OPEN);
        drawCard(window, r, foc, true, sf::Color(200, 140, 70));
        RS rs;
        rs.transform.translate(r.left + r.width / 2.f, r.top + 64.f).scale(1.6f, 1.6f);
        drawBlacksmithArt(window, rs, time);
        drawText(window, std::string("3) ") + T("Blacksmith"), r.left + r.width / 2.f, r.top + 110.f, 20,
                 foc ? sf::Color(255, 220, 120) : sf::Color(240, 220, 180), true);
        drawTextFit(window, T("Upgrade one item"), r.left + r.width / 2.f, r.top + 142.f, 13, r.width - 20.f, sf::Color(210, 205, 195), true);
    }
    if (const auto* heart = g_art.iconPic(ICON_HEART)) drawIcon(window, *heart, {restCard(0).left + 19.f, restCard(0).top + 19.f}, 23.f);
    drawButton(window, REST_LEAVE, T("Leave"), focused(W_REST_LEAVE), true, "", 14);
    drawMercStrip();
}

void Game::drawBlacksmith() {
    drawExploration();
    drawHUD();
    dimScreen(180);
    drawTitle(T("Blacksmith"), 20.f, 28, sf::Color(240, 192, 112));
    drawText(window, T("Upgrade one item at this campfire."), WIN_W / 2.f, 53.f, 13, sf::Color(225, 205, 180), true);
    {
        RS rs;
        rs.transform.translate(680.f, 72.f - 18.f * 1.5f).scale(1.5f, 1.5f);
        drawBlacksmithArt(window, rs, time);
    }
    for (int row = 0, shown = 0; row < SLOT_COUNT + static_cast<int>(hero.bag.size()); ++row) {
        const Item& item = *smithItem(row);
        if (!item.valid()) continue;
        const auto r = smithCard(shown++);
        const bool upgradeable = item.rarity < R_EPIC;
        const std::string price = upgradeable ? F("{0} g", smithPrice(item)) : T("Maximum rarity");
        drawCard(window, r, focused(W_SMITH + row), upgradeable && hero.gold >= smithPrice(item), RARITY_COLORS[item.rarity]);
        drawTextFit(window, T(itemName(item)), r.left + 9.f, r.top + 4.f, 14, r.width - 100.f, RARITY_COLORS[item.rarity]);
        drawTextRight(window, price, r.left + r.width - 9.f, r.top + 4.f, 12, sf::Color(230, 191, 115));
        drawText(window, T(row < SLOT_COUNT ? "Equipped" : "Bag"), r.left + 9.f, r.top + 24.f, 12, sf::Color(215, 200, 180));
        drawTextRight(window, T(RARITY_NAMES[upgradeable ? item.rarity + 1 : item.rarity]),
                      r.left + r.width - 9.f, r.top + 24.f, 12, RARITY_COLORS[upgradeable ? item.rarity + 1 : item.rarity]);
    }
    drawButton(window, SMITH_BACK, T("Back"), focused(W_SMITH_BACK));
}

void Game::drawMystery() {
    drawExploration();
    drawHUD();
    dimScreen(180);
    const auto& event = MYSTERIES[mysteryEvent];
    drawTitle(T(event.title), 50.f, 28, sf::Color(210, 172, 248));
    drawPanel(window, {155.f, 113.f, 490.f, 92.f});
    const bool resolved = state == State::MysteryResult;
    drawWrapped(window, resolved ? mysteryResult : T(event.story), 174.f, 139.f, 17, 452.f, 21.f, sf::Color(230, 215, 202));
    if (resolved) {
        drawButton(window, mysteryButton(0), T("Continue"), focused(W_EVENT_CONTINUE));
    } else {
        for (int i = 0; i < 3; ++i)
            if (event.choices[i]) drawButton(window, mysteryButton(i), T(event.choices[i]), focused(W_EVENT + i));
    }
}

void Game::drawAltarMenu() {
    drawExploration();
    drawHUD();
    dimScreen(175);
    drawTitle(T("CURSED ALTAR"), 21.f, 32, sf::Color(222, 153, 243));
    drawText(window, T("Choose one bargain or leave."), WIN_W / 2.f, 69.f, 14, sf::Color(228, 213, 226), true);

    const std::string costs[ALTAR_BARGAINS] = {
        F("Lose {0} max HP ({1}%).", bloodOathHpCost(hero.maxHp, altarRarity(BLOOD_OATH)), bloodOathPercent(altarRarity(BLOOD_OATH))),
        F("Pay {0} current HP.", altarTradeHp()),
        T("Give up 1 Potion."),
        T("Fight 3 Red Dragons at the next Dragon encounter."),
        F("Next enemy squad: +{0}% HP, Attack, Defense and Magic Res.", altarTrialBoost(altarRarity(TRIAL_OF_MIGHT))),
        F("Pay {0} gold.", altarVotiveGold()),
        T("The next Demon Queen brings a Shaman and Golem."),
        T("Items are forbidden for your next two victories."),
        T("Start your next fight with half Mana or Stamina."),
        T("Offer an unequipped Epic item."),
        T("Forfeit gold from your next two combat victories."),
        T("Next squad deals 35% more damage below half HP."),
        F("Pay {0} gold.", altarOracleGold()),
        T("Skills unlock on turn 4 for your next two victories."),
        T("Fight an elite reflection of your class in place of the next regular squad."),
        T("Finish the next fight with at least half your HP."),
        T("Skip a battle door and give up its XP, loot and gold."),
        T("Give up your relic's ongoing stat bonus.")};
    const int oathWeapon = bloodOathWeapon(altarRarity(BLOOD_OATH));
    const int ringRarity = votiveRing(altarRarity(SILVER_VOTIVE));
    const std::string rewards[ALTAR_BARGAINS] = {
        T(oathWeapon == R_RARE ? "Defeat the next boss to restore max HP and gain a Rare weapon."
          : oathWeapon == R_LEGEND ? "Defeat the next boss to restore max HP and gain a Legendary weapon."
          : "Defeat the next boss to restore max HP and gain an Epic weapon."),
        F("Receive {0} gold immediately.", altarTradeGold()),
        F("Gain {0} attribute points immediately.", ashenPoints(altarRarity(ASHEN_TITHE))),
        T("Defeat all 3 for guaranteed Legendary gear."),
        F("Win the fight for {0} attribute points.", altarTrialPoints(altarRarity(TRIAL_OF_MIGHT))),
        T(ringRarity == R_RARE ? "Receive a Rare ring immediately."
          : ringRarity == R_LEGEND ? "Receive a Legendary ring immediately." : "Receive an Epic ring immediately."),
        T("Defeat the court to unlock the Court Sigil relic for future runs."),
        T("Earn Epic armor after the second victory."),
        T("Earn 3 attribute points after victory."),
        T("Choose a slot for your replacement Epic item."),
        F("Receive {0} gold immediately.", altarDebtGold()),
        T("Win and choose one of three Epic items."),
        T("Reveal the next two depths on your map."),
        T("Earn 4 attribute points after the second victory."),
        T("Win and choose an Epic weapon or armor."),
        T("Earn an Epic ring if you meet the condition."),
        T("Reach the next depth safely without adding enemy kills."),
        T("Choose one of three blessings for your next boss.")};
    // How long each bargain lasts (from the real rules in acceptAltarBargain and settleAltarTrial).
    const char* const lasts[ALTAR_BARGAINS] = {
        "Until you defeat the next boss.", "Paid now, once.", "Paid now, once.", "Your next Dragon fight.",
        "Your next fight.", "Paid now, once.", "Your next Demon Queen fight.", "Your next 2 victories.",
        "Your next fight.", "Paid now, once.", "Gold now; the cost lasts your next 2 victories.", "Your next fight.",
        "Paid now. The map shows the next 2 depths.", "Your next 2 victories.", "Your next regular fight.", "Your next fight.",
        "One battle door of your choice.", "The relic is lost for this run. The blessing lasts one boss fight."};

    for (int slot = 0; slot < ALTAR_OFFERS; ++slot) {
        const int i = altarOffers[slot].bargain;
        if (i < 0 || i >= ALTAR_BARGAINS) continue;
        const sf::FloatRect r = altarCard(slot);
        const char* locked = altarBargainBlock(i);
        const int rarity = altarOffers[slot].rarity;
        const auto color = RARITY_COLORS[rarity];
        drawCard(window, r, focused(W_ALTAR + slot), !locked, color);
        drawTextFit(window, std::to_string(slot + 1) + ") " + T(ALTAR_DEFS[i].name), r.left + 11.f, r.top + 12.f,
                    16, r.width - 22.f, sf::Color(231, 182, 241));
        drawText(window, T(ALTAR_RARITY_NAMES[rarity]), r.left + 11.f, r.top + 37.f, 12, color);
        drawText(window, T("You lose"), r.left + 11.f, r.top + 54.f, 11, sf::Color(245, 163, 160));
        drawWrappedFit(window, costs[i], r.left + 11.f, r.top + 68.f, 13, r.width - 22.f, 45.f, sf::Color(245, 210, 204));
        drawText(window, T("You gain"), r.left + 11.f, r.top + 115.f, 11, sf::Color(241, 197, 122));
        drawWrappedFit(window, rewards[i], r.left + 11.f, r.top + 129.f, 13, r.width - 22.f, 45.f, sf::Color(229, 221, 204));
        drawText(window, T("Lasts"), r.left + 11.f, r.top + 176.f, 11, sf::Color(170, 200, 245));
        drawWrappedFit(window, T(lasts[i]), r.left + 11.f, r.top + 190.f, 12, r.width - 22.f, locked ? 44.f : 70.f, sf::Color(210, 222, 240));
        if (locked)
            drawWrappedFit(window, T(locked), r.left + 11.f, r.top + 238.f, 11, r.width - 22.f, 30.f,
                           sf::Color(205, 180, 204));
    }
    drawButton(window, ALTAR_LEAVE, T("Leave without a bargain"), focused(W_ALTAR_LEAVE), true, "", 14);
}

void Game::drawAltarChoice() {
    drawExploration();
    drawHUD();
    dimScreen(175);
    const bool takingItem = altarChoice == AltarChoice::CollectorItem;
    const bool choosingPrize = altarChoice == AltarChoice::Prize;
    const bool blessing = altarChoice == AltarChoice::Blessing;
    const char* heading = takingItem ? "Choose an Epic item to sacrifice"
                         : choosingPrize ? "Choose your Epic reward"
                         : blessing ? "Choose a blessing for the next boss"
                         : "Choose the replacement item slot";
    drawTitle(T(heading), 43.f, 25, sf::Color(222, 153, 243));
    const char* slots[] = {"Weapon", "Armor", "Ring"};
    const char* blessings[] = {"Ward: 30% max HP barrier", "Might: +20% Attack and Magic", "Renewal: heal 40% max HP"};
    const int count = takingItem ? static_cast<int>(hero.bag.size()) : 3;
    for (int i = 0; i < count; ++i) {
        const auto r = altarChoiceRect(i);
        const bool focus = focused(W_ALCHOICE + i);
        if (takingItem) {
            if (hero.bag[i].rarity == R_EPIC)
                drawItemCard(hero.bag[i], r, focus, &hero.equip[hero.bag[i].slot]);
        } else if (choosingPrize) {
            if (hero.altarPrizeSlots & (1 << i))
                drawItemCard(altarPrizes[i], r, focus, &hero.equip[altarPrizes[i].slot]);
        } else {
            drawButton(window, r, T(blessing ? blessings[i] : slots[i]), focus, true, "", 13);
        }
    }
    if (!choosingPrize) drawButton(window, ALTAR_LEAVE, T("Back"), focused(W_ALCHOICE_BACK), true, "", 14);
}

void Game::drawTreasure() {
    drawExploration();
    drawHUD();
    dimScreen(160);
    drawTitle(T("TREASURE"), 80.f, 32, sf::Color(255, 215, 90));
    RS rs;
    rs.transform.translate(WIN_W / 2.f, 230.f).scale(3.f, 3.f);
    drawChest(window, rs, time, treasureOpened);
    if (!treasureOpened) {
        drawText(window, T("An old chest. Something glints inside... or was that a tooth?"), WIN_W / 2.f, 286.f, 14,
                 sf::Color(210, 200, 185), true);
        drawButton(window, TREASURE_OPEN, T("Open it"), focused(W_OPEN));
    } else {
        drawText(window, F("You found {0} gold.", treasureGold), WIN_W / 2.f, 286.f, 16, sf::Color(255, 215, 80), true);
        if (treasureItem.valid())
            drawItemCard(treasureItem, {275.f, 316.f, 250.f, 60.f}, false, &hero.equip[treasureItem.slot]);
    }
    drawButton(window, TREASURE_LEAVE, T("Leave"), focused(W_TREASURE_LEAVE));
}

void Game::drawPause() {
    dimScreen(160);
    drawPanel(window, {260.f, 90.f, 280.f, 380.f});
    drawTitle(T("PAUSED"), 104.f, 30, sf::Color(235, 190, 90));
    const std::string labels[4] = {T("Resume"), T("Options"), T("Quit to menu"), T("Exit game")};
    for (int i = 0; i < 4; ++i) drawButton(window, pauseButton(i), labels[i], focused(W_P_RESUME + i), true, "", 15);
    drawText(window, T("Your progress is saved when you leave."), WIN_W / 2.f, 352.f, 11, sf::Color(170, 165, 160), true);
    drawText(window, T("Battle: 1-6 actions, Tab: change target"), WIN_W / 2.f, 372.f, 11, sf::Color(170, 165, 160), true);
    drawText(window, T("C: character   H: potion   M: mute"), WIN_W / 2.f, 390.f, 11, sf::Color(170, 165, 160), true);
    drawText(window, T("Controller: A confirm, B back, Y character"), WIN_W / 2.f, 408.f, 11, sf::Color(170, 165, 160), true);
}

// Big numbers with thousands separators: 12,345 in English, 12.345 in the other languages.
static std::string groupDigits(long long v) {
    std::string d = std::to_string(v < 0 ? -v : v), out;
    const char sep = g_lang == 0 ? ',' : '.';
    for (std::size_t i = 0; i < d.size(); ++i) {
        if (i > 0 && (d.size() - i) % 3 == 0) out += sep;
        out += d[i];
    }
    return v < 0 ? "-" + out : out;
}

static std::string playTime(float seconds) {
    const long long s = static_cast<long long>(seconds);
    char buf[32];
    if (s >= 3600) std::snprintf(buf, sizeof buf, "%lldh %02lldm", s / 3600, s / 60 % 60);
    else std::snprintf(buf, sizeof buf, "%lldm %02llds", s / 60, s % 60);
    return buf;
}

// End of a run: the hero on the left, a summary of the whole run on the right.
void Game::drawEnd() {
    drawBackdrop();
    const bool won = state == State::Victory;
    if (won && std::fmod(time, 0.25f) < 0.02f)
        burst({randFloat(100.f, 700.f), randFloat(80.f, 260.f)}, 30, sf::Color(255, randInt(150, 230), randInt(40, 120)), 40.f, 200.f,
              1.5f, 3.f, 1.2f, 80.f, true);
    drawParticles(particles, true);
    drawTitle(won ? T("VICTORY!") : T("GAME OVER"), 46.f, 48, won ? sf::Color(255, 210, 90) : sf::Color(230, 70, 60));
    drawTextFit(window, endText, WIN_W / 2.f, 106.f, 16, 740.f, sf::Color::White, true);

    // the hero
    RS rs;
    rs.transform.translate(150.f, 250.f).scale(2.f, 2.f);
    // a lost run shows the painted defeated picture; without one the idle picture lies on its side
    const bool downPic = !won && g_art.heroPic(hero.cls, HF_DEFEATED);
    if (!won && !downPic) rs.transform.rotate(90.f);
    g_alpha = won || downPic ? 1.f : 0.6f;
    g_heroSkillPose = won;
    g_heroDefeated = downPic;
    drawHeroSprite(window, rs, hero.cls, 0.f, false, time, false, won ? Pose::Cast : Pose::Idle, won ? std::fmod(time, 1.f) : 0.f);
    g_heroSkillPose = g_heroDefeated = false;
    g_alpha = 1.f;
    drawTextFit(window, std::string(T(info().name)) + "  " + F("Lv {0}", hero.level), 150.f, 312.f, 17, 230.f,
                sf::Color(235, 220, 190), true);
    drawTextFit(window, daily() ? F("Daily {0}", dailyDateText(dailyDay)) : diffLabel(difficulty, cursed(1) ? curse : 0), 150.f, 336.f,
                13, 230.f, daily() ? sf::Color(120, 200, 255) : sf::Color(190, 175, 150), true);

    // the summary
    const sf::FloatRect panel(280.f, 140.f, 490.f, 206.f);
    drawPanel(window, panel, sf::Color(28, 22, 26, 225), sf::Color(150, 115, 65));
    drawText(window, T("Run summary"), panel.left + panel.width / 2.f, panel.top + 8.f, 15, sf::Color(235, 190, 90), true);
    const RunStats& st = hero.stats;
    const std::pair<std::string, std::string> rows[10] = {
        {T("Time played"), playTime(st.seconds)},
        {T("Depth reached"), std::to_string(depth)},
        {T("Rooms cleared"), groupDigits(st.rooms)},
        {T("Monsters slain"), groupDigits(hero.kills)},
        {T("Elites slain"), groupDigits(runEliteKills)},
        {T("Damage dealt"), groupDigits(st.dealt)},
        {T("Damage taken"), groupDigits(st.taken)},
        {T("Biggest hit"), groupDigits(st.bestHit)},
        {T("Gold earned"), groupDigits(st.goldEarned)},
        {T("Potions drunk"), groupDigits(st.potions)},
    };
    const float colW = (panel.width - 28.f - 30.f) / 2.f;
    for (int i = 0; i < 10; ++i) {
        const float x = panel.left + 14.f + (i / 5) * (colW + 30.f);
        const float y = panel.top + 34.f + (i % 5) * 24.f;
        const float valW = textWidth(rows[i].second, 14);
        drawTextFit(window, rows[i].first, x, y + 1.f, 13, colW - valW - 10.f, sf::Color(190, 180, 165));
        drawTextRight(window, rows[i].second, x + colW, y, 14, sf::Color(245, 235, 215));
    }
    const float bestY = panel.top + 34.f + 5 * 24.f + 8.f;
    window.draw(seg({panel.left + 14.f, bestY - 4.f}, {panel.left + panel.width - 14.f, bestY - 4.f}, 1.f, sf::Color(110, 85, 55)));
    if (st.bestItem.valid()) {
        const Item& it = st.bestItem;
        const sf::Vector2f ic(panel.left + 30.f, bestY + 19.f);
        if (const ArtPic* p = g_art.iconPic(itemIcon(it))) drawIcon(window, *p, ic, 30.f);
        drawText(window, T("Best item found"), panel.left + 52.f, bestY + 3.f, 11, sf::Color(190, 180, 165));
        drawTextFit(window, std::string(T(itemName(it))) + "  (" + T(RARITY_NAMES[it.rarity]) + ")", panel.left + 52.f, bestY + 17.f,
                    15, panel.width - 66.f, RARITY_COLORS[it.rarity]);
    } else {
        drawText(window, T("Best item found"), panel.left + 14.f, bestY + 3.f, 11, sf::Color(190, 180, 165));
        drawText(window, T("None"), panel.left + 14.f, bestY + 17.f, 15, sf::Color(170, 165, 160));
    }

    drawText(window, F("Score {0}", groupDigits(runScore(won))), WIN_W / 2.f, 362.f, 20, sf::Color(255, 215, 90), true);
    // up to three notices under the score: new classes, a new curse level, blessing points
    std::vector<std::pair<std::string, sf::Color>> notes;
    if (won && !classUnlockNotice.empty()) notes.push_back({classUnlockNotice, sf::Color(142, 235, 165)});
    if (won && !curseUnlockNotice.empty()) notes.push_back({curseUnlockNotice, sf::Color(200, 140, 255)});
    if (won && !blessingNotice.empty()) notes.push_back({blessingNotice, sf::Color(255, 215, 110)});
    if (!fundNotice.empty()) notes.push_back({fundNotice, sf::Color(235, 190, 120)});
    if (notes.empty() && daily())
        notes.push_back({F("Today's best: {0} (tries: {1})", groupDigits(profile.dailyBest), profile.dailyTries), sf::Color(120, 200, 255)});
    if (notes.empty() && !profile.scores.empty() && profile.scores.front().score == runScore(won))
        notes.push_back({T("New high score!"), alpha(sf::Color(255, 230, 120), 0.6f + 0.4f * std::sin(time * 5.f))});
    if (notes.size() > 3) notes.resize(3);   // the end button sits right below
    const float noteStep = notes.size() > 2 ? 17.f : 22.f;
    for (std::size_t i = 0; i < notes.size(); ++i)
        drawTextFit(window, notes[i].first, WIN_W / 2.f, 386.f + i * noteStep, notes.size() > 1 ? 14 : 15, 700.f, notes[i].second, true);
    if (endScreenTime > 1.f) drawButton(window, END_BUTTON, T("Back to menu"), focused(W_END));
}

