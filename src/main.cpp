#include <iostream>
#include <vector>
#include <string>
#include <conio.h>   // 用於 _getch()
#include <windows.h> // 用於 SetConsoleOutputCP 與游標控制

namespace key {
    constexpr int Extended = 224; // 0xE0
    constexpr int Up = 72;
    constexpr int Down = 80;
    constexpr int Enter = 13;
}

enum class MainMenuChoice {
    NewGame,
    Quit
};

enum class ExploreChoice {
    Explore,
    Status,
    BackToMenu
};

enum class GameState {
    MainMenu,
    Playing,
    Battle,
    GameOver,
    Quit
};

class Game {
public:
    Game() : state(GameState::MainMenu) {}

    void run() {
        while (state != GameState::Quit) {
            switch (state) {
                case GameState::MainMenu:
                    handleMainMenu();
                    break;
                case GameState::Playing:
                    handlePlaying();
                    break;
                case GameState::Battle:
                    handleBattle();
                    break;
                case GameState::GameOver:
                    handleGameOver();
                    break;
            }
        }
    }
private:
    template<typename ChoiceEnum>
    ChoiceEnum showMenu(const std::string& title, const std::vector<std::string>& options) {
        int selected = 0;
        int count = static_cast<int>(options.size());

        while (true) {
            system("cls"); // 清除畫面
            std::cout << title << "\n\n";

            for (int i = 0; i < count; ++i) {
                if (i == selected) {
                    std::cout << "  > " << options[i] << " <\n";
                } else {
                    std::cout << "    " << options[i] << "\n";
                }
            }
            std::cout << "\n(使用 ↑ ↓ 方向鍵移動，按 Enter 確認)";

            int key = _getch();

            // 偵測方向鍵（Windows 終端機方向鍵前導碼為 224 或 0）
            if (key == key::Extended || key == 0) {
                int arrow = _getch();
                if (arrow == key::Up) { // 上鍵 (Up)
                    selected = (selected - 1 + count) % count;
                } else if (arrow == key::Down) { // 下鍵 (Down)
                    selected = (selected + 1) % count;
                }
            } 
            // 也順便支援 W / S 鍵，手感更好
            else if (key == 'w' || key == 'W') {
                selected = (selected - 1 + count) % count;
            } else if (key == 's' || key == 'S') {
                selected = (selected + 1) % count;
            } 
            // Enter 鍵確認
            else if (key == key::Enter) {
                return static_cast<ChoiceEnum>(selected);
            }
        }
    }
    void handleMainMenu() {
        std::vector<std::string> menuOptions = { "新遊戲", "離開" };
        MainMenuChoice choice = showMenu<MainMenuChoice>("=== 迷霧地牢 RPG ===", menuOptions);

        if (choice == MainMenuChoice::NewGame) {
            state = GameState::Playing;
        } else if (choice == MainMenuChoice::Quit) {
            system("cls");
            std::cout << "感謝遊玩，再見！\n";
            state = GameState::Quit;
        }
    }

    void handlePlaying() {
        std::vector<std::string> actions = { "向前探索", "查看狀態", "返回主選單" };
        ExploreChoice choice = showMenu<ExploreChoice>("[探索中] 你站在潮濕的地牢入口...", actions);

        if (choice == ExploreChoice::Explore) {
            system("cls");
            std::cout << "你往深處走了一步... (按任意鍵繼續)\n";
            _getch();
        } else if (choice == ExploreChoice::Status) {
            system("cls");
            std::cout << "HP: 100 / 100 | ATK: 15 (按任意鍵繼續)\n";
            _getch();
        } else if (choice == ExploreChoice::BackToMenu) {
            state = GameState::MainMenu;
        }
    }

    void handleBattle() {
        // 戰鬥邏輯
    }

    void handleGameOver() {
        // 結束畫面邏輯
    }

    GameState state;
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Game game;
    game.run();

    std::cout << "按任意鍵關閉視窗...";
    _getch();
    return 0;
}