#include "ItemData.hpp"

const std::vector<ItemInfo>& getAllItems() {
    static const std::vector<ItemInfo> items = {
        { "hp_potion",      "初級生命藥水", ItemEffectType::HealHp,      45.0, "恢復 45 點 HP" },
        { "mp_potion",      "初級魔力藥水", ItemEffectType::HealMp,      25.0, "恢復 25 點 MP" },
        { "greater_elixir", "高級秘藥",     ItemEffectType::HealHpRatio, 0.6,  "恢復 60% 最大 HP" },
        { "mist_dew",       "迷霧靈露",     ItemEffectType::FullRestore, 1.0,  "完全恢復 HP 與 MP" }
    };
    return items;
}

const ItemInfo* findItemById(const std::string& id) {
    for (const auto& item : getAllItems()) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}