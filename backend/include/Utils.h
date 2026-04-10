#pragma once

#include "Types.h"
#include <random>
#include <chrono>

namespace Roguelike {

class Utils {
public:
    // 随机数生成
    static int randomInt(int min, int max);
    static bool randomChance(int percent);
    
    // 距离计算
    static int manhattanDistance(const Position& a, const Position& b);
    static double euclideanDistance(const Position& a, const Position& b);
    
    // 方向转换
    static Position directionToOffset(Direction dir);
    static Direction offsetToDirection(const Position& offset);
    
    // 颜色代码
    static int getColorCode(char c);
    
    // 初始化随机数生成器
    static void initRandom();
    
private:
    static std::mt19937 rng;
    static bool initialized;
};

} // namespace Roguelike
