#pragma once

enum class MainMenuChoice {
    NewGame,
    LoadGame,
    Quit
};

enum class GameState {
    MainMenu,
    SelectJob,
    Playing,
    Battle,
    GameOver,
    Quit
};

enum class ExploreChoice {
    Explore,
    Status,
    Save,
    BackToMenu
};

enum class JobType {
    Warrior,
    Mage,
    Rogue
};

enum class SelectJobChoice {
    Warrior,
    Mage,
    Rogue,
    Back
};