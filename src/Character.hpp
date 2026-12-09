#pragma once

#include <string>
#include "GameTypes.hpp"

class Character {
public:
    Character(
        std::string name,
        JobType type,
        int lv,
        int exp,
        int maxHp,
        int maxMp,
        int hp,
        int mp,
        int atk,
        int matk,
        int def,
        int mdef,
        int agi,
        int luk
    );

    bool isAlive() const {
        return hp_ > 0;
    }

    void takeDamage(int amount);
    void takeMagicDamage(int amount);
    void heal(int amount);
    void restoreMp(int amount);
    bool useMp(int amount);

    // 經驗值與升級（回傳本次提升的等級數）
    int getExpToNextLevel() const;
    int gainExp(int amount);

    const std::string& getName() const { return name_; }
    JobType getJob() const { return job_; }
    int getLv() const { return lv_; }
    int getExp() const { return exp_; }
    int getHp() const { return hp_; }
    int getMaxHp() const { return maxHp_; }
    int getMp() const { return mp_; }
    int getMaxMp() const { return maxMp_; }
    int getAtk() const { return atk_; }
    int getMatk() const { return matk_; }
    int getDef() const { return def_; }
    int getMdef() const { return mdef_; }
    int getAgi() const { return agi_; }
    int getLuk() const { return luk_; }

protected:
    std::string name_;
    JobType job_;
    int lv_;
    int exp_;
    int hp_;
    int maxHp_;
    int mp_;
    int maxMp_;
    int atk_;
    int matk_;
    int def_;
    int mdef_;
    int agi_;
    int luk_;
};