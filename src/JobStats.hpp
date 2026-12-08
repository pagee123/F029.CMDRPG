#pragma once

#include <string>
#include "GameTypes.hpp"

struct JobStats {
    int hp;
    int mp;
    int atk;
    int matk;
    int def;
    int mdef;
    int agi;
    int luk;
};

// 取得職業中文名稱
std::string getJobName(JobType type);

// 取得 Lv.1 初始數值
JobStats getJobBaseStats(JobType type);

// 取得每升 1 級的成長數值
JobStats getJobGrowthStats(JobType type);