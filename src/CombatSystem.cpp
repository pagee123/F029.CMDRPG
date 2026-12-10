#include "CombatSystem.hpp"

#include <algorithm>
#include <random>
#include "Random.hpp"

namespace combat {

const SkillInfo* chooseMonsterSkill(
    const Character& monster,
    const std::vector<SkillInfo>& skills,
    bool isBoss
) {
    if (!monster.isAlive() || skills.empty()) {
        return nullptr;
    }

    // 若血量低於 45% 且有回血技，提高施放回血技的機率
    bool lowHp = monster.getHp() * 100 < monster.getMaxHp() * 45;
    if (lowHp) {
        std::vector<const SkillInfo*> healSkills;
        for (const auto& s : skills) {
            if (s.effectType == SkillEffectType::HealHp) {
                healSkills.push_back(&s);
            }
        }
        if (!healSkills.empty() && chance(isBoss ? 60 : 45)) {
            std::uniform_int_distribution<size_t> dist(0, healSkills.size() - 1);
            return healSkills[dist(rngEngine())];
        }
    }

    int castChance = isBoss ? 45 : 30;
    if (!chance(castChance)) {
        return nullptr;
    }

    std::uniform_int_distribution<size_t> dist(0, skills.size() - 1);
    return &skills[dist(rngEngine())];
}

SkillCastResult applySkill(
    Character& caster,
    Character& target,
    const SkillInfo& skill
) {
    SkillCastResult result;
    result.usedSkill = true;
    result.casterName = caster.getName();
    result.targetName = target.getName();
    result.skillName = skill.name;
    result.effectType = skill.effectType;

    int hitCount = std::max(1, skill.hits);

    switch (skill.effectType) {
        case SkillEffectType::PhysicalDamage: {
            int rawDmg = static_cast<int>(caster.getAtk() * skill.power) + (target.getDef() / 2);
            int beforeHp = target.getHp();
            target.takeDamage(rawDmg);
            int dealt = std::max(1, beforeHp - target.getHp());
            result.totalDamage = dealt;
            result.hits.push_back(HitRecord{1, dealt, false});
            break;
        }
        case SkillEffectType::MagicDamage: {
            int magicPower = static_cast<int>(caster.getMatk() * skill.power);
            int netMagic = std::max(1, magicPower - target.getMdef());
            int beforeHp = target.getHp();
            target.takeDamage(netMagic + target.getDef());
            int dealt = std::max(1, beforeHp - target.getHp());
            result.totalDamage = dealt;
            result.hits.push_back(HitRecord{1, dealt, false});
            break;
        }
        case SkillEffectType::HealHp: {
            int healAmt = (skill.power <= 1.0)
                ? std::max(1, static_cast<int>(caster.getMaxHp() * skill.power))
                : std::max(1, static_cast<int>(caster.getMatk() * skill.power));
            int beforeHp = caster.getHp();
            caster.heal(healAmt);
            result.healedAmount = std::max(0, caster.getHp() - beforeHp);
            break;
        }
        case SkillEffectType::MultiHitStrike: {
            int critChance = std::min(80, 20 + caster.getLuk() * 2);
            for (int hit = 1; hit <= hitCount && target.isAlive(); ++hit) {
                int rawDmg = static_cast<int>(caster.getAtk() * skill.power);
                bool isCrit = chance(critChance);
                if (isCrit) {
                    rawDmg = static_cast<int>(rawDmg * 1.5);
                }
                int beforeHp = target.getHp();
                target.takeDamage(rawDmg);
                int dealt = std::max(1, beforeHp - target.getHp());
                result.totalDamage += dealt;
                result.hits.push_back(HitRecord{hit, dealt, isCrit});
            }
            break;
        }
    }

    return result;
}

} // namespace combat