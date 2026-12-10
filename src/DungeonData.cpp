#include "DungeonData.hpp"

Character MonsterTemplate::createInstance() const {
    return Character(
        name,
        JobType::Monster,
        lv,
        expReward,
        hp, hp,
        mp, mp,
        atk, matk,
        def, mdef,
        agi, luk
    );
}

const std::vector<DungeonZone>& getAllDungeons() {
    static const std::vector<DungeonZone> dungeons = {
        // 第 0 區：LV 1 ~ 10
        {
            0,
            "迷霧地牢・淺層",
            1, 10,
            {
                // 名稱, isBoss, lv, exp, hp, mp, atk, matk, def, mdef, agi, luk, skills
                { "史萊姆", false, 1, 15, 45, 0, 10, 2, 3, 2, 5, 3, {} },
                {
                    "地牢哥布林", false, 4, 30, 75, 10, 16, 4, 6, 4, 11, 6,
                    {
                        { "快刀突刺", 0, SkillEffectType::PhysicalDamage, 1.25, 1, "快速突刺造成 1.25 倍物理傷害" }
                    }
                },
                {
                    "骷髏兵", false, 8, 55, 115, 15, 24, 6, 11, 6, 9, 5,
                    {
                        { "骨刺連擊", 0, SkillEffectType::MultiHitStrike, 0.75, 2, "揮舞骨刺進行 2 次連擊" }
                    }
                }
            },
            {
                "【BOSS】腐敗石像鬼", true, 10, 150, 260, 50, 34, 18, 16, 14, 14, 10,
                {
                    { "石化重拳", 0, SkillEffectType::PhysicalDamage, 1.35, 1, "沉重一擊造成 1.35 倍物理傷害" },
                    { "暗影震波", 0, SkillEffectType::MagicDamage, 1.30, 1, "釋放暗影衝擊造成 1.3 倍魔法傷害" }
                }
            }
        },
        // 第 1 區：LV 11 ~ 20
        {
            1,
            "幽暗礦坑・中層",
            11, 20,
            {
                { "洞穴蝙蝠群", false, 12, 90, 170, 20, 36, 12, 14, 14, 24, 12, {} },
                {
                    "重甲獸人", false, 16, 140, 250, 20, 48, 10, 24, 12, 13, 8,
                    {
                        { "巨斧裂擊", 0, SkillEffectType::PhysicalDamage, 1.30, 1, "劈出強力一擊造成 1.3 倍物理傷害" }
                    }
                },
                {
                    "暗影術士", false, 19, 180, 210, 90, 22, 54, 15, 26, 19, 15,
                    {
                        { "暗影箭", 0, SkillEffectType::MagicDamage, 1.25, 1, "發射暗影箭造成 1.25 倍魔法傷害" }
                    }
                }
            },
            {
                "【BOSS】深淵熔岩巨魔", true, 20, 450, 580, 100, 68, 35, 32, 26, 18, 14,
                {
                    { "熔岩爆裂", 0, SkillEffectType::MagicDamage, 1.35, 1, "引爆熔岩造成 1.35 倍魔法傷害" },
                    { "餘燼自療", 0, SkillEffectType::HealHp, 0.20, 1, "吸收餘燼恢復 20% 最大 HP" }
                }
            }
        },
        // 第 2 區：LV 21 ~ 30
        {
            2,
            "遺忘神殿・深層",
            21, 30,
            {
                {
                    "墮落騎士", false, 23, 260, 380, 50, 74, 25, 38, 28, 22, 16,
                    {
                        { "破甲斬", 0, SkillEffectType::PhysicalDamage, 1.30, 1, "斬擊造成 1.3 倍物理傷害" }
                    }
                },
                {
                    "巫妖祭司", false, 27, 340, 340, 160, 30, 86, 24, 44, 25, 20,
                    {
                        { "死靈魂火", 0, SkillEffectType::MagicDamage, 1.30, 1, "釋放魂火造成 1.3 倍魔法傷害" },
                        { "亡靈汲取", 0, SkillEffectType::HealHp, 0.25, 1, "汲取魔力恢復 25% 最大 HP" }
                    }
                }
            },
            {
                "【BOSS】迷霧古龍・埃雷波斯", true, 30, 1000, 1200, 250, 110, 95, 52, 48, 32, 25,
                {
                    { "迷霧吐息", 0, SkillEffectType::MagicDamage, 1.40, 1, "噴吐迷霧造成 1.4 倍魔法傷害" },
                    { "古龍雙爪", 0, SkillEffectType::MultiHitStrike, 0.80, 2, "以雙爪連續撕裂目標 2 次" }
                }
            }
        }
    };

    return dungeons;
}