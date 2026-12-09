#pragma once

#include <string>
#include <vector>

enum class ItemEffectType {
    HealHp,      // 回復固定量 HP
    HealMp,      // 回復固定量 MP
    HealHpRatio, // 回復最大 HP 比例（例如 0.5 = 50%）
    FullRestore  // 完全回復 HP 與 MP
};

struct ItemInfo {
    std::string id;
    std::string name;
    ItemEffectType effectType;
    double power;
    std::string desc;
};

// 取得所有道具清單
const std::vector<ItemInfo>& getAllItems();

// 依 id 查詢道具資料，找不到回傳 nullptr
const ItemInfo* findItemById(const std::string& id);