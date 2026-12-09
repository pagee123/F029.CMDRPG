#pragma once

#include <optional>
#include <string>
#include <map>
#include "GameTypes.hpp"
#include "Character.hpp"
#include "ItemData.hpp"

class Game {
public:
    Game();
    void run();

private:
    void handleMainMenu();
    void handleSelectJob();
    void handleSelectDungeon();
    void handlePlaying();
    void handleBattle();
    void handleGameOver();

    // 戰鬥與技能輔助
    bool executePlayerSkill(int skillIndex);
    void enemyTurn();
    void finishBattleVictory();

    bool openInventoryMenu(bool inBattle);
    void applyItemEffect(const ItemInfo& item);
    void grantDefaultItems();

    Character createPlayer(const std::string& name, JobType job);
    std::map<std::string, int> inventory_;

    GameState state = GameState::MainMenu;
    std::optional<Character> player_;

    int unlockedZone_ = 0;           // 目前最高解鎖到第幾區（0 = LV1~10）
    int currentZone_ = 0;            // 玩家目前所在的地下城區域
    std::optional<Character> enemy_; // 當前遭遇的怪物或 Boss
    bool isBossBattle_ = false;      // 標記這場是不是 Boss 戰
};