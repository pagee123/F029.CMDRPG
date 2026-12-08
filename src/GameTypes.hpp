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