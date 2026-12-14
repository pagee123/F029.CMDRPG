#include "Game.hpp"

//標準輸入輸出
#include <iostream>
//動態陣列
#include <vector>
//字串處理
#include <string>
//現代 C++ 亂數
#include <random>
//Windows 專屬主控台 I/O
#include <conio.h>
//演算法函式庫
#include <algorithm>
//UI操作
#include "ConsoleUI.hpp"
#include "JobStats.hpp"
#include "SaveSystem.hpp"
#include "DungeonData.hpp"
#include "SkillData.hpp"
#include "Random.hpp"
#include "LootSystem.hpp"
#include "CombatSystem.hpp"


namespace {

    // 等待使用者按任意鍵
    void waitKey(const std::string& prompt = "(按任意鍵繼續...)") {
        std::cout << prompt;
        _getch();
    }

} // namespace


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
            case GameState::SelectDungeon:
                handleSelectDungeon();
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

// 道具初始化
void Game::grantDefaultItems() {
    inventory_.clear();
    inventory_["hp_potion"] = 3;
    inventory_["mp_potion"] = 2;
}

// 道具效果套用
void Game::applyItemEffect(const ItemInfo& item) {
    if (!player_.has_value()) {
        return;
    }
    Character& p = *player_;
    int beforeHp = p.getHp();
    int beforeMp = p.getMp();

    if (item.effectType == ItemEffectType::HealHp) {
        p.heal(static_cast<int>(item.power)); //static cast<int> 將 double 轉為 int
    } else if (item.effectType == ItemEffectType::HealMp) {
        p.restoreMp(static_cast<int>(item.power));
    } else if (item.effectType == ItemEffectType::HealHpRatio) {
        int amt = std::max(1, static_cast<int>(p.getMaxHp() * item.power));
        p.heal(amt);
    } else if (item.effectType == ItemEffectType::FullRestore) {
        p.heal(p.getMaxHp());
        p.restoreMp(p.getMaxMp());
    }

    std::cout << "使用了【" << item.name << "】！\n";
    if (p.getHp() > beforeHp) {
        std::cout << "恢復了 " << (p.getHp() - beforeHp) << " 點 HP。\n";
    }
    if (p.getMp() > beforeMp) {
        std::cout << "恢復了 " << (p.getMp() - beforeMp) << " 點 MP。\n";
    }
}

// 道具選單
bool Game::openInventoryMenu(bool inBattle) {
    system("cls");
    std::vector<std::string> itemIds;
    std::vector<std::string> menuOptions;

    for (const auto& [id, count] : inventory_) { //const 唯獨 & 直接讀取
        if (count > 0) {
            const ItemInfo* info = findItemById(id);
            if (info != nullptr) {
                itemIds.push_back(id); // vector 放入最尾端
                menuOptions.push_back(
                    info->name + " x" + std::to_string(count) + " - " + info->desc
                );
            }
        }
    }

    if (menuOptions.empty()) {
        std::cout << "背包裡目前沒有可用的道具！\n";
        waitKey("(按任意鍵返回...)");
        return false;
    }

    menuOptions.push_back("返回");

    //Template 類別，使用 int 來接收選單索引
    int selected = ui::showMenu<int>(
        inBattle ? "=== 戰鬥背包（使用消耗 1 回合） ===" : "=== 探索背包 ===",
        menuOptions
    );

    if (selected < 0 || selected >= static_cast<int>(itemIds.size())) {
        return false;
    }

    const std::string& chosenId = itemIds[selected];
    const ItemInfo* info = findItemById(chosenId);
    if (info == nullptr) {
        return false;
    }

    system("cls");
    applyItemEffect(*info);
    inventory_[chosenId]--;
    if (inventory_[chosenId] <= 0) {
        inventory_.erase(chosenId);
    }

    waitKey("\n(按任意鍵繼續...)");
    return true;
}

// 角色創建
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

