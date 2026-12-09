#pragma once

#include <random>

std::mt19937& rngEngine();

// 依百分比（0~100）判定是否命中
bool chance(int percent);