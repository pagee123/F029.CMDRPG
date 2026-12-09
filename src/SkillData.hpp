#pragma once

#include <string>
#include <vector>
#include "GameTypes.hpp"

enum class SkillEffectType {
    PhysicalDamage, // 物理傷害（可穿透部分防禦）
    MagicDamage,    // 魔法傷害
    HealHp,         // 回復生命
    MultiHitStrike  // 多段物理攻擊
};

struct SkillInfo {
    std::string name;
    int mpCost;
    SkillEffectType effectType;
    double power;       // 傷害倍率或回復比例/倍率
    int hits = 1;       // 攻擊段數
    std::string desc;
};

// 取得指定職業的技能清單
const std::vector<SkillInfo>& getJobSkills(JobType job);