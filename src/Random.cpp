#include "Random.hpp"

#include <algorithm>

std::mt19937& rngEngine() {
    static std::mt19937 rng(std::random_device{}());
    return rng;
}

bool chance(int percent) {
    int clamped = std::clamp(percent, 0, 100);
    if (clamped <= 0) {
        return false;
    }
    if (clamped >= 100) {
        return true;
    }
    std::uniform_int_distribution<int> dist(1, 100);
    return dist(rngEngine()) <= clamped;
}