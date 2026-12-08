#include "Game.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <conio.h>
#include "ConsoleUI.hpp"
#include "JobStats.hpp"
#include "SaveSystem.hpp"

Game::Game() : state(GameState::MainMenu) {}

void Game::run() {
    while (state != GameState::Quit) {
        switch (state) {
            case GameState::MainMenu:
                handleMainMenu();
                break;
            case GameState::SelectJob:
                handleSelectJob();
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
            case GameState::Quit:
                break;
        }
    }
}

void Game::handleMainMenu() {
    std::vector<std::string> menuOptions = { "新遊戲", "載入遊戲", "離開" };
    MainMenuChoice choice = ui::showMenu<MainMenuChoice>("=== 迷霧地牢 RPG ===", menuOptions);

    if (choice == MainMenuChoice::NewGame) {
        state = GameState::SelectJob;
    } else if (choice == MainMenuChoice::LoadGame) {
        system("cls");
        auto loaded = save::loadGame("save.txt");
        if (loaded.has_value()) {
            player_ = *loaded;
            std::cout << "已載入存檔！歡迎回來，" << player_->getName() << "。\n";
            std::cout << "(按任意鍵繼續...)";
            _getch();
            state = GameState::Playing;
        } else {
            std::cout << "找不到存檔或存檔已損毀！\n";
            std::cout << "(按任意鍵返回主選單...)";
            _getch();
        }
    } else if (choice == MainMenuChoice::Quit) {
        system("cls");
        std::cout << "感謝遊玩，再見！\n";
        state = GameState::Quit;
    }
}

void Game::handleSelectJob() {
    std::vector<std::string> jobOptions = {
        "戰士（高生命與物防，擅長近戰）",
        "法師（高魔力與魔攻，擅長法術）",
        "盜賊（高敏捷與幸運，擅長暴擊）",
        "返回主選單"
    };

    SelectJobChoice choice = ui::showMenu<SelectJobChoice>("=== 請選擇你的職業 ===", jobOptions);

    if (choice == SelectJobChoice::Back) {
        state = GameState::MainMenu;
        return;
    }

    JobType chosenJob = JobType::Warrior;
    if (choice == SelectJobChoice::Warrior) {
        chosenJob = JobType::Warrior;
    } else if (choice == SelectJobChoice::Mage) {
        chosenJob = JobType::Mage;
    } else if (choice == SelectJobChoice::Rogue) {
        chosenJob = JobType::Rogue;
    }

    system("cls");
    std::cout << "請輸入角色名稱（直接按 Enter 預設為「冒險者」）：";
    std::string inputName;
    std::getline(std::cin, inputName);
    if (inputName.empty()) {
        inputName = "冒險者";
    }
    player_ = createPlayer(inputName, chosenJob);

    system("cls");
    std::cout << "你選擇了【" << getJobName(chosenJob) << "】，踏入了迷霧地牢！\n";
    std::cout << "(按任意鍵開始探索...)";
    _getch();

    state = GameState::Playing;
}

Character Game::createPlayer(const std::string& name, JobType job) {
    JobStats base = getJobBaseStats(job);
    return Character(
        name,
        job,
        1,          // lv
        0,          // exp
        base.hp,    // hp
        base.hp,    // maxHp
        base.mp,    // mp
        base.mp,    // maxMp
        base.atk,
        base.matk,
        base.def,
        base.mdef,
        base.agi,
        base.luk
    );
}

void Game::handlePlaying() {
    if (!player_.has_value()) {
        state = GameState::MainMenu;
        return;
    }

    std::vector<std::string> actions = { "向前探索", "查看狀態", "儲存遊戲", "返回主選單" };
    ExploreChoice choice = ui::showMenu<ExploreChoice>("[探索中] 你站在潮濕的地牢入口...", actions);

    if (choice == ExploreChoice::Explore) {
        system("cls");
        std::cout << "你往深處走了一步... (按任意鍵繼續)\n";
        _getch();
    } else if (choice == ExploreChoice::Status) {
        system("cls");
        const Character& p = *player_;
        std::cout << "=== 角色狀態 ===\n";
        std::cout << "名稱: " << p.getName() << " | 職業: " << getJobName(p.getJob()) << "\n";
        std::cout << "等級: Lv." << p.getLv() << " (EXP: " << p.getExp() << ")\n";
        std::cout << "HP  : " << p.getHp() << " / " << p.getMaxHp() << "\n";
        std::cout << "MP  : " << p.getMp() << " / " << p.getMaxMp() << "\n";
        std::cout << "物攻: " << p.getAtk() << " | 魔攻: " << p.getMatk() << "\n";
        std::cout << "物防: " << p.getDef() << " | 魔防: " << p.getMdef() << "\n";
        std::cout << "敏捷: " << p.getAgi() << " | 幸運: " << p.getLuk() << "\n\n";
        std::cout << "(按任意鍵繼續)";
        _getch();
    } else if (choice == ExploreChoice::Save) {
        system("cls");
        if (save::saveGame("save.txt", *player_)) {
            std::cout << "遊戲已儲存！\n";
        } else {
            std::cout << "儲存失敗！\n";
        }
        std::cout << "(按任意鍵繼續)";
        _getch();
    } else if (choice == ExploreChoice::BackToMenu) {
        player_.reset();
        state = GameState::MainMenu;
    }
}

void Game::handleBattle() {
    // 戰鬥邏輯
}

void Game::handleGameOver() {
    // 結束畫面邏輯
}