// Demon King screen layout, widget dispatch and drawing.
// Included in order by demonking.hpp; not a standalone header.

bool kingAdjacent(int a, int b);
const char* kingHeroName(const KingMemory& memory);
sf::FloatRect kingRoomCard(int i) { return {32.f + 148.f * KING_X[i], 112.f + 72.f * KING_Y[i], 140.f, 62.f}; }
sf::FloatRect kingVaultCard(int i) { return {23.f + (i % 3) * 252.f, 112.f + (i / 3) * 64.f, 246.f, 59.f}; }
sf::FloatRect kingEventChoice(int i) { return {92.f, 242.f + i * 56.f, 616.f, 44.f}; }
sf::FloatRect kingExtra(int i) { return {24.f + 152.f * i, 417.f, 144.f, 32.f}; }
sf::FloatRect kingBookButton() { return {627.f, 61.f, 144.f, 32.f}; }

sf::FloatRect kingManageCard(int i) { return {249.f + (i % 2) * 260.f, 120.f + (i / 2) * 46.f, 248.f, 42.f}; }
sf::FloatRect kingPerkCard(int i) {
    return {42.f + 365.f * (i % 2), 155.f + 82.f * (i / 2), 351.f, 72.f};
}

sf::FloatRect kingUnitCard(int i) { return {25.f + 252.f * (i % 3), 242.f + 40.f * (i / 3), 244.f, 37.f}; }
constexpr KingRoom KING_EDIT_TYPES[] = {KingRoom::Combat, KingRoom::Trap, KingRoom::Regeneration, KingRoom::Curse, KingRoom::Treasure};
sf::FloatRect kingTypeCard(int i) { return {24.f + 152.f * i, 181.f, 144.f, 28.f}; }
const sf::FloatRect KING_DAILY_BEGIN_BUTTON{448.f, 465.f, 176.f, 34.f};
sf::FloatRect kingDailyChoice(int i) { return {92.f, 174.f + i * 70.f, 616.f, 55.f}; }
sf::FloatRect kingPanelChoice(int i) { return {92.f, 126.f + 82.f * i, 616.f, 55.f}; }
sf::FloatRect kingDiffChoice(int i) { return {92.f, 124.f + 64.f * i, 616.f, 52.f}; }
sf::FloatRect kingSlotCard(int i) { return {40.f, 124.f + 84.f * i, 600.f, 70.f}; }
sf::FloatRect kingSlotDelete(int i) { return {650.f, 139.f + 84.f * i, 110.f, 40.f}; }
sf::FloatRect kingBattleChoice(int i) { return {110.f + 199.f * i, 428.f, 188.f, 32.f}; }
sf::FloatRect partyTargetButton(int i) { return {28.f + 158.f * i, 414.f, 148.f, 34.f}; }
const sf::FloatRect KING_CONTROL_BUTTON{177.f, 465.f, 144.f, 34.f};
sf::FloatRect kingShopCard(int i) { return {25.f + 252.f * (i % 3), 92.f + 76.f * (i / 3), 244.f, 69.f}; }
sf::FloatRect kingAction(int i) { return {24.f + 152.f * i, 465.f, 144.f, 34.f}; }
constexpr int KING_TRAP_COST = 25, KING_REGEN_COST = 35, KING_TRAP_UPGRADE = 30, KING_HEAL_COST = 8;

int kingRoomPrice(KingRoom room) {
    if (room == KingRoom::Trap) return KING_TRAP_COST;
    if (room == KingRoom::Regeneration) return KING_REGEN_COST;
    if (room == KingRoom::Curse) return 35;
    if (room == KingRoom::Treasure) return 50;
    return 0;
}

void Game::kingWidgets() {
    switch (state) {
        case State::KingTravel:
        case State::Battle:
            addWidget(kingAction(4), W_KING_SPEED);
            addWidget(kingAction(3), W_KING_SKIP);
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(KING_CONTROL_BUTTON, W_KING_CONTROL);
            if (king.command && kingDecreeAvailable() && !king.decreeArmed)
                addWidget(kingAction(2), W_KING_DECREE);
            if (kingWaiting() && kingInParty()) {
                for (int i = 0; i < king.party; ++i)
                    if (!king.trails[i].result) addWidget(partyTargetButton(i), W_KING_TARGET + i);
                if (partyCommandTarget >= 0) {
                    addWidget({514.f, 414.f, 116.f, 34.f}, W_KING_ATTACK);
                    const int fi = partyOrder[partyCursor] - 3;
                    if (!foes()[fi].cd[kingSpecial(fi).second]) addWidget({638.f, 414.f, 136.f, 34.f}, W_KING_SPECIAL);
                }
            } else if (kingWaiting()) {
                if (kingChoosingHeal) {
                    const int acting = actQueue.front();
                    for (int i = 0; i < foeCount(); ++i)
                        if (foes()[i].alive && foes()[i].hp < foes()[i].maxHp &&
                            (baseEnemy(foes()[acting].kind) != EnemyKind::Slime || acting == i))
                            addWidget(kingBattleChoice(i), W_KING_TARGET + i);
                } else {
                    addWidget(kingBattleChoice(0), W_KING_ATTACK);
                    addWidget(kingBattleChoice(1), W_KING_SPECIAL);
                }
            }
            break;
        case State::KingStart:
            for (int i = 0; i < KING_SAVE_SLOTS; ++i) {
                addWidget(kingSlotCard(i), W_KING_SLOT + i);
                if (kingSlots[i].used) addWidget(kingSlotDelete(i), W_KING_SLOT_DELETE + i);
            }
            if (kingFreeSlot() >= 0) addWidget(kingAction(4), W_KING_NEW_CAMPAIGN);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingSetup:
            for (int i = 0; i < 3; ++i) addWidget(kingPanelChoice(i), W_KING_RULE + i);
            addWidget(kingAction(0), W_KING_CANCEL);
            addWidget(kingAction(4), W_KING_CONFIRM);
            break;
        case State::KingDifficulty:
            for (int i = 0; i < (difficultyOpen(ESCALATION_DIFFICULTY, 0) ? 4 : 3); ++i) addWidget(kingDiffChoice(i), W_KING_DIFFICULTY + i);
            addWidget(kingAction(0), W_KING_CANCEL);
            addWidget(kingAction(4), W_KING_CONFIRM);
            break;
        case State::KingHistory:
            addWidget(kingAction(0), W_KING_BACK);
            if (kingHistoryPage > 0) addWidget(kingAction(1), W_KING_HISTORY_PREV);
            if ((kingHistoryPage + 1) * KING_HISTORY_PAGE < static_cast<int>(king.history.size())) addWidget(kingAction(4), W_KING_HISTORY_NEXT);
            break;
        case State::KingVault:
        case State::KingGear:
            for (int i = 0; i < static_cast<int>(king.vault.size()); ++i) addWidget(kingVaultCard(i), W_KING_VAULT_ITEM + i);
            addWidget(kingAction(0), W_KING_BACK);
            if (state == State::KingGear) {
                if (kingVaultIndex >= 0) addWidget(kingAction(4), W_KING_CONFIRM);
                if (king.roster[kingManagedUnit].gear.valid()) addWidget(kingAction(2), W_KING_UNEQUIP);
            } else if (kingVaultIndex >= 0) {
                addWidget(kingAction(3), W_KING_SELL_ITEM);
                addWidget(kingAction(4), W_KING_DISCARD);
            }
            break;
        case State::KingEvent:
            for (int i = 0; i < 3; ++i)
                if (i < 2 || kingEventAllowed(i)) addWidget(kingEventChoice(i), W_KING_EVENT_CHOICE + i);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingHelp:
        case State::KingScout:
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingManage:
            if (!kingConfirmEvolution && !kingConfirmRemove) {
                for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) addWidget(kingManageCard(i), W_KING_UNIT + i);
                if (!king.roster.empty()) {
                    const auto& unit = king.roster[kingManagedUnit];
                    if (!king.dailyDay && unit.evolved &&
                        kingAwakenable(kingEvolution(KING_RECRUITS[unit.recruit].kind)) && !unit.awakened) {
                        if (kingCanAwakenDefender(kingManagedUnit)) addWidget(kingAction(4), W_KING_AWAKEN_UNIT);
                    } else addWidget(kingAction(4), W_KING_EVOLVE);
                    addWidget(kingAction(2), W_KING_GEAR);
                    addWidget(kingAction(3), W_KING_REMOVE_UNIT);
                }
            } else addWidget(kingAction(4), W_KING_CONFIRM);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingPerks:
            if (kingPendingPerk() >= 0)
                for (int i = 0; i < 6; ++i) addWidget(kingPerkCard(i), W_KING_PERK + i);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingDaily:
            addWidget(kingAction(0), W_KING_BACK);
            if (kingUnreadable) {
                addWidget(kingAction(4), W_KING_DAILY_BACKUP);
                break;
            }
            if (kingDailyChoiceIndex >= 0) addWidget(KING_DAILY_BEGIN_BUTTON, W_KING_DAILY_BEGIN);
            if (king.dailyDay == today()) addWidget(kingAction(4), W_KING_DAILY_RESUME);
            if (king.dailyDay != today() || (king.phase == KingPhase::Results && (king.lost || king.completed)))
                for (int i = 0; i < 3; ++i) addWidget(kingDailyChoice(i), W_KING_DAILY_RECRUIT + i);
            break;
        case State::KingBestiary:
            addWidget(kingAction(0), W_KING_BACK);
            if (kingBookPage > 0) addWidget(kingAction(1), W_KING_BOOK_PREV);
            if (kingBookPage + 1 < kingBookPages()) addWidget(kingAction(4), W_KING_BOOK_NEXT);
            addWidget(kingExtra(1), W_KING_BOOK_CATEGORY);
            addWidget(kingExtra(2), W_KING_BOOK_FAMILY);
            addWidget(kingExtra(3), W_KING_BOOK_SORT);
            break;
        case State::KingDungeon: {
            addWidget(kingBookButton(), W_KING_BOOK);
            addWidget({727.f, 27.f, 41.f, 31.f}, W_KING_HELP);
            for (int i = 0; i < KING_ROOMS; ++i) addWidget(kingRoomCard(i), W_KING_ROOM + i);
            const int ids[] = {W_KING_BACK, W_KING_MANAGE, W_KING_PERKS, W_KING_SHOP, W_KING_START};
            for (int i = 0; i < 5; ++i) addWidget(kingAction(i), ids[i]);
            const int extras[] = {W_KING_HISTORY, W_KING_MEDALS, W_KING_OPTIONS, W_KING_EXIT, king.scoutUntil > king.serial ? W_KING_SCOUT : W_KING_VAULT};
            for (int i = 0; i < 5; ++i) addWidget(kingExtra(i), extras[i]);
            if (king.scoutUntil > king.serial) addWidget({647.f, 322.f, 127.f, 30.f}, W_KING_VAULT);
            break;
        }
        case State::KingRoomMenu:
            addWidget(kingAction(0), W_KING_BACK);
            if (!(king.built & (1u << kingSelected))) {
                addWidget(kingAction(4), W_KING_BUILD);
                break;
            }
            if (kingSelected == KING_THRONE && !king.dailyDay)
                for (int ruler = 0; ruler < KR_COUNT; ++ruler)
                    if (king.royal[ruler] < 2 && king.cursedPoints >= KING_ROYAL_COST[king.royal[ruler]])
                        addWidget(kingRoyalButton(ruler), W_KING_AWAKEN_ROYAL + ruler);
            if (kingSelected > 0 && king.slots[kingSelected].level < 3)
                addWidget(kingAction(3), W_KING_UPGRADE);
            if (kingSelected != KING_THRONE) {
                for (int i = 0; i < 5; ++i) addWidget(kingTypeCard(i), W_KING_SET_ROOM + i);
                if (kingSelected != 0) addWidget(kingAction(4), W_KING_REMOVE);
            }
            if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
                addWidget(kingAction(2), W_KING_TRAP);
            {
                int visible = 0;
                for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) {
                    const auto& unit = king.roster[i];
                    if (!kingRoomShows(unit)) continue;
                    const auto card = kingUnitCard(visible++);
                    if (unit.room == kingSelected || (unit.hp > 0 && !unit.recovery &&
                        kingCanAssign(kingSelected, unit)))
                        addWidget(card, W_KING_UNIT + i);
                }
            }
            break;
        case State::KingRecruit:
            for (int i = 0; i < static_cast<int>(std::size(KING_RECRUITS)); ++i)
                addWidget(kingShopCard(i), W_KING_RECRUIT_ITEM + i);
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(4), W_KING_HEAL);
            if (kingSelectedRecruit >= 0) addWidget(kingAction(2), W_KING_BUY);
            break;
        case State::KingResults:
            if (king.dailyDay && (king.lost || king.completed)) {
                addWidget(kingAction(0), W_KING_BACK);
                addWidget(kingAction(4), king.loot.empty() ? W_KING_NEXT : W_KING_LOOT);
                break;
            }
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(4), !king.loot.empty() ? W_KING_LOOT :
                      king.lost && king.rule != KingRule::Persistent ? W_KING_NEW : W_KING_NEXT);
            if (king.loot.empty() && king.showVictory) addWidget(kingAction(3), W_KING_NEW);   // the 30 invasions are won
            break;
        default: break;
    }
}

