#pragma once

#include <optional>
#include <string>
#include "GameTypes.hpp"
#include "Character.hpp"

class Game {
public:
    Game();
    void run();

private:
    void handleMainMenu();
    void handleSelectJob();
    void handlePlaying();
    void handleBattle();
    void handleGameOver();

    Character createPlayer(const std::string& name, JobType job);

    GameState state;
    std::optional<Character> player_;
};