#include "SaveSystem.hpp"

#include <algorithm>
#include <fstream>
#include <unordered_map>

namespace {

std::string jobToString(JobType type) {
    switch (type) {
        case JobType::Warrior: return "Warrior";
        case JobType::Mage:    return "Mage";
        case JobType::Rogue:   return "Rogue";
        default:               return "Warrior";
    }
}

bool stringToJob(const std::string& str, JobType& outJob) {
    if (str == "Warrior") {
        outJob = JobType::Warrior;
        return true;
    }
    if (str == "Mage") {
        outJob = JobType::Mage;
        return true;
    }
    if (str == "Rogue") {
        outJob = JobType::Rogue;
        return true;
    }
    return false;
}

} // namespace

namespace save {

bool hasSaveFile(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

bool saveGame(
    const std::string& filename,
    const Character& player,
    int unlockedZone,
    const std::map<std::string, int>& inventory
) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    out << "name=" << player.getName() << "\n";
    out << "job=" << jobToString(player.getJob()) << "\n";
    out << "lv=" << player.getLv() << "\n";
    out << "exp=" << player.getExp() << "\n";
    out << "hp=" << player.getHp() << "\n";
    out << "maxHp=" << player.getMaxHp() << "\n";
    out << "mp=" << player.getMp() << "\n";
    out << "maxMp=" << player.getMaxMp() << "\n";
    out << "atk=" << player.getAtk() << "\n";
    out << "matk=" << player.getMatk() << "\n";
    out << "def=" << player.getDef() << "\n";
    out << "mdef=" << player.getMdef() << "\n";
    out << "agi=" << player.getAgi() << "\n";
    out << "luk=" << player.getLuk() << "\n";
    out << "unlockedZone=" << unlockedZone << "\n";

    out << "[Inventory]\n";
    for (const auto& [itemId, count] : inventory) {
        if (count > 0 && !itemId.empty()) {
            out << itemId << "=" << count << "\n";
        }
    }

    return out.good();
}

std::optional<SaveData> loadGame(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return std::nullopt;
    }

    std::unordered_map<std::string, std::string> data;
    std::map<std::string, int> loadedInventory;
    bool hasInventorySection = false;
    bool inInventorySection = false;

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        if (line == "[Inventory]") {
            inInventorySection = true;
            hasInventorySection = true;
            continue;
        }

        auto pos = line.find('=');
        if (pos == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, pos);
        std::string val = line.substr(pos + 1);

        if (inInventorySection) {
            try {
                int count = std::stoi(val);
                if (!key.empty() && count > 0) {
                    loadedInventory[key] = count;
                }
            } catch (...) {
                // 忽略格式異常的單行道具資料
            }
        } else {
            data[key] = val;
        }
    }

    const char* requiredKeys[] = {
        "name", "job", "lv", "exp", "hp", "maxHp", "mp", "maxMp",
        "atk", "matk", "def", "mdef", "agi", "luk", "unlockedZone"
    };
    for (const char* k : requiredKeys) {
        if (data.find(k) == data.end()) {
            return std::nullopt;
        }
    }

    JobType job{};
    if (!stringToJob(data["job"], job)) {
        return std::nullopt;
    }

    try {
        std::string name = data["name"];
        int lv = std::stoi(data["lv"]);
        int exp = std::stoi(data["exp"]);
        int hp = std::stoi(data["hp"]);
        int mp = std::stoi(data["mp"]);
        int maxHp = std::stoi(data["maxHp"]);
        int maxMp = std::stoi(data["maxMp"]);
        int atk = std::stoi(data["atk"]);
        int matk = std::stoi(data["matk"]);
        int def = std::stoi(data["def"]);
        int mdef = std::stoi(data["mdef"]);
        int agi = std::stoi(data["agi"]);
        int luk = std::stoi(data["luk"]);
        int unlockedZone = std::max(0, std::stoi(data["unlockedZone"]));

        Character player(
            name, job, lv, exp, hp, maxHp, mp, maxMp,
            atk, matk, def, mdef, agi, luk
        );

        return SaveData{
            std::move(player),
            unlockedZone,
            std::move(loadedInventory),
            hasInventorySection
        };
    } catch (...) {
        return std::nullopt;
    }
}

} // namespace save