#include <algorithm>
#include <utility>

#include "Character.hpp"
#include "JobStats.hpp"

Character::Character(
    std::string name,
    JobType type,
    int lv,
    int exp,
    int hp,
    int maxHp,
    int mp,
    int maxMp,
    int atk,
    int matk,
    int def,
    int mdef,
    int agi,
    int luk
)
    : name_(std::move(name)),
      job_(type),
      lv_(std::max(1, lv)),
      exp_(std::max(0, exp)),
      maxHp_(std::max(1, maxHp)),
      maxMp_(std::max(0, maxMp)),
      hp_(std::max(0, hp)),
      mp_(std::max(0, mp)),
      atk_(atk),
      matk_(matk),
      def_(def),
      mdef_(mdef),
      agi_(agi),
      luk_(luk) {
        hp_ = std::min(hp_, maxHp_);
        mp_ = std::min(mp_, maxMp_);
    }

void Character::takeDamage(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }
    // 至少造成 1 點傷害，避免防禦過高導致完全無傷
    int actualDamage = std::max(1, amount - def_);
    hp_ = std::max(0, hp_ - actualDamage);
}

void Character::takeMagicDamage(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }
    int actualDamage = std::max(1, amount - mdef_);
    hp_ = std::max(0, hp_ - actualDamage);
}

void Character::heal(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }
    hp_ = std::min(maxHp_, hp_ + amount);
}

void Character::restoreMp(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }
    mp_ = std::min(maxMp_, mp_ + amount);
}

bool Character::useMp(int amount) {
    if (amount < 0 || mp_ < amount) {
        return false;
    }
    mp_ -= amount;
    return true;
}

int Character::getExpToNextLevel() const {
    return lv_ * 50;
}

int Character::gainExp(int amount) {
    if (amount <= 0) {
        return 0;
    }

    exp_ += amount;
    int levelsGained = 0;

    while (exp_ >= getExpToNextLevel()) {
        exp_ -= getExpToNextLevel();
        lv_++;
        levelsGained++;

        JobStats growth = getJobGrowthStats(job_);
        maxHp_ += growth.hp;
        maxMp_ += growth.mp;
        atk_   += growth.atk;
        matk_  += growth.matk;
        def_   += growth.def;
        mdef_  += growth.mdef;
        agi_   += growth.agi;
        luk_   += growth.luk;

        // 升級時回滿 HP 與 MP
        hp_ = maxHp_;
        mp_ = maxMp_;
    }

    return levelsGained;
}