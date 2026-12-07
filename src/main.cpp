#include <iostream>
#include <string>
#include <conio.h>   // 用於 _getch()
#include <windows.h> // 用於 SetConsoleOutputCP 與游標控制
#include <vector>
#include <unordered_map>
#include <optional>
#include <fstream>

namespace keycode {
    constexpr int Extended = 224; // 0xE0
    constexpr int Up = 72;
    constexpr int Down = 80;
    constexpr int Enter = 13;
}

namespace {
    constexpr const char* kSaveFilePath = "savegame.txt";
}

#include "MainMenuChoice.h"
#include "GameState.h"
#include "ExploreChoice.h"
#include "Job.h"
#include "Character.h"
#include "Game.h"

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Game game;
    game.run();

    std::cout << "按任意鍵關閉視窗...";
    _getch();
    return 0;
}