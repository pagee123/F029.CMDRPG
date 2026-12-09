#pragma once

#include <string>
#include <vector>

namespace loot {

struct DroppedItem {
    std::string itemId;
    std::string name;
    int count = 1;
};

// 依是否為 Boss 戰抽獎回傳戰利品清單（僅包含確認存在於 ItemData 的道具）
std::vector<DroppedItem> rollBattleDrops(bool isBossBattle);

} // namespace loot