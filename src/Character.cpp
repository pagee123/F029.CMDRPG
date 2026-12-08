#include "Character.hpp"

#include <algorithm>
#include <utility>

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
      luk_(luk) {}

void Character::takeDamage(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }
    // 至少造成 1 點傷害，避免防禦過高導致完全無傷
    int actualDamage = std::max(1, amount - def_);
    hp_ = std::max(0, hp_ - actualDamage);
}