#pragma once

#include <optional>
#include <string>
#include <map>
#include "GameTypes.hpp"
#include "Character.hpp"
#include "ItemData.hpp"

class Game {
public:
    // 建構子
    Game();
    // 遊戲主迴圈
    void run();

private:
    // 遊戲狀態處理函式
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

    // 道具與背包輔助
    bool openInventoryMenu(bool inBattle);
    void applyItemEffect(const ItemInfo& item);
    void grantDefaultItems();

    // 角色創建輔助
    Character createPlayer(const std::string& name, JobType job);
    std::map<std::string, int> inventory_;

    // 遊戲狀態與角色
    GameState state = GameState::MainMenu;
    std::optional<Character> player_;

    int unlockedZone_ = 0;           // 目前最高解鎖到第幾區（0 = LV1~10）
    int currentZone_ = 0;            // 玩家目前所在的地下城區域
    std::optional<Character> enemy_; // 當前遭遇的怪物或 Boss
    bool isBossBattle_ = false;      // 標記這場是不是 Boss 戰
};