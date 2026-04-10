#include "Utils.h"
#include <cmath>

namespace Roguelike {

std::mt19937 Utils::rng;
bool Utils::initialized = false;

void Utils::initRandom() {
    if (!initialized) {
        auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        rng.seed(static_cast<unsigned int>(seed));
        initialized = true;
    }
}

int Utils::randomInt(int min, int max) {
    if (!initialized) initRandom();
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

bool Utils::randomChance(int percent) {
    return randomInt(1, 100) <= percent;
}

int Utils::manhattanDistance(const Position& a, const Position& b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

double Utils::euclideanDistance(const Position& a, const Position& b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

Position Utils::directionToOffset(Direction dir) {
    switch (dir) {
        case Direction::Up:    return {0, -1};
        case Direction::Down:  return {0, 1};
        case Direction::Left:  return {-1, 0};
        case Direction::Right: return {1, 0};
        default:               return {0, 0};
    }
}

Direction Utils::offsetToDirection(const Position& offset) {
    if (offset.x == 0 && offset.y == -1) return Direction::Up;
    if (offset.x == 0 && offset.y == 1)  return Direction::Down;
    if (offset.x == -1 && offset.y == 0) return Direction::Left;
    if (offset.x == 1 && offset.y == 0)  return Direction::Right;
    return Direction::None;
}

int Utils::getColorCode(char c) {
    switch (c) {
        case '@': return 14; // 黄色 - 玩家
        case 'r': return 8;  // 灰色 - 老鼠
        case 'g': return 10; // 绿色 - 哥布林
        case 'o': return 6;  // 棕色 - 兽人
        case 'T': return 5;  // 紫色 - 巨魔
        case 'D': return 12; // 红色 - 龙
        case '$': return 14; // 黄色 - 金币
        case '!': return 13; // 粉色 - 药水
        case '/': return 7;  // 白色 - 武器
        case '[': return 11; // 青色 - 护甲
        case '?': return 15; // 亮白 - 卷轴
        case '>': return 15; // 亮白 - 楼梯
        case '#': return 8;  // 灰色 - 墙
        case '.': return 7;  // 白色 - 地板
        case '+': return 6;  // 棕色 - 门
        case '~': return 9;  // 蓝色 - 水
        default:  return 7;
    }
}

} // namespace Roguelike
