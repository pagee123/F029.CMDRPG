#include "DungeonData.hpp"

Character MonsterTemplate::createInstance() const {
    return Character(
        name,
        JobType::Monster,
        lv,
        expReward,  // 怪物身上用 exp_ 欄位存放擊敗掉落的經驗值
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
                // 名稱,     isBoss, lv, exp, hp, mp, atk, matk, def, mdef, agi, luk
                { "史萊姆",     false, 1,  15,  45,  0, 10,  2,  3,  2,  5,  3 },
                { "地牢哥布林", false, 4,  30,  75, 10, 16,  4,  6,  4, 11,  6 },
                { "骷髏兵",     false, 8,  55, 115, 15, 24,  6, 11,  6,  9,  5 }
            },
            { "【BOSS】腐敗石像鬼", true, 10, 150, 260, 50, 34, 18, 16, 14, 14, 10 }
        },
        // 第 1 區：LV 11 ~ 20
        {
            1,
            "幽暗礦坑・中層",
            11, 20,
            {
                { "洞穴蝙蝠群", false, 12,  90, 170, 20, 36, 12, 14, 14, 24, 12 },
                { "重甲獸人",   false, 16, 140, 250, 20, 48, 10, 24, 12, 13,  8 },
                { "暗影術士",   false, 19, 180, 210, 90, 22, 54, 15, 26, 19, 15 }
            },
            { "【BOSS】深淵熔岩巨魔", true, 20, 450, 580, 100, 68, 35, 32, 26, 18, 14 }
        },
        // 第 2 區：LV 21 ~ 30
        {
            2,
            "遺忘神殿・深層",
            21, 30,
            {
                { "墮落騎士",   false, 23, 260, 380, 50, 74, 25, 38, 28, 22, 16 },
                { "巫妖祭司",   false, 27, 340, 340, 160, 30, 86, 24, 44, 25, 20 }
            },
            { "【BOSS】迷霧古龍・埃雷波斯", true, 30, 1000, 1200, 250, 110, 95, 52, 48, 32, 25 }
        }
    };

    return dungeons;
}