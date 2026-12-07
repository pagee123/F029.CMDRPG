bool saveGame(const Character& player) {
    std::ofstream out(kSaveFilePath);
    if (!out.is_open()) {
        std::cout << "存檔失敗：無法建立存檔檔案。\n";
        return false;
    }

    // 依序寫入：名稱、hp、maxHp、mp、maxMp、attack、defense
    out << player.getName() << "\n"
        << player.getHp() << " "
        << player.getMaxHp() << " "
        << player.getMp() << " "
        << player.getMaxMp() << " "
        << player.getAttack() << " "
        << player.getDefense() << "\n";

    return out.good();
}

bool loadGame(std::optional<Character>& outPlayer) {
    std::ifstream in(kSaveFilePath);
    if (!in.is_open()) {
        return false;
    }

    std::string name;
    int hp = 0, maxHp = 0, mp = 0, maxMp = 0, attack = 0, defense = 0;

    if (!std::getline(in, name) || name.empty()) {
        return false;
    }
    if (!(in >> hp >> maxHp >> mp >> maxMp >> attack >> defense)) {
        return false;
    }
    if (maxHp <= 0 || maxMp < 0) {
        return false;
    }

    Character loaded(name, maxHp, maxMp, attack, defense);
    loaded.restoreStatus(hp, mp);
    outPlayer = std::move(loaded);
    return true;
}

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
    std::optional<Character> player_;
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
            if (key == keycode::Extended || key == 0) {
                int arrow = _getch();
                if (arrow == keycode::Up) { // 上鍵 (Up)
                    selected = (selected - 1 + count) % count;
                } else if (arrow == keycode::Down) { // 下鍵 (Down)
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
            else if (key == keycode::Enter) {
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
            if (loadGame(player_)) {
                std::cout << "\n";
                std::cout << "讀檔成功！歡迎回來，" << player_->getName()
                        << " (HP: " << player_->getHp() << "/" << player_->getMaxHp()
                        << ", MP: " << player_->getMp() << "/" << player_->getMaxMp() << ")\n";
                getch(); // 等待玩家按任意鍵
                state = GameState::Playing;
            } else {
                std::cout << "找不到可用的存檔，請先選擇「新遊戲」。\n";
                state = GameState::MainMenu;
            }
        } else if (choice == MainMenuChoice::Quit) {
            system("cls");
            std::cout << "感謝遊玩，再見！\n";
            state = GameState::Quit;
        }
    }
    void handleCreateCharacter() {
        std::string name;
        int choice = 1;

        std::cout << "\n輸入角色名稱: ";
        std::getline(std::cin >> std::ws, name);
        if (name.empty()) {
            name = "冒險者";
        }

        std::cout << "選擇職業 (1: 戰士, 2: 法師): ";
        std::cin >> choice;

        JobType selectedJob = (choice == 2) ? JobType::Mage : JobType::Warrior;
        const JobStats& stats = JobConfig::getStats(selectedJob);

        // 存入成員變數 player_，供後續 Playing 狀態與存檔使用
        player_.emplace(name, stats.hp, stats.mp, stats.attack, stats.defense);

        std::cout << "角色建立成功！名稱: " << player_->getName()
                << " (" << stats.jobName << ")"
                << " | HP: " << player_->getHp() << "/" << player_->getMaxHp()
                << " | MP: " << player_->getMp() << "/" << player_->getMaxMp() << "\n";

        saveGame(*player_);
        state = GameState::Playing;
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