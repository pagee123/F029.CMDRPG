#include "LootSystem.hpp"

#include <random>
#include "ItemData.hpp"
#include "Random.hpp"

namespace {

void tryAddItem(
    std::vector<loot::DroppedItem>& outDrops,
    const std::string& itemId,
    int count = 1
) {
    if (count <= 0) {
        return;
    }
    const ItemInfo* info = findItemById(itemId);
    if (info == nullptr) {
        return;
    }
    outDrops.push_back(loot::DroppedItem{itemId, info->name, count});
}

} // namespace

namespace loot {

std::vector<DroppedItem> rollBattleDrops(bool isBossBattle) {
    std::vector<DroppedItem> drops;

    if (isBossBattle) {
        tryAddItem(drops, "greater_elixir", 1);
        if (chance(50)) {
            tryAddItem(drops, "mist_dew", 1);
        }
    } else {
        if (chance(35)) {
            tryAddItem(drops, "hp_potion", 1);
        } else if (chance(50)) {
            tryAddItem(drops, "mp_potion", 1);
        }
    }

    return drops;
}

} // namespace loot