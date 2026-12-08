#include <iostream>
#include <conio.h>
#include <windows.h>
#include "Game.hpp"

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Game game;
    game.run();

    std::cout << "按任意鍵關閉視窗...";
    _getch();
    return 0;
}