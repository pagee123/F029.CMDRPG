#pragma once

#include <map>
#include <optional>
#include <string>
#include "Character.hpp"

namespace save {

struct SaveData {
    Character player;
    int unlockedZone = 0;
    std::map<std::string, int> inventory;
    bool hasInventory = false;
};

bool hasSaveFile(const std::string& filename);

bool saveGame(
    const std::string& filename,
    const Character& player,
    int unlockedZone,
    const std::map<std::string, int>& inventory
);

std::optional<SaveData> loadGame(const std::string& filename);

} // namespace save