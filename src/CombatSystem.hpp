#pragma once

#include <string>
#include <vector>
#include "Character.hpp"
#include "SkillData.hpp"

namespace combat {

struct HitRecord {
    int hitNumber = 1;
    int amount = 0;
    bool isCrit = false;
};

struct SkillCastResult {
    bool usedSkill = false;
    std::string casterName;
    std::string targetName;
    std::string skillName;
    SkillEffectType effectType = SkillEffectType::PhysicalDamage;

    int totalDamage = 0;
    int healedAmount = 0;
    std::vector<HitRecord> hits;
};

// 挑選怪物本回合要施放的技能；若回傳 nullptr 代表改用一般攻擊
const SkillInfo* chooseMonsterSkill(
    const Character& monster,
    const std::vector<SkillInfo>& skills,
    bool isBoss
);

// 執行技能並更新施放者/目標狀態，不直接輸出到螢幕
SkillCastResult applySkill(
    Character& caster,
    Character& target,
    const SkillInfo& skill
);

} // namespace combat