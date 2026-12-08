#include "JobStats.hpp"

std::string getJobName(JobType type) {
    switch (type) {
        case JobType::Warrior: return "戰士";
        case JobType::Mage:    return "法師";
        case JobType::Rogue:   return "盜賊";
        default:               return "冒險者";
    }
}

JobStats getJobBaseStats(JobType type) {
    switch (type) {
        case JobType::Warrior:
            return { 140, 30, 18, 5, 12, 6, 9, 7 };
        case JobType::Mage:
            return { 85, 110, 6, 22, 5, 13, 10, 9 };
        case JobType::Rogue:
            return { 105, 55, 14, 9, 8, 8, 18, 16 };
        default:
            return { 100, 50, 10, 10, 8, 8, 10, 10 };
    }
}

JobStats getJobGrowthStats(JobType type) {
    switch (type) {
        case JobType::Warrior:
            return { 22, 5, 4, 1, 3, 1, 2, 1 };
        case JobType::Mage:
            return { 12, 18, 1, 5, 1, 3, 2, 2 };
        case JobType::Rogue:
            return { 16, 9, 3, 2, 2, 2, 4, 3 };
        default:
            return { 15, 10, 2, 2, 2, 2, 2, 2 };
    }
}