void Game::kingActivate(int id) {
    if (state == State::KingDaily && id != W_KING_BACK) {
        if (kingUnreadable) {
            if (id == W_KING_DAILY_BACKUP) backupKingDaily();
            return;
        }
        if (id == W_KING_DAILY_BEGIN) {
            startKingDaily(kingDailyChoiceIndex);
            return;
        }
        if (id == W_KING_DAILY_RESUME && king.dailyDay == today()) {
            if (king.phase == KingPhase::Invasion) advanceKing();
            else state = king.phase == KingPhase::Results ? State::KingResults : State::KingDungeon;
            focusId = -1;
        } else if (id >= W_KING_DAILY_RECRUIT && id < W_KING_DAILY_RECRUIT + 3) {
            kingDailyChoiceIndex = id - W_KING_DAILY_RECRUIT;
            focusId = W_KING_DAILY_BEGIN;
        }
        return;
    }
    if (state == State::KingBestiary) {
        switch (id) {
            case W_KING_BACK: state = State::KingDungeon; focusId = W_KING_BOOK; return;
            case W_KING_BOOK_CATEGORY: kingBookCategory = (kingBookCategory + 1) % 3; kingBookFamily = kingBookPage = 0; break;
            case W_KING_BOOK_FAMILY:
                kingBookFamily = (kingBookFamily + 1) % 6;
                if (kingBookFamily) kingBookCategory = 1;
                kingBookPage = 0;
                break;
            case W_KING_BOOK_SORT: kingBookSort = (kingBookSort + 1) % 3; kingBookPage = 0; break;
            case W_KING_BOOK_PREV: kingBookPage = std::max(0, kingBookPage - 1); return;
            case W_KING_BOOK_NEXT: kingBookPage = std::min(kingBookPages() - 1, kingBookPage + 1); return;
            default: return;
        }
        refreshKingBestiary();
        return;
    }
    if (id == W_KING_BACK) {
        if (state == State::KingSetup || state == State::KingDifficulty) { kingActivate(W_KING_CANCEL); return; }
        if (state == State::Battle && kingChoosingHeal) { kingChoosingHeal = false; return; }
        if (state == State::KingManage && (kingConfirmEvolution || kingConfirmRemove)) {
            kingConfirmEvolution = kingConfirmRemove = false; return;
        }
        if (state == State::KingVault || state == State::KingGear || state == State::KingEvent || state == State::KingScout || state == State::KingHelp) {
            state = state == State::KingGear ? State::KingManage :
                    state == State::KingEvent || kingLootReview ? State::KingResults : State::KingDungeon;
            kingLootReview = false;
            focusId = -1;
            return;
        }
        if (state == State::KingRecruit || state == State::KingManage || state == State::KingPerks || state == State::KingHistory || state == State::KingRoomMenu) state = State::KingDungeon;
        else {
            if (kingSaveFailed && !kingUnreadable && !saveKing()) return;
            if (kingInParty()) resetKingParty();
            g_art.unloadHeroMotion();
            kingActive = false;
            difficulty = kingPreviousDifficulty;
            state = State::Menu;
            battleMob = -1;
            clearEffects();
            audio.playTrack(Track::Menu);
            audio.useMusicSet(1);
        }
        focusId = -1;
        return;
    }
    if (state == State::Battle || state == State::KingTravel) {
        if (id == W_KING_DECREE && king.command && kingDecreeAvailable() && !king.decreeArmed) {
            KingCampaign before = king;
            king.decreeArmed = true;
            kingCommit(std::move(before));
            return;
        }
        if (id == W_KING_SPEED) {
            KingCampaign before = king;
            king.speed = king.speed == 4 ? 1 : king.speed * 2;
            kingCommit(std::move(before));
        }
        if (id == W_KING_SKIP) skipKing(state == State::KingTravel);
        if (id == W_KING_CONTROL) {
            KingCampaign before = king;
            king.command = !king.command;
            kingChoosingHeal = false;
            kingCommit(std::move(before));
        }
        if (kingInParty()) {
            if (kingWaiting()) {
                if (id >= W_KING_TARGET && id < W_KING_TARGET + king.party && !king.trails[id - W_KING_TARGET].result) {
                    partyCommandTarget = id - W_KING_TARGET;
                    saveKing();
                }
                const int fi = partyOrder[partyCursor] - 3;
                const bool special = id == W_KING_SPECIAL && !foes()[fi].cd[kingSpecial(fi).second];
                if (partyCommandTarget >= 0 && (id == W_KING_ATTACK || special)) {
                    const auto previousRng = rng;
                    playPartyTurn(id == W_KING_ATTACK ? 0 : 1);
                    rng = previousRng;
                }
            }
            return;
        }
        if (id == W_KING_ATTACK) kingCommand(false);
        if (id == W_KING_SPECIAL) kingCommand(true);
        if (id >= W_KING_TARGET && id < W_KING_TARGET + 3 && kingChoosingHeal)
            kingCommand(true, id - W_KING_TARGET);
        return;
    }
    if (state == State::KingStart) {
        const int armed = kingDeleteArm;
        kingDeleteArm = -1;
        if (id >= W_KING_SLOT && id < W_KING_SLOT + KING_SAVE_SLOTS) {
            const int slot = id - W_KING_SLOT;
            kingReplaceFromStart = true;
            if (kingSlots[slot].used) openKingSlot(slot);
            else startKingInSlot(slot, false);
        } else if (id >= W_KING_SLOT_DELETE && id < W_KING_SLOT_DELETE + KING_SAVE_SLOTS) {
            const int slot = id - W_KING_SLOT_DELETE;
            if (armed != slot) { kingDeleteArm = slot; audio.play(Sfx::Error, 50.f); return; }   // press again to delete
            std::error_code ec;
            fs::remove(dataFile(KING_SLOT_FILES[slot]), ec);
            fs::remove(exeDir() / KING_SLOT_FILES[slot], ec);   // an old copy next to the exe would come back otherwise
            readKingSlots();
            kingSaveFailed = kingSlots[slot].used;
            if (!kingSaveFailed) addLog(F("Campaign {0} deleted.", slot + 1));
            audio.play(Sfx::Smash, 60.f);
            focusId = -1;
        } else if (id == W_KING_NEW_CAMPAIGN && kingFreeSlot() >= 0) {
            kingReplaceFromStart = true;
            startKingInSlot(kingFreeSlot(), false);
        }
        return;
    }
    if (state == State::KingSetup) {
        if (id >= W_KING_RULE && id < W_KING_RULE + 3) kingNewRule = static_cast<KingRule>(id - W_KING_RULE);
        if (id == W_KING_CONFIRM) { state = State::KingDifficulty; kingNewDifficulty = 1; kingNewEscalation = false; focusId = -1; }
        if (id == W_KING_CANCEL) {
            if (kingReplaceFromStart) { readKingSlots(); state = State::KingStart; }
            else if (kingReplacing || king.phase == KingPhase::Results) state = State::KingResults;
            else { state = State::Menu; kingActive = false; difficulty = kingPreviousDifficulty; audio.playTrack(Track::Menu); audio.useMusicSet(1); }
            focusId = -1;
        }
        return;
    }
    if (state == State::KingDifficulty) {
        if (id >= W_KING_DIFFICULTY && id < W_KING_DIFFICULTY + 4 && (id - W_KING_DIFFICULTY < 3 || difficultyOpen(ESCALATION_DIFFICULTY, 0))) {
            kingNewEscalation = id - W_KING_DIFFICULTY == 3;
            kingNewDifficulty = kingNewEscalation ? 2 : id - W_KING_DIFFICULTY;
        }
        if (id == W_KING_CONFIRM) {
            kingReplaceFromStart = false;
            const bool inherit = kingNewInherit && king.lost && king.rule == KingRule::Roguelite && kingNewRule == KingRule::Roguelite;
            if (!inherit) king = KingCampaign{};
            else if (kingNewSlot != kingSlot && !kingDailySlot) {
                // The fallen campaign stays saved in its own slot, but its items move on: empty its Vault
                // there so they can't be passed on twice.
                KingCampaign fallen = king;
                king.vault.clear();
                king.recovered.clear();
                saveKing();
                king = std::move(fallen);
            }
            if (!kingDailySlot) kingSlot = kingNewSlot;
            newKing();
        }
        if (id == W_KING_CANCEL) { state = State::KingSetup; focusId = -1; }
        return;
    }
    if (state == State::KingHistory) {
        if (id == W_KING_HISTORY_PREV && kingHistoryPage > 0) --kingHistoryPage;
        if (id == W_KING_HISTORY_NEXT && (kingHistoryPage + 1) * KING_HISTORY_PAGE < static_cast<int>(king.history.size())) ++kingHistoryPage;
        return;
    }
    if (state == State::KingVault || state == State::KingGear) {
        if (id >= W_KING_VAULT_ITEM && id < W_KING_VAULT_ITEM + static_cast<int>(king.vault.size())) {
            kingVaultIndex = id - W_KING_VAULT_ITEM;
            kingDiscardConfirm = kingSellConfirm = false;
        } else if (state == State::KingGear && (id == W_KING_UNEQUIP || (id == W_KING_CONFIRM && kingVaultIndex >= 0))) {
            if (kingGearChange(id == W_KING_UNEQUIP ? -1 : kingVaultIndex)) kingVaultIndex = -1;
            else audio.play(Sfx::Error);
        } else if (state == State::KingVault && kingVaultIndex >= 0 && (id == W_KING_SELL_ITEM || id == W_KING_DISCARD)) {
            if (id == W_KING_DISCARD && !kingDiscardConfirm) { kingDiscardConfirm = true; kingSellConfirm = false; return; }
            if (id == W_KING_SELL_ITEM && king.vault[kingVaultIndex].rarity >= R_RARE && !kingSellConfirm) {
                kingSellConfirm = true;
                kingDiscardConfirm = false;
                return;
            }
            if (kingDisposeItem(kingVaultIndex, id == W_KING_SELL_ITEM)) {
                kingVaultIndex = -1;
                kingDiscardConfirm = kingSellConfirm = false;
                focusId = -1;
            }
        }
        return;
    }
    if (state == State::KingEvent) {
        if (id >= W_KING_EVENT_CHOICE && id < W_KING_EVENT_CHOICE + 3 && !kingChooseEvent(id - W_KING_EVENT_CHOICE))
            audio.play(Sfx::Error);
        return;
    }
    if (state == State::KingResults) {
        if (id == W_KING_LOOT && !king.loot.empty()) {
            kingLootReview = true;
            kingVaultIndex = -1;
            kingDiscardConfirm = kingSellConfirm = false;
            state = State::KingVault;
            focusId = -1;
            return;
        }
        if (!king.loot.empty()) return;
        if (king.dailyDay && (king.lost || king.completed)) {
            if (id == W_KING_NEW || id == W_KING_NEXT) { kingDailyChoiceIndex = -1; state = State::KingDaily; focusId = -1; }
            return;
        }
        if (id == W_KING_NEW && (king.lost || king.showVictory)) {
            // A new campaign goes to a free slot, so this one stays saved; only with every slot in use
            // does it replace this one (the setup screen says so).
            readKingSlots();
            const int free = kingFreeSlot();
            kingReplaceFromStart = false;
            startKingInSlot(free >= 0 ? free : kingSlot, true);
        } else if (id == W_KING_NEXT && (!king.lost || king.rule == KingRule::Persistent)) {
            if (king.pendingEvent >= 0) { state = State::KingEvent; focusId = -1; return; }
            KingCampaign before = king;
            king.phase = KingPhase::Planning;
            king.lost = king.showVictory = false;
            if (kingCommit(std::move(before))) { state = State::KingDungeon; focusId = -1; }
        }
        return;
    }
    if (king.phase != KingPhase::Planning) return;
    if (state == State::KingManage) {
        if (!kingConfirmEvolution && !kingConfirmRemove && id >= W_KING_UNIT && id < W_KING_UNIT + static_cast<int>(king.roster.size()))
            kingManagedUnit = id - W_KING_UNIT;
        if (!kingConfirmEvolution && !kingConfirmRemove && id == W_KING_GEAR && !king.roster.empty()) {
            state = State::KingGear;
            kingVaultIndex = -1;
            focusId = -1;
            return;
        }
        if (!kingConfirmEvolution && id == W_KING_REMOVE_UNIT && !king.roster.empty()) kingConfirmRemove = true;
        if (id == W_KING_CONFIRM && kingConfirmRemove) {
            if (kingRemoveDefender()) { kingConfirmRemove = false; focusId = -1; }
            else audio.play(Sfx::Error);
            return;
        }
        if (id == W_KING_AWAKEN_UNIT && !kingConfirmEvolution && !kingConfirmRemove) {
            if (!kingAwakenDefender(kingManagedUnit)) audio.play(Sfx::Error);
            return;
        }
        if (id == W_KING_EVOLVE && !king.roster.empty()) {
            const auto& unit = king.roster[kingManagedUnit];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            if (!unit.evolved && base != kingEvolution(base)) kingConfirmEvolution = true;
        }
        if (id == W_KING_CONFIRM && kingConfirmEvolution) {
            if (kingEvolve(kingManagedUnit)) kingConfirmEvolution = false;
            else audio.play(Sfx::Error);
        }
        return;
    }
    if (state == State::KingPerks) {
        const int tier = kingPendingPerk();
        if (tier >= 0 && id >= W_KING_PERK && id < W_KING_PERK + 6) {
            KingCampaign before = king;
            king.perks[tier] = id - W_KING_PERK;
            kingCommit(std::move(before));
        }
        return;
    }
    if (state == State::KingRecruit) {
        if (id >= W_KING_RECRUIT_ITEM && id < W_KING_RECRUIT_ITEM + static_cast<int>(std::size(KING_RECRUITS))) {
            kingSelectedRecruit = id - W_KING_RECRUIT_ITEM;
        } else if (id == W_KING_BUY && kingSelectedRecruit >= 0) {
            if (kingRecruit(kingSelectedRecruit)) {
                focusId = W_KING_RECRUIT_ITEM + kingSelectedRecruit;
                kingSelectedRecruit = -1;
                audio.play(Sfx::Coin);
            } else audio.play(Sfx::Error);
        } else if (id == W_KING_HEAL) {
            const auto damaged = std::find_if(king.roster.begin(), king.roster.end(),
                [this](const KingDefender& unit) { return unit.hp < kingDefenderMax(unit); });
            if (damaged == king.roster.end() || king.dp < KING_HEAL_COST) { audio.play(Sfx::Error); return; }
            KingCampaign before = king;
            king.dp -= KING_HEAL_COST;
            kingHealDefender(*damaged);
            kingCommit(std::move(before));
        }
        return;
    }
    if (state != State::KingDungeon && state != State::KingRoomMenu) return;
    if (id == W_KING_BOOK && state == State::KingDungeon) {
        state = State::KingBestiary;
        kingBookCategory = kingBookFamily = kingBookSort = kingBookPage = 0;
        refreshKingBestiary();
        focusId = W_KING_BOOK_CATEGORY;
        return;
    }
    if (id == W_KING_HELP) { state = State::KingHelp; focusId = -1; return; }
    if (id == W_KING_HISTORY) { state = State::KingHistory; kingHistoryPage = 0; focusId = -1; return; }
    if (id == W_KING_VAULT || id == W_KING_SCOUT) {
        state = id == W_KING_VAULT ? State::KingVault : State::KingScout;
        kingVaultIndex = -1;
        kingDiscardConfirm = kingLootReview = false;
        focusId = -1;
        return;
    }
    if (id == W_KING_MEDALS) { openMedals(true, true); return; }
    if (id == W_KING_OPTIONS) { openOptions(State::KingDungeon); return; }
    if (id == W_KING_EXIT) { window.close(); return; }
    if (id >= W_KING_ROOM && id < W_KING_ROOM + KING_ROOMS) {
        kingSelected = id - W_KING_ROOM;
        state = State::KingRoomMenu;
        focusId = -1;
        return;
    }
    if (id >= W_KING_AWAKEN_ROYAL && id < W_KING_AWAKEN_ROYAL + KR_COUNT) {
        if (!kingRoyalUpgrade(id - W_KING_AWAKEN_ROYAL)) audio.play(Sfx::Error);
        return;
    }
    if (id == W_KING_UPGRADE) { if (!kingUpgradeRoom()) audio.play(Sfx::Error); return; }
    if (id == W_KING_BUILD || id == W_KING_REMOVE) { kingEditRoom(id == W_KING_BUILD); return; }
    if (id == W_KING_SHOP) { state = State::KingRecruit; kingSelectedRecruit = -1; focusId = -1; return; }
    if (id == W_KING_MANAGE) { state = State::KingManage; kingManagedUnit = 0; kingConfirmEvolution = kingConfirmRemove = false; focusId = -1; return; }
    if (id == W_KING_PERKS) { state = State::KingPerks; focusId = -1; return; }
    if (id == W_KING_START) { startInvasion(); return; }

    KingCampaign before = king;
    auto& room = king.slots[kingSelected];
    if (id >= W_KING_SET_ROOM && id < W_KING_SET_ROOM + 5 && kingSelected != KING_THRONE) {
        const auto next = KING_EDIT_TYPES[id - W_KING_SET_ROOM];
        if (next == room.type) return;
        if (king.defense28()) {
            room.type = next;
            const int blocked = kingBlockedEdit(king, king.built);
            room.type = before.slots[kingSelected].type;
            if (blocked >= 0 || (next != KingRoom::Combat &&
                std::any_of(king.roster.begin(), king.roster.end(), [this](const KingDefender& u) { return u.room == kingSelected; }))) {
                toast(T("Demon King"), F("Move defenders out of room {0} first.", (blocked >= 0 ? blocked : kingSelected) + 1), sf::Color(225, 140, 150));
                return;
            }
        }
        const int cost = kingRoomPrice(next);
        if (king.dp + kingRoomUpgradeRefund(kingSelected) < cost) { audio.play(Sfx::Error); return; }
        king.dp += kingRoomUpgradeRefund(kingSelected) - cost;
        room = {next, false};
        for (auto& unit : king.roster) if (unit.room == kingSelected) unit.room = -1;
    } else if (id == W_KING_TRAP && room.type == KingRoom::Trap && !room.upgraded && king.dp >= KING_TRAP_UPGRADE) {
        king.dp -= KING_TRAP_UPGRADE;
        room.upgraded = true;
    } else if (id >= W_KING_UNIT && id < W_KING_UNIT + static_cast<int>(king.roster.size())) {
        auto& unit = king.roster[id - W_KING_UNIT];
        if (!kingRoomShows(unit)) return;
        if (unit.room == kingSelected) unit.room = -1;
        else if (unit.hp > 0 && !unit.recovery && kingCanAssign(kingSelected, unit)) unit.room = kingSelected;
        else { audio.play(Sfx::Error); return; }
    } else { audio.play(Sfx::Error); return; }
    kingCommit(std::move(before));
}

