#include "SkillData.hpp"

const std::vector<SkillInfo>& getJobSkills(JobType job) {
    static const std::vector<SkillInfo> warriorSkills = {
        { "破甲重擊", 8,  SkillEffectType::PhysicalDamage, 1.6,  1, "造成 1.6 倍物攻傷害，並無視部分防禦" },
        { "戰意怒吼", 10, SkillEffectType::HealHp,         0.25, 1, "恢復 25% 最大 HP" }
    };

    static const std::vector<SkillInfo> mageSkills = {
        { "烈焰衝擊", 12, SkillEffectType::MagicDamage,    1.8,  1, "以魔攻造成 1.8 倍魔法傷害" },
        { "奧術治癒", 10, SkillEffectType::HealHp,         1.5,  1, "以 1.5 倍魔攻恢復 HP" }
    };

    static const std::vector<SkillInfo> rogueSkills = {
        { "暗影連擊", 9,  SkillEffectType::MultiHitStrike, 0.95, 2, "連續斬擊 2 次，每次造成 0.95 倍物攻傷害" },
        { "煙霧疾走", 8,  SkillEffectType::PhysicalDamage, 1.2,  1, "造成 1.2 倍物攻傷害" }
    };

    static const std::vector<SkillInfo> emptySkills;

    switch (job) {
        case JobType::Warrior: return warriorSkills;
        case JobType::Mage:    return mageSkills;
        case JobType::Rogue:   return rogueSkills;
        default:               return emptySkills;
    }
}