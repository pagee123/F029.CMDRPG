#pragma once

enum class MainMenuChoice {
    NewGame,
    LoadGame,
    Quit
};

enum class GameState {
    MainMenu,
    SelectJob,
    SelectDungeon,
    Playing,
    Battle,
    GameOver,
    Quit
};

enum class ExploreChoice {
    ExploreNormal,
    ChallengeBoss,
    ChangeDungeon,
    Rest,
    Inventory,
    Status,
    Save,
    BackToMenu
};

enum class JobType {
    Warrior,
    Mage,
    Rogue,
    Monster
};

enum class SelectJobChoice {
    Warrior,
    Mage,
    Rogue,
    Back
};

enum class BattleChoice {
    Attack,
    Skill,
    Item,
    Run,
    Count
};

enum class SkillChoice {
    Skill1,
    Skill2,
    Cancel,
    Count
};