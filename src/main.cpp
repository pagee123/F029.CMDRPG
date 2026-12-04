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
    Continue,
    Quit
};

enum class ExploreChoice {
    Explore,
    Status,
    BackToMenu
};

enum class GameState {
    MainMenu,
    CreateCharacter,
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
                case GameState::CreateCharacter:
                    handleCreateCharacter();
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
        std::vector<std::string> menuOptions = { "新遊戲", "繼續", "離開" };
        MainMenuChoice choice = showMenu<MainMenuChoice>("=== 迷霧地牢 RPG ===", menuOptions);

        if (choice == MainMenuChoice::NewGame) {
            state = GameState::CreateCharacter;
        } else if (choice == MainMenuChoice::Continue) {
            state = GameState::Playing;
        } else if (choice == MainMenuChoice::Quit) {
            system("cls");
            std::cout << "感謝遊玩，再見！\n";
            state = GameState::Quit;
        }
    }
    void handleCreateCharacter() {
        // 角色創建邏輯
        std::string name;
        int choice = 1;

        std::cout << "輸入角色名稱: ";
        std::getline(std::cin >> std::ws, name);
        if (name.empty()) {
            name = "冒險者";
        }

        std::cout << "選擇職業 (1: 戰士, 2: 法師): ";
        std::cin >> choice;

        Character player = (choice == 2)
            ? Character(name, 80, 150, 25, 5)
            : Character(name, 140, 40, 18, 12);

        std::cout << "角色建立成功！名稱: " << player.getName()
                << " | HP: " << player.getHp() << "/" << player.getMaxHp()
                << " | MP: " << player.getMp() << "/" << player.getMaxMp() << "\n";
        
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

    const std::string& getName() const { return name_; }
    int getHp() const { return hp_; }
    int getMaxHp() const { return maxHp_; }
    int getMp() const { return mp_; }
    int getMaxMp() const { return maxMp_; }

protected:
    std::string name_;
    int hp_;
    int maxHp_;
    int mp_;
    int maxMp_;
    int attack_;
    int defense_;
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