// 玩家施放技能
bool Game::executePlayerSkill(int skillIndex) {
    if (!player_.has_value() || !enemy_.has_value()) {
        return false;
    }

    Character& p = *player_;
    Character& e = *enemy_;
    const std::vector<SkillInfo>& skills = getJobSkills(p.getJob());

    if (skillIndex < 0 || skillIndex >= static_cast<int>(skills.size())) {
        return false;
    }

    const SkillInfo& skill = skills[skillIndex];

    if (p.getMp() < skill.mpCost) {
        system("cls");
        std::cout << "MP 不足！施放【" << skill.name << "】需要 " << skill.mpCost << " MP。\n";
        waitKey("(按任意鍵繼續...)");
        return false;
    }

    p.useMp(skill.mpCost);
    combat::SkillCastResult res = combat::applySkill(p, e, skill);

    system("cls");
    if (res.effectType == SkillEffectType::HealHp) {
        std::cout << p.getName() << " 施展【" << res.skillName
                  << "】，恢復了 " << res.healedAmount << " 點 HP！\n";
    } else if (res.effectType == SkillEffectType::MultiHitStrike) {
        std::cout << p.getName() << " 施放【" << res.skillName << "】！\n";
        for (const auto& h : res.hits) {
            std::cout << "第 " << h.hitNumber << " 擊"
                      << (h.isCrit ? "【暴擊】" : "")
                      << "造成 " << h.amount << " 點傷害！\n";
        }
        std::cout << p.getName() << " 施放【" << res.skillName << "】，總計造成 "
                  << res.totalDamage << " 點傷害！\n";
    } else if (res.effectType == SkillEffectType::MagicDamage) {
        std::cout << p.getName() << " 詠唱【" << res.skillName << "】，對 "
                  << e.getName() << " 造成 " << res.totalDamage << " 點魔法傷害！\n";
    } else {
        std::cout << p.getName() << " 施放【" << res.skillName << "】，對 "
                  << e.getName() << " 造成 " << res.totalDamage << " 點物理傷害！\n";
    }

    waitKey("(按任意鍵繼續...)");
    return true;
}

// 怪物回合
void Game::enemyTurn() {
    if (!player_.has_value() || !enemy_.has_value()) {
        return;
    }

    Character& p = *player_;
    Character& e = *enemy_;

    if (!e.isAlive()) {
        return;
    }

    // 找出目前遭遇怪物的技能清單
    std::vector<SkillInfo> monsterSkills;
    const auto& dungeons = getAllDungeons();
    if (currentZone_ >= 0 && currentZone_ < static_cast<int>(dungeons.size())) {
        const auto& zone = dungeons[currentZone_];
        if (isBossBattle_ && zone.boss.name == e.getName()) {
            monsterSkills = zone.boss.skills;
        } else {
            for (const auto& m : zone.normalMonsters) {
                if (m.name == e.getName()) {
                    monsterSkills = m.skills;
                    break;
                }
            }
        }
    }

    system("cls");

    if (const SkillInfo* chosenSkill = combat::chooseMonsterSkill(e, monsterSkills, isBossBattle_)) {
        combat::SkillCastResult res = combat::applySkill(e, p, *chosenSkill);
        if (res.effectType == SkillEffectType::HealHp) {
            std::cout << e.getName() << " 施展【" << res.skillName
                      << "】，恢復了 " << res.healedAmount << " 點 HP！\n";
        } else if (res.effectType == SkillEffectType::MultiHitStrike) {
            std::cout << e.getName() << " 發動【" << res.skillName << "】！\n";
            for (const auto& h : res.hits) {
                std::cout << "  第 " << h.hitNumber << " 擊"
                          << (h.isCrit ? "【暴擊】" : "")
                          << "造成 " << h.amount << " 點傷害！\n";
            }
            std::cout << "總計造成 " << res.totalDamage << " 點傷害！\n";
        } else {
            std::cout << e.getName() << " 施放【" << res.skillName << "】，對 "
                      << p.getName() << " 造成 " << res.totalDamage << " 點傷害！\n";
        }
        waitKey("(按任意鍵繼續...)");
        return;
    }

    // 沒有施放技能時，走原本的閃避與普攻 / Boss 狂暴邏輯
    int dodgeChance = std::clamp((p.getAgi() - e.getAgi()) + 5, 0, 35);
    if (chance(dodgeChance)) {
        std::cout << e.getName() << " 發動攻擊，但被 " << p.getName() << " 靈巧地閃開了！\n";
    } else {
        int rawAtk = e.getAtk();
        if (isBossBattle_ && chance(30)) {
            rawAtk = static_cast<int>(rawAtk * 1.35);
            std::cout << "【BOSS 狂暴】" << e.getName() << " 凝聚力量發動重擊！\n";
        }
        int beforeHp = p.getHp();
        p.takeDamage(rawAtk);
        int taken = std::max(1, beforeHp - p.getHp());
        std::cout << e.getName() << " 攻擊 " << p.getName()
                  << "，造成 " << taken << " 點傷害！\n";
    }

    waitKey("(按任意鍵繼續...)");
}

