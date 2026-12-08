#pragma once

#include <string>
#include <optional>
#include "Character.hpp"

namespace save {

bool saveGame(const std::string& filename, const Character& player);
std::optional<Character> loadGame(const std::string& filename);
bool hasSaveFile(const std::string& filename);

} // namespace save