class Character {
public:
    Character(
        std::string name,
        int hp,
        int mp,
        int attack,
        int defense)
        : name_(std::move(name)),
          hp_(std::max(0, hp)),
          maxHp_(std::max(0, hp)),
          mp_(std::max(0, mp)),
          maxMp_(std::max(0, mp)),
          attack_(attack),
          defense_(defense) {}

    bool isAlive() const {
        return hp_ > 0;
    }

    void takeDamage(int amount) {
        if (amount <= 0 || !isAlive()) {
            return;
        }
        // 至少造成 1 點傷害，避免防禦過高導致完全無傷
        int actualDamage = std::max(1, amount - defense_);
        hp_ = std::max(0, hp_ - actualDamage);
    }

    void restoreStatus(int hp, int mp) {
        hp_ = std::max(0, std::min(hp, maxHp_));
        mp_ = std::max(0, std::min(mp, maxMp_));
    }

    const std::string& getName() const { return name_; }
    int getHp() const { return hp_; }
    int getMaxHp() const { return maxHp_; }
    int getMp() const { return mp_; }
    int getMaxMp() const { return maxMp_; }
    int getAttack() const { return attack_; }
    int getDefense() const { return defense_; }

protected:
    std::string name_;
    int hp_;
    int maxHp_;
    int mp_;
    int maxMp_;
    int attack_;
    int defense_;
};