// 戰鬥勝利後的處理
void Game::finishBattleVictory() {
    if (!player_.has_value() || !enemy_.has_value()) {
        state = GameState::Playing;
        return;
    }

    Character& p = *player_;
    int rewardExp = enemy_->getExp();
    int oldLv = p.getLv();
    int gainedLv = p.gainExp(rewardExp);

    system("cls");
    std::cout << "=== 戰鬥勝利！ ===\n";
    std::cout << "擊敗了 " << enemy_->getName() << "！\n";
    std::cout << "獲得 " << rewardExp << " 點經驗值。\n";

    if (gainedLv > 0) {
        std::cout << "★ 升級了！Lv." << oldLv << " -> Lv." << p.getLv()
                  << "（HP 與 MP 已完全恢復！）\n";
    }

    // 戰利品掉落判定
    std::vector<loot::DroppedItem> drops = loot::rollBattleDrops(isBossBattle_);

    if (!drops.empty()) {
        std::cout << "\n【戰利品獲得】\n";
        for (const auto& item : drops) {
            inventory_[item.itemId] += item.count;
            std::cout << "  + " << item.name << " x" << item.count << "\n";
        }
    }

    const auto& dungeons = getAllDungeons();
    if (isBossBattle_ && currentZone_ == unlockedZone_) {
        if (unlockedZone_ + 1 < static_cast<int>(dungeons.size())) {
            unlockedZone_++;
            const auto& nextZone = dungeons[unlockedZone_];
            std::cout << "\n★ 守關 BOSS 已被擊敗！解鎖新區域：【"
                      << nextZone.name << " (LV " << nextZone.minLv
                      << "~" << nextZone.maxLv << ")】！\n";
        } else {
            std::cout << "\n★ 你已擊敗目前所有地下城的最終 BOSS，成為迷霧地牢的傳奇！\n";
        }
    }

    enemy_.reset();
    isBossBattle_ = false;

    waitKey("\n(按任意鍵返回探索...)");
    state = GameState::Playing;
}

