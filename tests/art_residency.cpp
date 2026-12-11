// Focused runtime regression. Run with an isolated XDG_DATA_HOME under Linux.
#include "../src/persist.hpp"
#include <cassert>

int main() {
    assert(loadFont());
    Game game;
    for (const auto& blob : ART_BLOBS) assert(findArtBlob(blob.name) == &blob);
    assert(!findArtBlob("unknown_texture_for_test"));
    assert(g_art.baseIdleTried == 0);
    assert(std::none_of(std::begin(g_art.monster), std::end(g_art.monster), [](const ArtPic& p) { return p.ok; }));
    for (const auto& pic : g_art.monSkinIdle) assert(!pic.ok);

    // Enable all skins without making all idle pictures resident.
    g_art.setMonsterSkins(Art::skinArtMask());
    for (const auto& pic : g_art.monSkinIdle) assert(!pic.ok);
    const auto dragon = EnemyKind::Dragon;
    const int id = static_cast<int>(dragon);
    const auto* painted = g_art.monsterPic(dragon);
    assert(painted == &g_art.monSkinIdle[id] && painted->ok);
    assert(!g_art.monster[id].ok);
    for (int k = 0; k < ENEMY_KINDS; ++k)
        if (k != id) assert(!g_art.monSkinIdle[k].ok);

    const unsigned battleKinds = (1u << id) | (1u << MAGMA_POSES);
    g_art.loadMonsterPoses(battleKinds);
    const auto* attack = g_art.foePosePic(dragon, false, MP_ATTACK);
    assert(attack && (g_art.posesSkinned & (1u << id)));
    sf::Image expected;
    const auto* blob = findArtBlob("mon_dragon_skin_attack");
    assert(blob && expected.loadFromMemory(blob->data, blob->size));
    const auto actual = attack->tex.copyToImage();
    const auto size = actual.getSize();
    assert(size == expected.getSize());
    assert(std::equal(actual.getPixelsPtr(), actual.getPixelsPtr() + 4u * size.x * size.y, expected.getPixelsPtr()));
    assert(g_art.foePosePic(dragon, true, MP_IDLE));
    g_art.setMonsterSkins(0);
    g_art.loadMonsterPoses(battleKinds);
    assert(!(g_art.posesSkinned & (1u << id)) && !g_art.monSkinIdle[id].ok);
    assert(g_art.monsterPic(dragon) == &g_art.monster[id]);
    g_art.unloadMonsterIdle();
    assert(!g_art.monster[id].ok && g_art.baseIdleTried == 0);
    g_art.enabled = false;
    assert(!g_art.monsterPic(dragon) && !g_art.lazyPic("bg_bar"));
    g_art.enabled = true;
    for (int i = 0; i < THEME_COUNT; ++i) assert(g_art.bgPic(i));
    assert(g_art.servicePic(g_art.fireMotion, "firemotion_", FIREMOTION_FRAME_END_MS, 0.f));
    assert(g_art.servicePic(g_art.smithMotion, "smithmotion_", SMITHMOTION_FRAME_END_MS, 0.f));

    // The tavern holds its background pointer while looking up other sprites.
    const auto* bg = g_art.lazyPic("bg_bar");
    assert(bg && bg->ok);
    const auto handle = bg->tex.getNativeHandle();
    for (int i = 0; i < 18; ++i) g_art.lazyPic("missing_cache_entry_" + std::to_string(i));
    assert(bg == g_art.lazyPic("bg_bar") && bg->tex.getNativeHandle() == handle);
    for (int i = 0; i < 122; ++i) {
        g_art.finishArtFrame();
        assert(g_art.lazyPic("bg_bar")->tex.getNativeHandle() == handle);
    }
    assert(g_art.lazy.size() == 1);
    game.window.close();
    std::cout << "Art residency, skin, and cache checks passed\n";
    return 0;
}
