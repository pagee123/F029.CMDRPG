#pragma once

#include <string>
#include <vector>
#include "Character.hpp"

struct MonsterTemplate {
    std::string name;
    bool isBoss;
    int lv;
    int expReward;   // 擊敗後獲得的經驗值
    int hp;
    int mp;
    int atk;
    int matk;
    int def;
    int mdef;
    int agi;
    int luk;

    // 轉換成實際戰鬥用的 Character 物件
    Character createInstance() const;
};

struct DungeonZone {
    int id;                 // 0 = 第一區, 1 = 第二區...
    std::string name;       // 例如："迷霧森林外圍"
    int minLv;
    int maxLv;
    std::vector<MonsterTemplate> normalMonsters;
    MonsterTemplate boss;
};

// 取得所有地下城區域清單
const std::vector<DungeonZone>& getAllDungeons();