// 遊戲主迴圈中的各個狀態處理函式
void Game::handleMainMenu() {
    std::vector<std::string> menuOptions = { "新遊戲", "載入遊戲", "離開" };
    MainMenuChoice choice = ui::showMenu<MainMenuChoice>("=== 迷霧地牢 RPG ===", menuOptions);

    if (choice == MainMenuChoice::NewGame) {
        state = GameState::SelectJob;
    } else if (choice == MainMenuChoice::LoadGame) {
        system("cls");
        auto loaded = save::loadGame("save.txt");
        if (loaded.has_value()) {
            player_ = loaded->player;
            unlockedZone_ = loaded->unlockedZone;
            currentZone_ = unlockedZone_;
            enemy_.reset();
            isBossBattle_ = false;

            if (loaded->hasInventory) {
                inventory_ = loaded->inventory;
            } else {
                grantDefaultItems();
            }

            std::cout << "已載入存檔！歡迎回來，" << player_->getName() << "。\n";
            waitKey("(按任意鍵開始探索...)");
            state = GameState::Playing;
        } else {
            std::cout << "找不到存檔或存檔已損毀！\n";
            waitKey("(按任意鍵返回主選單...)");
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
    unlockedZone_ = 0;
    currentZone_ = 0;
    enemy_.reset();
    isBossBattle_ = false;

    grantDefaultItems();

    system("cls");
    std::cout << "你選擇了【" << getJobName(chosenJob) << "】，踏入了迷霧地牢！\n";
    waitKey("(按任意鍵開始探索...)");

    state = GameState::Playing;
}

void Game::handleSelectDungeon() {
    const auto& dungeons = getAllDungeons();
    std::vector<std::string> options;

    for (const auto& d : dungeons) {
        std::string label = d.name + " (LV " + std::to_string(d.minLv) + "~" + std::to_string(d.maxLv) + ")";
        if (d.id <= unlockedZone_) {
            label += (d.id == currentZone_) ? " [目前所在]" : " [已解鎖]";
        } else {
            label += " [未解鎖 - 需擊敗上一區 BOSS]";
        }
        options.push_back(label);
    }
    options.push_back("返回探索");

    // 這裡直接用 int 接收選單索引（或依你的 ui::showMenu 實作調整）
    int selected = ui::showMenu<int>("=== 選擇地下城區域 ===", options);

    if (selected == static_cast<int>(dungeons.size())) {
        state = GameState::Playing;
        return;
    }

    if (selected > unlockedZone_) {
        system("cls");
        std::cout << "該區域尚未解鎖！請先擊敗前一區的守關 BOSS。\n";
        waitKey();
        return;
    }

    currentZone_ = selected;
    state = GameState::Playing;
}

void Game::handlePlaying() {
    if (!player_.has_value()) {
        state = GameState::MainMenu;
        return;
    }

    const auto& dungeons = getAllDungeons();
    // 防呆：確保 currentZone_ 不會超出陣列範圍
    if (currentZone_ < 0 || currentZone_ >= static_cast<int>(dungeons.size())) {
        currentZone_ = 0;
    }
    const DungeonZone& zone = dungeons[currentZone_];

    std::string header = "[" + zone.name + " | LV " +
                         std::to_string(zone.minLv) + "~" + std::to_string(zone.maxLv) + "]";

    std::vector<std::string> actions = {
        "向前探索",
        "挑戰BOSS（" + zone.boss.name + "）",
        "更換地城",
        "營火休息",
        "背包",
        "查看狀態",
        "儲存遊戲",
        "返回主選單"
    };
    ExploreChoice choice = ui::showMenu<ExploreChoice>(header, actions);

    if (choice == ExploreChoice::ExploreNormal) {
       if (zone.normalMonsters.empty()) {
            system("cls");
            std::cout << "這個區域目前沒有可遭遇的怪物。\n";
            waitKey("(按任意鍵繼續...)");
            return;
        }

        std::uniform_int_distribution<size_t> dist(0, zone.normalMonsters.size() - 1);
        const MonsterTemplate& chosenMonster = zone.normalMonsters[dist(rngEngine())];

        enemy_ = chosenMonster.createInstance();
        isBossBattle_ = false;

        system("cls");
        std::cout << "野生的【" << enemy_->getName() << "】(Lv." << enemy_->getLv() << ") 出現了！\n";
        waitKey("(按任意鍵開始戰鬥...)");
        state = GameState::Battle;
    } else if (choice == ExploreChoice::ChallengeBoss) {
        enemy_ = zone.boss.createInstance();
        isBossBattle_ = true;

        system("cls");
        std::cout << "你踏入了深處祭壇，守關強敵【" << enemy_->getName() << "】現身了！\n";
        waitKey("(按任意鍵開始 BOSS 戰...)");
        state = GameState::Battle;
    } else if (choice == ExploreChoice::ChangeDungeon) {
        state = GameState::SelectDungeon;
    } else if (choice == ExploreChoice::Rest) {
        system("cls");
        Character& p = *player_;
        int beforeHp = p.getHp();
        int beforeMp = p.getMp();

        p.heal(p.getMaxHp());
        p.restoreMp(p.getMaxMp());

        std::cout << "你在地牢角落升起營火，稍作休息...\n";
        std::cout << "恢復了 " << (p.getHp() - beforeHp) << " 點 HP 與 "
                  << (p.getMp() - beforeMp) << " 點 MP！\n";
        std::cout << "狀態已整補完畢，隨時可以迎戰！\n\n";
        waitKey("(按任意鍵繼續)");
    } else if (choice == ExploreChoice::Inventory) {
        openInventoryMenu(false);
    }else if (choice == ExploreChoice::Status) {
        system("cls");
        const Character& p = *player_;
        std::cout << "=== 角色狀態 ===\n";
        std::cout << "名稱: " << p.getName() << " | 職業: " << getJobName(p.getJob()) << "\n";
        std::cout << "等級: Lv." << p.getLv() << " (EXP: " << p.getExp() << " / " << p.getExpToNextLevel() << ")\n";
        std::cout << "HP  : " << p.getHp() << " / " << p.getMaxHp() << "\n";
        std::cout << "MP  : " << p.getMp() << " / " << p.getMaxMp() << "\n";
        std::cout << "物攻: " << p.getAtk() << " | 魔攻: " << p.getMatk() << "\n";
        std::cout << "物防: " << p.getDef() << " | 魔防: " << p.getMdef() << "\n";
        std::cout << "敏捷: " << p.getAgi() << " | 幸運: " << p.getLuk() << "\n";
        std::cout << "已解鎖地城: 第 " << (unlockedZone_ + 1) << " 區\n\n";
        waitKey("(按任意鍵繼續)");
    } else if (choice == ExploreChoice::Save) {
        system("cls");
        if (save::saveGame("save.txt", *player_, unlockedZone_, inventory_)) {
            std::cout << "遊戲已儲存！\n";
        } else {
            std::cout << "儲存失敗！\n";
        }
        waitKey("(按任意鍵繼續)");
    } else if (choice == ExploreChoice::BackToMenu) {
        player_.reset();
        enemy_.reset();
        isBossBattle_ = false;
        state = GameState::MainMenu;
    }
}

void Game::handleBattle() {
    // 戰鬥邏輯
    if (!player_.has_value() || !enemy_.has_value()) {
        state = GameState::Playing;
        return;
    }

    Character& p = *player_;
    Character& e = *enemy_;

    while (p.isAlive() && e.isAlive()) {
        std::string statusHeader =
            "=== 戰鬥中 ===\n" +
            p.getName() + " (Lv." + std::to_string(p.getLv()) + ")  HP: " +
            std::to_string(p.getHp()) + "/" + std::to_string(p.getMaxHp()) +
            " | MP: " + std::to_string(p.getMp()) + "/" + std::to_string(p.getMaxMp()) + "\n" +
            "VS  " + e.getName() + " (Lv." + std::to_string(e.getLv()) + ")  HP: " +
            std::to_string(e.getHp()) + "/" + std::to_string(e.getMaxHp());

        std::vector<std::string> battleOptions = {
            "普通攻擊",
            "職業技能",
            "使用道具",
            "嘗試逃跑"
        };

        BattleChoice choice = ui::showMenu<BattleChoice>(statusHeader, battleOptions);

        if (choice == BattleChoice::Attack) {
            system("cls");
            int beforeHp = e.getHp();
            e.takeDamage(p.getAtk() - e.getDef());
            int dealt = std::max(1, beforeHp - e.getHp());
            std::cout << p.getName() << " 發動普通攻擊，對 " << e.getName()
                      << " 造成 " << dealt << " 點傷害！\n";
            waitKey("(按任意鍵繼續...)");
        } else if (choice == BattleChoice::Skill) {
            const std::vector<SkillInfo>& skills = getJobSkills(p.getJob());
            std::vector<std::string> skillMenu;
            for (const auto& s : skills) {
                skillMenu.push_back(s.name + " [MP " + std::to_string(s.mpCost) + "] - " + s.desc);
            }
            skillMenu.push_back("取消");

            SkillChoice sChoice = ui::showMenu<SkillChoice>("=== 選擇職業技能 ===", skillMenu);
            if (sChoice == SkillChoice::Cancel) {
                continue; // 取消不消耗回合
            }

            int idx = (sChoice == SkillChoice::Skill1) ? 0 : 1;
            if (!executePlayerSkill(idx)) {
                continue; // MP 不足時不消耗回合
            }
        } else if (choice == BattleChoice::Item) {
            if (!openInventoryMenu(true)) {
                continue; // 沒道具或取消時不消耗回合
            }
        } else if (choice == BattleChoice::Run) {
            if (isBossBattle_) {
                system("cls");
                std::cout << "BOSS 戰無法逃跑！\n";
                waitKey("(按任意鍵繼續...)");
                continue;
            }

            int escapeChance = std::clamp(50 + (p.getAgi() - e.getAgi()) * 2, 20, 90);
            system("cls");
            if (chance(escapeChance)) {
                std::cout << "你成功甩開了 " << e.getName() << "，安全撤退！\n";
                enemy_.reset();
                isBossBattle_ = false;
                waitKey("(按任意鍵返回探索...)");
                state = GameState::Playing;
                return;
            } else {
                std::cout << "逃跑失敗！被 " << e.getName() << " 擋住了去路！\n";
                waitKey("(按任意鍵繼續...)");
            }
        }

        if (!e.isAlive()) {
            finishBattleVictory();
            return;
        }

        enemyTurn();
    }

    if (!p.isAlive()) {
        state = GameState::GameOver;
    }
}

void Game::handleGameOver() {
    system("cls");
    std::cout << "==============================\n";
    std::cout << "        你已倒在迷霧之中...      \n";
    std::cout << "==============================\n\n";
    waitKey("(按任意鍵返回主選單...)");

    player_.reset();
    enemy_.reset();
    isBossBattle_ = false;
    state = GameState::MainMenu;
    
}