void Game::drawKing() {
    if (state == State::KingBestiary) { drawKingBestiary(); return; }
    if (state == State::KingDaily) {
        drawBackdrop();
        const sf::Color title(205, 177, 248), copy(229, 215, 197);
        drawTitle(T("Daily Demon King"), 65.f, 32, title);
        if (kingUnreadable) {
            drawTextFit(window, T("The daily save cannot be read. Its contents are preserved."), 400.f, 154.f, 16, 730.f, copy, true);
            drawTextFit(window, T("Create a backup before starting again."), 400.f, 194.f, 14, 730.f, copy, true);
            drawButton(window, kingAction(0), T("Back"), focused(W_KING_BACK));
            drawButton(window, kingAction(4), T("Back up save"), focused(W_KING_DAILY_BACKUP), true, "", 12);
            return;
        }
        const int day = today();
        const int tries = day == profile.kingDailyDay ? profile.kingDailyTries : 0;
        const int best = day == profile.kingDailyDay ? profile.kingDailyBest : 0;
        drawText(window, F("{0} | Best score {1} | Attempts {2}", day, best, tries), 400.f, 111.f, 15, copy, true);
        drawTextFit(window, T("Survive 10 invasions. Your first attempt is official."),
                    400.f, 140.f, 14, 720.f, copy, true);
        if (king.dailyDay != day || (king.phase == KingPhase::Results && (king.lost || king.completed))) {
            for (int i = 0; i < 3; ++i) {
                const auto r = kingDailyChoice(i);
                const auto& recruit = KING_RECRUITS[kingDailyRecruit(i)];
                const auto& stats = ENEMIES[static_cast<int>(recruit.kind)];
                drawCard(window, r, focused(W_KING_DAILY_RECRUIT + i) || i == kingDailyChoiceIndex, true, title);
                drawText(window, T(stats.name), r.left + 13.f, r.top + 9.f, 17, title);
                drawTextFit(window, T(stats.ability), r.left + 13.f, r.top + 34.f, 13, r.width - 26.f, copy);
            }
        }
        drawButton(window, kingAction(0), T("Back"), focused(W_KING_BACK));
        if (king.dailyDay == day)
            drawButton(window, kingAction(4), T(king.phase == KingPhase::Results ? "Results" : "Continue"), focused(W_KING_DAILY_RESUME));
        if (kingDailyChoiceIndex >= 0)
            drawButton(window, KING_DAILY_BEGIN_BUTTON, T(tries ? "Start practice attempt" : "Start official attempt"),
                       focused(W_KING_DAILY_BEGIN), true, "", 11);
        return;
    }
    if (state == State::KingResults && king.dailyDay && (king.lost || king.completed)) {
        drawBackdrop();
        const sf::Color title(205, 177, 248), copy(229, 215, 197);
        drawTitle(T("Daily Demon King"), 108.f, 30, title);
        drawText(window, F("Daily score: {0}", kingDailyScore()), 400.f, 178.f, 25, title, true);
        drawText(window, T(king.dailyOfficial ? "Official attempt" : "Practice attempt"), 400.f, 219.f, 16, copy, true);
        drawTextFit(window, F("{0} | Best score {1} | Attempts {2}", king.dailyDay, profile.kingDailyBest, profile.kingDailyTries),
                    400.f, 255.f, 14, 720.f, copy, true);
        drawTextFit(window, F("{0}/{1} invasions survived | {2} heroes defeated", king.wins, KING_DAILY_LENGTH, king.totalKilled),
                    400.f, 287.f, 14, 720.f, copy, true);
        drawButton(window, kingAction(0), T("Menu"), focused(W_KING_BACK));
        drawButton(window, kingAction(4), T(king.loot.empty() ? "Continue" : "Review loot"), focused(king.loot.empty() ? W_KING_NEXT : W_KING_LOOT));
        return;
    }
    if (state == State::KingVault || state == State::KingGear) { drawKingInventory(); return; }
    if (state == State::KingEvent || state == State::KingScout) { drawKingEvent(); return; }
    const sf::Color heading(205, 177, 248);
    const sf::Color copy(229, 215, 197);
    if (state == State::KingTravel) {
        const bool champion = kingChampion(king.invader);
        drawBackdrop();
        if (const auto* background = g_art.bgPic(static_cast<int>(kingRoomTheme(king.slots[king.room].type)))) {
            sf::Sprite scene(background->tex);
            const auto size = background->tex.getSize();
            const float scale = std::max(WIN_W / static_cast<float>(size.x), WIN_H / static_cast<float>(size.y));
            scene.setScale(scale, scale);
            scene.setPosition((WIN_W - size.x * scale) / 2.f, (WIN_H - size.y * scale) / 2.f);
            scene.setColor(sf::Color(100, 88, 112));
            window.draw(scene);
        }
        const auto standing = std::count_if(king.trails.begin(), king.trails.begin() + king.party,
                                            [](const KingTrail& member) { return member.result == 0; });
        const auto group = kingInParty() ? F("Invading party · {0} heroes", standing)
                                        : F("Invader {0} of {1}", king.invader + 1, king.party);
        drawTitle(champion ? F("Hero Champion: {0}", T(info().name)) : group,
                  68.f, 27, champion ? sf::Color(255, 214, 115) : heading);
        if (kingGroups(king.serial) > 1)
            drawText(window, F("Group {0} of {1}", king.group + 1, kingGroups(king.serial)), 400.f, 104.f, 14, copy, true);
        drawKingGrid(true);
        drawButton(window, kingAction(0), T("Menu"), focused(W_KING_BACK));
        drawButton(window, KING_CONTROL_BUTTON, T(king.command ? "Command" : "Watch"), focused(W_KING_CONTROL));
        drawButton(window, kingAction(3), T("Skip"), focused(W_KING_SKIP));
        drawButton(window, kingAction(4), F("Speed: {0}x", king.speed), focused(W_KING_SPEED));
        return;
    }
    if (state == State::Battle && inBattle()) {
        drawBattleStage();
        drawPanel(window, {18.f, 379.f, 764.f, 127.f});
        const bool champion = kingChampion(king.invader);
        const bool awaitingCommand = kingWaiting();
        const auto battleLabel = champion && awaitingCommand ? F("Hero Champion: {0}", T(info().name))
            : F("Room {0} | Invader {1} of {2}", king.room + 1, king.invader + 1, king.party) +
              (kingGroups(king.serial) > 1 ? " | " + F("Group {0} of {1}", king.group + 1, kingGroups(king.serial)) : std::string());
        if (!awaitingCommand || !kingInParty())
            drawTextFit(window, battleLabel, 400.f, 385.f, 17, 720.f, champion && awaitingCommand ? sf::Color(255, 214, 115) : heading, true);
        if (kingDecreeAvailable() && (king.command || king.decreeArmed))
            drawButton(window, kingAction(2), T(king.decreeArmed ? "Decree ready" : "Arm royal decree"),
                       focused(W_KING_DECREE), !king.decreeArmed, "", 12);
        if (awaitingCommand && kingInParty()) {
            const int fi = partyOrder[partyCursor] - 3;
            drawTextFit(window, F("Command {0} · Choose a hero", foeName(foes()[fi])), 400.f, 386.f, 15, 720.f, heading, true);
            for (int i = 0; i < king.party; ++i) {
                if (king.trails[i].result) continue;
                drawButton(window, partyTargetButton(i), T(CLASSES[king.trails[i].hero.cls].name),
                           focused(W_KING_TARGET + i) || partyCommandTarget == i, true, "", 12);
            }
            if (partyCommandTarget >= 0) {
                const auto [intent, cd] = kingSpecial(fi);
                Enemy preview = foes()[fi]; preview.intent = intent;
                sf::Color color;
                drawButton(window, {514.f, 414.f, 116.f, 34.f}, T("Attack"), focused(W_KING_ATTACK));
                drawButton(window, {638.f, 414.f, 136.f, 34.f}, intent == Intent::Heavy ? T(heavyName(preview)) :
                           intentText(preview, color, true), focused(W_KING_SPECIAL), preview.cd[cd] == 0, "", 12);
            }
        } else if (awaitingCommand) {
            const int fi = actQueue.front();
            drawTextFit(window, F("Command {0}", foeName(foes()[fi])), 400.f, 406.f, 14, 700.f, copy, true);
            if (kingChoosingHeal) {
                for (int i = 0; i < foeCount(); ++i) {
                    if (!foes()[i].alive || foes()[i].hp >= foes()[i].maxHp ||
                        (baseEnemy(foes()[fi].kind) == EnemyKind::Slime && i != fi)) continue;
                    drawButton(window, kingBattleChoice(i), foeName(foes()[i]), focused(W_KING_TARGET + i));
                }
            } else {
                Enemy move = foes()[fi];
                const auto [intent, cooldown] = kingSpecial(fi);
                move.intent = intent;
                sf::Color color;
                bool enabled = move.cd[cooldown] == 0;
                if (intent == Intent::Heal) {
                    enabled = enabled && std::any_of(foes().begin(), foes().end(), [&](const Enemy& target) {
                        return target.alive && target.hp < target.maxHp &&
                               (baseEnemy(move.kind) != EnemyKind::Slime || &target == &foes()[fi]);
                    });
                }
                drawButton(window, kingBattleChoice(0), T("Attack"), focused(W_KING_ATTACK));
                const auto label = intent == Intent::Heavy ? std::string(heavyName(move)) : intentText(move, color, true);
                drawButton(window, kingBattleChoice(1), label, focused(W_KING_SPECIAL), enabled);
            }
        } else if (kingInParty()) {
            drawTextFit(window, F("Round {0}", partyRound + 1), 400.f, 420.f, 16, 710.f, copy, true);
        } else {
            const auto name = champion ? F("Hero Champion: {0}", T(info().name)) : std::string(T(info().name));
            drawTextFit(window, F("{0} | Level {1} | HP {2}/{3}", name, hero.level, hero.hp, hero.maxHp),
                        400.f, 426.f, 15, 720.f, champion ? sf::Color(255, 214, 115) : copy, true);
        }
        drawButton(window, kingAction(0), T(kingChoosingHeal ? "Back" : "Menu"), focused(W_KING_BACK));
        drawButton(window, KING_CONTROL_BUTTON, T(king.command ? "Command" : "Watch"), focused(W_KING_CONTROL));
        drawButton(window, kingAction(3), T("Skip"), focused(W_KING_SKIP));
        drawButton(window, kingAction(4), F("Speed: {0}x", king.speed), focused(W_KING_SPEED));
        return;
    }
    drawBackdrop();
    drawTitle(T(state == State::KingRecruit ? "Recruit defenders" : state == State::KingResults ? "Invasion results" : "Demon King"),
              18.f, 29, heading);
    if (state != State::KingStart)
        drawText(window, F("{0} DP | Defenses won: {1}", king.dp, king.wins), 400.f, 57.f, 15, copy, true);
    if (state != State::KingSetup && state != State::KingDifficulty)
        drawButton(window, kingAction(0), T(state == State::KingResults && king.showVictory ? "Main menu" : state == State::KingRecruit || state == State::KingManage || state == State::KingPerks || state == State::KingRoomMenu || state == State::KingHistory || state == State::KingHelp ? "Back" : "Menu"),
                   focused(W_KING_BACK));
    const float noticeY = state == State::KingRoomMenu ? 77.f : state == State::KingDungeon ? 402.f : 443.f;
    if (kingSaveFailed)
        drawTextFit(window, T("Campaign save unavailable."), 400.f, noticeY, 11, 750.f, sf::Color(255, 140, 140), true);
    else if (!toasts.empty() && toasts.front().title != T("Tip"))   // tips already show in their own box
        drawTextFit(window, toasts.front().text, 400.f, noticeY, 11, 750.f, copy, true);

    if (state == State::KingDifficulty) {
        drawTitle(T("Choose campaign difficulty"), 86.f, 23, heading);
        const int choices = difficultyOpen(ESCALATION_DIFFICULTY, 0) ? 4 : 3;
        for (int i = 0; i < choices; ++i)
            drawButton(window, kingDiffChoice(i), T(i == 3 ? "Infinite Escalation" : DIFFICULTIES[i].name),
                       focused(W_KING_DIFFICULTY + i) || (i == 3 ? kingNewEscalation : (kingNewDifficulty == i && !kingNewEscalation)));
        drawTextFit(window, T(kingNewEscalation ? "Hard rules. Invaders grow stronger with every invasion you win, and it never stops."
                                                : "After invasion 30 you can keep playing: invaders keep growing with every win."),
                    400.f, 392.f, 13, 720.f, copy, true);
        drawButton(window, kingAction(0), T("Back"), focused(W_KING_CANCEL));
        drawButton(window, kingAction(4), T(kingReplacing ? "Replace campaign" : "Start campaign"), focused(W_KING_CONFIRM));
        return;
    }
    if (state == State::KingStart) {
        drawTitle(T("Saved campaigns"), 86.f, 23, heading);
        for (int i = 0; i < KING_SAVE_SLOTS; ++i) {
            const auto& slot = kingSlots[i];
            const auto card = kingSlotCard(i);
            drawCard(window, card, focused(W_KING_SLOT + i), true, slot.used ? heading : sf::Color(110, 88, 132));
            std::string title, line;
            if (!slot.used) {
                title = F("Slot {0}: empty", i + 1);
                line = T("Start a new campaign here.");
            } else if (!slot.readable) {
                title = F("Slot {0}: unreadable save", i + 1);
                line = T("The file is kept as it is. Delete it to free the slot.");
            } else {
                const bool over = slot.lost && slot.rule != static_cast<int>(KingRule::Persistent);
                title = F("Slot {0}: {1}", i + 1, T(over ? "See the results" : "Continue campaign"));
                const std::string where = over ? F("Fell after {0} wins", slot.wins)
                    : slot.invading ? std::string(T("An invasion is under way."))
                    : slot.completed ? F("Won: {0} of {1} invasions. The defense goes on.", std::max(slot.wins, kingGoal()), kingGoal())
                    : F("Next: invasion {0} of {1}", std::min(slot.serial + 1, kingGoal()), kingGoal());
                line = F("{0} · {1} · {2}", T(DIFFICULTIES[slot.difficulty].name), T(KING_RULES[slot.rule]), where);
            }
            drawText(window, title, card.left + 12.f, card.top + 8.f, 16, heading);
            drawTextFit(window, line, card.left + 12.f, card.top + 38.f, 14, card.width - 24.f, copy);
            if (slot.used)
                drawButton(window, kingSlotDelete(i), T(kingDeleteArm == i ? "Sure? Delete" : "Delete"),
                           focused(W_KING_SLOT_DELETE + i), true, "", kingDeleteArm == i ? 11 : 14);
        }
        const int free = kingFreeSlot();
        drawTextFit(window, kingDeleteArm >= 0 ? F("Press Delete again to erase slot {0} for good.", kingDeleteArm + 1)
                            : free >= 0 ? std::string(T("A new campaign never replaces a saved one."))
                                        : std::string(T("All slots are in use. Delete a campaign to start a new one.")),
                    400.f, 384.f, 14, 720.f, kingDeleteArm >= 0 ? sf::Color(255, 160, 130) : copy, true);
        if (free >= 0) drawButton(window, kingAction(4), T("New campaign"), focused(W_KING_NEW_CAMPAIGN));
        return;
    }
    if (state == State::KingHelp) {
        drawTitle(T("Dungeon guide"), 88.f, 25, heading);
        const char* topics[] = {
            "Spend DP to build connected rooms and recruit defenders.",
            "Invaders follow connected rooms from the Entrance to the Throne.",
            "Defenders earn XP and can evolve. Matching families grant room bonuses.",
            "The Vault holds found gear. Each defender can equip one item.",
            "Events offer choices between invasions. Your defeat rule controls losses.",
            "Survive 30 invasions, then face the Final Assault.",
        };
        for (int i = 0; i < 6; ++i)
            drawWrapped(window, T(topics[i]), 88.f, 140.f + i * 47.f, 14, 624.f, 17.f, copy, 2);
        return;
    }
    if (state == State::KingHistory) {
        drawTitle(T("Invasion History"), 89.f, 24, heading);
        if (king.history.empty()) drawText(window, T("No invasions recorded."), 400.f, 170.f, 17, copy, true);
        else {
            const int start = kingHistoryPage * KING_HISTORY_PAGE;
            const int end = std::min(start + KING_HISTORY_PAGE, static_cast<int>(king.history.size()));
            for (int n = start; n < end; ++n) {
                const auto& entry = king.history[n];
                const sf::FloatRect r(49.f, 121.f + (n - start) * 64.f, 702.f, 61.f);
                drawCard(window, r, false);
                drawTextFit(window, F("Invasion {0} | {1} DP | Most damage: room {2}",
                                      entry.serial, entry.earned, entry.worst + 1),
                            r.left + 9.f, r.top + 3.f, 13, r.width - 18.f, heading);
                for (int i = 0; i < entry.count; ++i) {
                    const auto& trail = entry.heroes[i];
                    const auto& m = trail.hero;
                    const char* outcomes[] = {"Not reached", "Defeated", "Fled", "Won"};
                    std::string label = F("{0} | Lv {1} | {2} | {3}", T(CLASSES[m.cls].name), m.level,
                                          T(KING_PERSONALITIES[m.personality]), T(outcomes[trail.result]));
                    if (m.id) label = std::string(kingHeroName(m)) + " / " + label;
                    std::string path;
                    for (int j = 0; j < trail.length; ++j) {
                        if (j) path += "→";
                        path += std::to_string(trail.path[j] + 1);
                    }
                    drawTextFit(window, label, r.left + 9.f, r.top + 19.f + i * 13.f, 11, 418.f, copy);
                    drawTextFit(window, F("Path: {0}", path), r.left + 433.f, r.top + 19.f + i * 13.f, 11, 260.f, heading);
                }
            }
            if (kingHistoryPage > 0) drawButton(window, kingAction(1), T("Newer"), focused(W_KING_HISTORY_PREV));
            if (end < static_cast<int>(king.history.size())) drawButton(window, kingAction(4), T("Older"), focused(W_KING_HISTORY_NEXT));
        }
        return;
    }
    if (state == State::KingSetup) {
        drawTitle(T(kingReplacing ? "Replace saved campaign?" : "Choose a defeat rule"), 86.f, 23, heading);
        const std::string details[] = {
            T("A defeat ends the campaign."),
            F("A defeat ends the campaign. Current starting bonus: +{0} DP.", std::min(100, profile.demonKingBest / 3 * 10)),
            T("Keep the dungeon after defeat. Lose 30% DP and recover defenders."),
        };
        for (int i = 0; i < 3; ++i) {
            const auto r = kingPanelChoice(i);
            drawCard(window, r, focused(W_KING_RULE + i) || i == static_cast<int>(kingNewRule), true, heading);
            drawText(window, T(KING_RULES[i]), r.left + 10.f, r.top + 6.f, 15, heading);
            drawTextFit(window, details[i], r.left + 10.f, r.top + 30.f, 14, r.width - 20.f, copy);
        }
        drawButton(window, kingAction(0), T("Cancel"), focused(W_KING_CANCEL));
        drawButton(window, kingAction(4), T("Next"), focused(W_KING_CONFIRM));
        return;
    }
    if (state == State::KingPerks) {
        drawTitle(F("Demon King level {0} / XP {1}/180", king.level(), std::min(king.xp, 180)), 85.f, 23, heading);
        const int tier = kingPendingPerk();
        if (tier >= 0)
            drawTextFit(window, T("Death attempts one revival per defender per invasion."), 400.f, 411.f, 11, 720.f, copy, true);
        if (tier >= 0)
            drawTextFit(window, T("Death, Blood and Chaos use their highest chosen tier."),
                        400.f, 121.f, 13, 720.f, copy, true);
        for (int i = 0; i < (tier >= 0 ? 6 : 3); ++i) {
            const auto r = tier >= 0 ? kingPerkCard(i) : kingPanelChoice(i);
            if (tier >= 0) {
                drawCard(window, r, focused(W_KING_PERK + i), true, heading);
                drawText(window, T(KING_PATHS[i]), r.left + 10.f, r.top + 6.f, 16, heading);
                drawWrapped(window, T(KING_PERKS[i][tier]), r.left + 10.f, r.top + 30.f, 13, r.width - 20.f, 16.f, copy, 2);
            } else {
                const int choice = king.perks[i];
                drawText(window, F("Level {0}: {1}", 3 * (i + 1), T(choice >= 0 ? KING_PATHS[choice] : "Locked")),
                         r.left, r.top + 12.f, 17, copy);
            }
        }
        return;
    }
    if (state == State::KingManage) {
        drawTitle(T("Defenders"), 89.f, 23, heading);
        if (kingConfirmRemove) {
            drawText(window, T("Remove this defender? Their gear returns to the Vault."), 400.f, 183.f, 18, copy, true);
            const auto& unit = king.roster[kingManagedUnit];
            bool allowed = (!unit.gear.valid() || king.vault.size() < KING_VAULT_LIMIT) &&
                            kingHasCombat(king, kingOpenRooms(), unit.id);
            if (!allowed) drawText(window, T("Make room in the Vault or keep a throne defender."), 400.f, 232.f, 14, heading, true);
            drawButton(window, kingAction(4), T("Confirm"), focused(W_KING_CONFIRM), allowed);
            return;
        }
        for (int i = 0; !kingConfirmEvolution && i < static_cast<int>(king.roster.size()); ++i) {
            const auto& unit = king.roster[i];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            const auto r = kingManageCard(i);
            drawCard(window, r, focused(W_KING_UNIT + i) || i == kingManagedUnit, true, heading);
            window.draw(circ(4.f, KING_FAMILY_COLORS[static_cast<int>(KING_RECRUITS[unit.recruit].family)],
                             {r.left + 10.f, r.top + 17.f}));
            drawTextFit(window, F("#{0} {1} / Lv {2} / XP {3}", unit.id,
                                  T(ENEMIES[static_cast<int>(unit.evolved ? kingEvolution(base) : base)].name), unit.level(), unit.xp),
                        r.left + 21.f, r.top + 9.f, 13, r.width - 29.f, copy);
        }
        if (!king.roster.empty()) {
            const auto& unit = king.roster[kingManagedUnit];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            const auto evo = kingEvolution(base);
            if (!kingConfirmEvolution) {
                drawPanel(window, {24.f, 120.f, 211.f, 314.f});
                RS art;
                art.transform.translate(129.f, 235.f).scale(1.9f, 1.9f);
                drawEnemySprite(window, art, unit.evolved ? evo : base, time, false, 0.f, 0.f, sf::Color::White, MP_NONE, unit.awakened);
                drawTextFit(window, T(ENEMIES[static_cast<int>(unit.evolved ? evo : base)].name),
                            129.f, 254.f, 17, 190.f, heading, true);
                const int attack = ENEMIES[static_cast<int>(base)].atk + (unit.level() - 1) / 2 + (unit.evolved ? 3 : 0) + (unit.awakened ? 2 : 0) + kingGearStat(unit.gear, ST_ATK);
                drawText(window, F("Level {0} | ATK {1}", unit.level(), attack), 38.f, 292.f, 13, copy);
                drawText(window, F("HP {0}/{1}", unit.hp, kingDefenderMax(unit)), 38.f, 318.f, 13, copy);
                drawText(window, unit.level() == 5 ? T("Max level") : F("XP to next level: {0}", 12 - unit.xp % 12),
                         38.f, 343.f, 13, copy);
                drawText(window, unit.room < 0 ? T("Reserve") : F("Room {0}", unit.room + 1), 38.f, 369.f, 13, copy);
                drawTextFit(window, unit.gear.valid() ? T(itemName(unit.gear)) : T("No gear equipped"),
                            38.f, 397.f, 13, 184.f, heading);
                drawButton(window, kingAction(2), T("Gear"), focused(W_KING_GEAR));
                drawButton(window, kingAction(3), T("Remove defender"), focused(W_KING_REMOVE_UNIT), true, "", 12);
            }
            const bool ready = unit.level() == 5 && !unit.evolved && base != evo && king.dp >= kingEvolutionPrice(unit);
            if (kingConfirmEvolution && base != evo && !unit.evolved) {
                auto evolved = unit;
                evolved.evolved = true;
                drawText(window, T(ENEMIES[static_cast<int>(evo)].name), 400.f, 175.f, 24, heading, true);
                drawText(window, F("HP {0} → {1} / ATK +3 / Cost: {2} DP", kingDefenderMax(unit),
                                  kingDefenderMax(evolved), kingEvolutionPrice(unit)), 400.f, 225.f, 17, copy, true);
                drawText(window, T("Evolution requires level 5."), 400.f, 265.f, 15, copy, true);
                drawButton(window, kingAction(4), T("Confirm evolution"), focused(W_KING_CONFIRM), ready, "", 12);
            } else if (!kingConfirmEvolution && !king.dailyDay && unit.evolved && kingAwakenable(evo)) {
                drawTextFit(window, T(kingAwakenedDescription(evo)), 247.f, 416.f, 12, 520.f, heading);
                if (!unit.awakened) {
                    KingDefender awake = unit;
                    awake.awakened = true;
                    drawTextFit(window, F("If awakened: HP {0} > {1} · ATK +2 · 1 per room", kingDefenderMax(unit), kingDefenderMax(awake)),
                                247.f, 398.f, 12, 520.f, copy);
                }
                drawButton(window, kingAction(4), unit.awakened ? T("Awakened") : F("Awaken: {0} DP", kingAwakenCost(kingEvolution(KING_RECRUITS[unit.recruit].kind))),
                           focused(W_KING_AWAKEN_UNIT), kingCanAwakenDefender(kingManagedUnit), "", 12);
            } else if (!kingConfirmEvolution) drawButton(window, kingAction(4), T("Evolution"), focused(W_KING_EVOLVE),
                                                          base != evo && !unit.evolved);
        }
        return;
    }
    const auto drawPartyResults = [&](float y) {
        if (king.grouped) for (int i = 0; i < king.party; ++i) {
            const auto& trail = king.trails[i];
            const char* outcome = trail.result == 1 ? "Defeated" : trail.result == 2 ? "Fled" : "Reached the throne";
            drawTextFit(window, F("{0} · {1}", T(CLASSES[trail.hero.cls].name), T(outcome)),
                        146.f + 254.f * i, y, 14, 230.f, copy, true);
        }
    };
    if (state == State::KingResults && king.showVictory) {
        drawTitle(T("Final Assault defeated"), 106.f, 29, sf::Color(255, 215, 117));
        const auto best = std::max_element(king.roster.begin(), king.roster.end(),
            [](const KingDefender& a, const KingDefender& b) { return a.kills < b.kills; });
        int bestId = king.retiredBestId, bestKills = king.retiredBestKills;
        EnemyKind bestKind = king.retiredBestKind;
        if (best != king.roster.end() && best->kills > bestKills) {
            bestId = best->id;
            bestKills = best->kills;
            const auto base = KING_RECRUITS[best->recruit].kind;
            bestKind = best->evolved ? kingEvolution(base) : base;
        }
        const auto room = std::max_element(king.roomDamage.begin(), king.roomDamage.end());
        const std::string lines[] = {
            F("Invasions won: {0}", king.wins), F("Heroes defeated: {0}", king.totalKilled),
            F("Heroes who fled: {0}", king.totalFled), F("DP earned: {0}", king.totalDP),
            bestKills ? F("Best defender: #{0} {1} ({2} kills)", bestId, T(ENEMIES[static_cast<int>(bestKind)].name), bestKills)
                      : T("Best defender: none"),
            F("Best room: {0} ({1} damage)", room - king.roomDamage.begin() + 1, *room),
            F("Items found: {0}", king.totalItems), F("King level: {0}", king.level()),
        };
        for (int i = 0; i < 8; ++i)
            drawTextFit(window, lines[i], 96.f + (i % 2) * 351.f, 185.f + (i / 2) * 48.f, 16, 334.f, copy);
        drawPartyResults(390.f);
        drawTextFit(window, T("You won the campaign! Keep playing, or go back to the main menu. It stays saved."),
                    400.f, 148.f, 14, 720.f, sf::Color(255, 215, 117), true);
        drawButton(window, kingAction(4), T(!king.loot.empty() ? "Review loot" : "Keep playing"),
                   focused(!king.loot.empty() ? W_KING_LOOT : W_KING_NEXT));
        if (king.loot.empty()) drawButton(window, kingAction(3), T("New campaign"), focused(W_KING_NEW));
        return;
    }
    if (state == State::KingResults) {
        drawPartyResults(293.f);
        drawText(window, T(king.lost ? "The throne has fallen" : "Dungeon defended"), 400.f, 105.f, 26, heading, true);
        int count = 0, shown = 0;
        unsigned visited = king.entered;
        for (const auto& trail : king.trails) visited |= trail.visited;
        for (int room = 0; room < KING_ROOMS; ++room) {
            count += king.kills[room];
            if (!(visited & (1u << room)) && king.kills[room] == 0) continue;
            drawText(window, F("Room {0}: {1} defeated", room + 1, king.kills[room]),
                     48.f + 240.f * (shown % 3), 154.f + 33.f * (shown / 3), 15, copy);
            ++shown;
        }
        drawTextFit(window, F("Kills: {0} DP / Rooms: {1} DP / Defense: {2} DP / Total: {3} DP",
                    count * 30, king.treasureBonus, king.earned - count * 30 - king.treasureBonus - king.bounty - 10 * king.fled, king.earned),
                    400.f, 340.f, 16, 720.f, heading, true);
        drawText(window, F("Retreats: {0} DP | Bounties: {1} DP", 10 * king.fled, king.bounty), 400.f, 366.f, 13, copy, true);
        if (!king.lost && !king.dailyDay)
            drawTextFit(window, F("+1 cursed point · Total: {0}", king.cursedPoints), 400.f, 392.f,
                        14, 720.f, heading, true);
        const bool ended = king.lost && king.rule != KingRule::Persistent;
        if (king.lost && !ended) drawText(window, F("Defeat cost: {0} DP. Defenders are recovering.", king.lostDP),
                                           400.f, 393.f, 15, copy, true);
        if (king.lost) {
            constexpr const char* losses[] = {"Vault and defender gear lost.", "Gear returned to the Vault for your next Roguelite campaign.",
                                               "Vault and defender gear kept."};
            drawTextFit(window, T(losses[static_cast<int>(king.rule)]), 400.f, 416.f, 13, 720.f, copy, true);
        } else if (king.lootTaken) drawText(window, F("Gear captured: {0}", king.lootTaken), 400.f, 416.f, 13, copy, true);
        if (!king.loot.empty())
            drawButton(window, kingAction(4), T("Review loot"), focused(W_KING_LOOT));
        else drawButton(window, kingAction(4), T(ended ? "New campaign" : "Continue"), focused(ended ? W_KING_NEW : W_KING_NEXT));
        return;
    }
    if (state == State::KingRecruit) {
        for (int i = 0; i < static_cast<int>(std::size(KING_RECRUITS)); ++i) {
            const auto& recruit = KING_RECRUITS[i];
            const auto r = kingShopCard(i);
            drawCard(window, r, focused(W_KING_RECRUIT_ITEM + i) || kingSelectedRecruit == i, king.dp >= recruit.price &&
                     king.roster.size() < KING_ROSTER_LIMIT, sf::Color(144, 104, 186));
            RS art;
            art.transform.translate(r.left + 39.f, r.top + 36.f).scale(.9f, .9f);
            drawEnemySprite(window, art, recruit.kind, time);
            drawTextFit(window, T(ENEMIES[static_cast<int>(recruit.kind)].name), r.left + 78.f, r.top + 13.f, 16, 156.f, copy);
            window.draw(circ(4.f, KING_FAMILY_COLORS[static_cast<int>(recruit.family)], {r.left + 81.f, r.top + 49.f}));
            drawTextFit(window, F("{0} / {1} DP", T(KING_FAMILIES[static_cast<int>(recruit.family)]), recruit.price),
                        r.left + 93.f, r.top + 39.f, 12, r.width - 100.f, heading);
        }
        if (kingSelectedRecruit >= 0) {
            const auto& recruit = KING_RECRUITS[kingSelectedRecruit];
            const auto& stats = ENEMIES[static_cast<int>(recruit.kind)];
            drawTextFit(window, T(stats.ability), 400.f, 393.f, 13, 735.f, copy, true);
            std::string weak;
            for (int e = 0; e < ELEM_COUNT; ++e) if (stats.weak & bit(static_cast<Elem>(e))) {
                if (!weak.empty()) weak += ", ";
                weak += T(ELEM_NAMES[e]);
            }
            if (!weak.empty())
                drawTextFit(window, F("Takes more damage from {0}", weak), 400.f, 413.f, 12, 735.f, heading, true);
            const int price = recruit.price;
            KingDefender preview{0, kingSelectedRecruit, -1, 0, 0};
            const bool here = kingCanAssign(kingSelected, preview);
            if (king.roster.size() >= KING_ROSTER_LIMIT)
                drawTextFit(window, F("Roster full: {0}/{1} defenders", static_cast<int>(king.roster.size()), static_cast<int>(KING_ROSTER_LIMIT)),
                            30.f, 433.f, 12, 470.f, copy);
            else if (king.dp < price)
                drawTextFit(window, F("Needs {0} more DP", price - king.dp), 30.f, 433.f, 12, 470.f, copy);
            else
                drawTextFit(window, F("After buying: {0} DP left · {1} · Defenders {2}/{3}", king.dp - price,
                                      here ? F("Goes to room {0}", kingSelected + 1) : std::string(T("Goes to reserve")),
                                      static_cast<int>(king.roster.size()) + 1, static_cast<int>(KING_ROSTER_LIMIT)),
                            30.f, 433.f, 12, 470.f, copy);
            drawButton(window, kingAction(2), F("Buy: {0} DP", price), focused(W_KING_BUY),
                       king.dp >= price && king.roster.size() < KING_ROSTER_LIMIT, "", 13);
        }
        const auto damaged = std::find_if(king.roster.begin(), king.roster.end(),
            [this](const KingDefender& unit) { return unit.hp < kingDefenderMax(unit); });
        drawButton(window, kingAction(4), F("Heal one: {0} DP", KING_HEAL_COST), focused(W_KING_HEAL),
                   damaged != king.roster.end() && king.dp >= KING_HEAL_COST, "", 13);
        if (damaged != king.roster.end())
            drawTextRight(window, F("Next to heal: #{0}, HP {1} > {2}", damaged->id, std::max(0, damaged->hp), kingDefenderMax(*damaged)),
                          775.f, 441.f, 13, copy);
        return;
    }
    if (state == State::KingDungeon) {
        drawKingGrid(false);
        drawButton(window, kingBookButton(), T("Bestiary"), focused(W_KING_BOOK), true, "", 12);
        const bool final = kingFinalNext();
        drawButton(window, {727.f, 27.f, 41.f, 31.f}, T("?"), focused(W_KING_HELP));
        if (king.defense28()) {
            const int guard = kingGuard(king, king.built);
            if (guard >= 0)
                drawTextFit(window, F("Final guard: room {0}", guard + 1), 32.f, 83.f, 11, 237.f, heading);
        }
        drawTextFit(window, king.completed ? F("Invasion {0}", king.serial + 1) :
                    F("Invasion {0} / {1}", std::min(king.serial + 1, kingGoal()), kingGoal()),
                    32.f, 61.f, 14, 238.f, heading);
        const int groups = kingGroups(king.serial + 1);
        drawTextFit(window, (final ? T("Final Assault ahead · World calamity") : F("Threat: {0}", T(KING_THREATS[kingThreat()]))) +
                    (groups > 1 ? " · " + F("{0} hero groups", groups) : std::string()) +
                    (kingScalingPercent() > 0 ? " · " + F("Invaders +{0}%", kingScalingPercent()) : std::string()), 400.f, 327.f, 15, 738.f, heading, true);
        for (int i = 0; i < kingParty(); ++i) {
            const auto m = kingPreview(i);
            std::string label = F("{0} | Lv {1} | {2}", T(CLASSES[m.cls].name), m.level, T(KING_PERSONALITIES[m.personality]));
            if (m.id) label = F("Returning: {0}", kingHeroName(m)) + " / " + label;
            const bool champion = final && i == 2;
            if (champion) label = F("Hero Champion: {0}", label);
            if (i == 0 && kingParty() > 1) {
                label = F("Leader: {0}", label);
            }
            drawTextFit(window, label, 400.f, 348.f + 19.f * i, 13, 738.f,
                        champion ? sf::Color(255, 214, 115) : copy, true);
        }
        const char* actions[] = {"Menu", "Defenders", "King perks", "Recruit", "Start invasion"};
        const int ids[] = {W_KING_BACK, W_KING_MANAGE, W_KING_PERKS, W_KING_SHOP, W_KING_START};
        for (int i = 0; i < 5; ++i) drawButton(window, kingAction(i), T(actions[i]), focused(ids[i]), true, "", 12);
        const bool scouting = king.scoutUntil > king.serial;
        const char* extras[] = {"Invasion History", "Achievements", "Options", "Exit", scouting ? "Spy reports" : "Vault"};
        const int extraIds[] = {W_KING_HISTORY, W_KING_MEDALS, W_KING_OPTIONS, W_KING_EXIT, scouting ? W_KING_SCOUT : W_KING_VAULT};
        if (scouting) drawButton(window, {647.f, 322.f, 127.f, 30.f}, T("Vault"), focused(W_KING_VAULT), true, "", 12);
        for (int i = 0; i < 5; ++i) drawButton(window, kingExtra(i), T(extras[i]), focused(extraIds[i]), true, "", 12);
        return;
    }
    if (state != State::KingRoomMenu) return;
    const bool built = king.built & (1u << kingSelected);
    drawTitle(F("Room {0}", kingSelected + 1), 105.f, 27, heading);
    if (!built) {
        const int cost = 20 + 5 * __builtin_popcount(king.built);
        std::string neighbors;
        for (int i = 0; i < KING_ROOMS; ++i) if ((king.built & (1u << i)) && kingAdjacent(kingSelected, i)) {
            if (!neighbors.empty()) neighbors += ", ";
            neighbors += F("Room {0}", i + 1);
        }
        drawPanel(window, {112.f, 171.f, 576.f, 140.f});
        drawText(window, F("Build a Combat room for {0} DP", cost), 400.f, 195.f, 18, heading, true);
        if (king.defense28()) drawKingEditPreview(king.built | (1u << kingSelected), 282.f);
        drawTextFit(window, neighbors.empty() ? T("Build next to an existing room.") : F("Connects to: {0}", neighbors),
                    400.f, 240.f, 13, 545.f, copy, true);
        drawButton(window, kingAction(4), F("Build: {0} DP", cost), focused(W_KING_BUILD), !neighbors.empty() && king.dp >= cost);
        return;
    }
    const auto bonuses = kingSynergies(kingSelected);
    for (int i = 0; i < 5; ++i) if (bonuses[i]) {
        drawTextFit(window, F("{0}: +{1}% {2}", T(KING_FAMILIES[i]), bonuses[i], T(KING_FAMILY_STATS[i])),
                    400.f, 145.f, 13, 720.f, KING_FAMILY_COLORS[i], true);
        break;
    }
    if (kingSelected == KING_THRONE && !king.dailyDay) {
        drawTextFit(window, F("Cursed points: {0}", king.cursedPoints), 400.f, 170.f, 13, 400.f, heading, true);
        for (int ruler = 0; ruler < KR_COUNT; ++ruler) {
            const auto card = kingRoyalButton(ruler);
            const int tier = king.royal[ruler];
            const auto name = T(ruler == KR_KING ? "Demon King" : "Demon Queen");
            const auto status = tier == 2 ? T("Awakened") : F(tier == 0 ? "Evolve: {0} cursed points" : "Awaken: {0} cursed points", KING_ROYAL_COST[tier]);
            drawTextFit(window, F("{0} · {1}", name, status), card.left + card.width / 2.f,
                        card.top - 19.f, 15, card.width, heading, true);
            drawButton(window, card, T(kingRoyalDescription(ruler, tier)), focused(W_KING_AWAKEN_ROYAL + ruler),
                       tier < 2 && king.cursedPoints >= KING_ROYAL_COST[tier], "", 11);
        }
    }
    if (kingSelected != 0 && kingSelected != KING_THRONE)
        drawButton(window, kingAction(4), F("Remove: +{0} DP", kingRoomUpgradeRefund(kingSelected)), focused(W_KING_REMOVE), true, "", 12);
    if (kingSelected != 0) {
        const auto& slot = king.slots[kingSelected];
        const int cost = kingUpgradeCost(slot.level);
        const auto effect = kingUpgradeEffect(slot.type, cost ? slot.level + 1 : slot.level);
        const auto level = cost ? F("Level {0} to {1} · {2}", slot.level, slot.level + 1, effect)
                                : F("Room level {0} · {1}", slot.level, effect);
        drawTextFit(window, level, 400.f, kingSelected == KING_THRONE && !king.dailyDay ? 151.f : 162.f, 13, 730.f, heading, true);
        if (cost)
            drawButton(window, kingAction(3), F("Upgrade: {0} DP", cost), focused(W_KING_UPGRADE), king.dp >= cost, "", 12);
    }
    if (king.defense28() && kingRoomCapacity(kingSelected) && kingSelected != KING_THRONE) {
        const auto slots = kingWeightSlots(king, king.built, kingSelected);
        drawTextFit(window, F("{0} light / {1} medium / {2} heavy", slots[0], slots[1], slots[2]),
                    400.f, 231.f, 11, 735.f, heading, true);
    }
    if (kingRoomCapacity(kingSelected) > 0) {
        const int used = kingRoomCount(kingSelected), cap = kingRoomCapacity(kingSelected);
        std::string rules = F("Places: {0}/{1} used, {2} free", used, cap, std::max(0, cap - used));
        if (std::any_of(king.roster.begin(), king.roster.end(), [](const KingDefender& unit) { return unit.awakened; }))
            rules += " · " + std::string(T("1 awakened defender per room"));
        rules += " · " + std::string(T("Select to assign or move to reserve"));
        drawTextFit(window, rules, 400.f, 215.f, 13, 740.f, copy, true);
    }
    int visible = 0;
    for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) {
        const auto& unit = king.roster[i];
        if (!kingRoomShows(unit)) continue;
        const auto r = kingUnitCard(visible++);
        const bool ready = unit.hp > 0 && !unit.recovery;
        const bool assigned = unit.room == kingSelected;
        const bool available = ready && kingCanAssign(kingSelected, unit);
        drawCard(window, r, focused(W_KING_UNIT + i), assigned || available, assigned ? heading : sf::Color(110, 88, 132));
        const auto base = KING_RECRUITS[unit.recruit].kind;
        const char* name = ENEMIES[static_cast<int>(unit.evolved ? kingEvolution(base) : base)].name;
        drawTextFit(window, F("#{0} {1} / Lv {2}", unit.id, T(name), unit.level()), r.left + 7.f, r.top + 3.f, 13, 226.f, copy);
        std::string status = unit.room < 0 ? T("Reserve") : F("Room {0}", unit.room + 1);
        status += " | " + (!ready ? std::string(T("Needs healing")) : F("HP {0}/{1}", unit.hp, kingDefenderMax(unit)));
        if (ready && !assigned && !available) {   // say why, not only with a darker card
            const bool awakeClash = unit.awakened && std::any_of(king.roster.begin(), king.roster.end(),
                [&](const KingDefender& other) { return &other != &unit && other.room == kingSelected && other.awakened; });
            status += " | " + std::string(T(awakeClash ? "Room has an awakened one"
                                           : kingRoomCount(kingSelected) >= kingRoomCapacity(kingSelected) ? "Room full"
                                           : "No place for its size"));
        }
        drawTextFit(window, status, r.left + 7.f, r.top + 21.f, 11, 226.f, heading);
    }
    if (!visible && kingRoomCapacity(kingSelected))
        drawTextFit(window, T("This room is empty. Recruit defenders or move one here from reserve."),
                    400.f, 279.f, 14, 735.f, copy, true);
    if (kingSelected != KING_THRONE) {
        for (int i = 0; i < 5; ++i) {
            const auto type = KING_EDIT_TYPES[i];
            const int cost = type == king.slots[kingSelected].type ? 0 : kingRoomPrice(type);
            drawButton(window, kingTypeCard(i), F("{0}: {1} DP", T(KING_ROOM_NAMES[static_cast<int>(type)]), type == king.slots[kingSelected].type ? cost : cost - kingRoomUpgradeRefund(kingSelected)),
                       focused(W_KING_SET_ROOM + i), king.dp + kingRoomUpgradeRefund(kingSelected) >= cost, "", 12);
        }
    }
    if (king.defense28() && kingSelected != 0 && kingSelected != KING_THRONE)
        drawKingEditPreview(king.built & ~(1u << kingSelected), 447.f);
    if (king.slots[kingSelected].type == KingRoom::Trap) {   // the exact change, before paying for it
        const int scale = 100 + 25 * (king.slots[kingSelected].level - 1);
        drawTextFit(window, king.slots[kingSelected].upgraded ? F("Trap hits each hero for {0} damage", 28 * scale / 100)
                                                              : F("Trap upgrade: damage per hero {0} > {1}", 16 * scale / 100, 28 * scale / 100),
                    400.f, 250.f, 14, 735.f, copy, true);
    }
    if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
        drawButton(window, kingAction(2), F("Upgrade trap: {0} DP", KING_TRAP_UPGRADE), focused(W_KING_TRAP),
                   king.dp >= KING_TRAP_UPGRADE, "", 12);

}

