#pragma once

#include <string>
#include <vector>
#include <utility>
#include "Character.hpp"
#include "SkillData.hpp"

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
    std::vector<SkillInfo> skills = {};

    // 轉換成實際戰鬥用的 Character 物件
    Character createInstance() const;
};

struct DungeonZone {
    int id = 0;
    std::string name;
    int minLv = 1;
    int maxLv = 1;
    std::vector<MonsterTemplate> normalMonsters;
    MonsterTemplate boss;

    DungeonZone(
        int zoneId,
        std::string zoneName,
        int minLevel,
        int maxLevel,
        std::vector<MonsterTemplate> monsters,
        MonsterTemplate bossMonster
    )
        : id(zoneId),
          name(std::move(zoneName)),
          minLv(minLevel),
          maxLv(maxLevel),
          normalMonsters(std::move(monsters)),
          boss(std::move(bossMonster)) {}
};

// 取得所有地下城區域清單
const std::vector<DungeonZone>& getAllDungeons();