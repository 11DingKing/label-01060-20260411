#pragma once

#include <string>
#include <vector>
#include <memory>
#include <random>
#include <functional>

namespace Roguelike {

// 方向枚举
enum class Direction {
    Up,
    Down,
    Left,
    Right,
    None
};

// 瓦片类型
enum class TileType {
    Floor,      // 地板 .
    Wall,       // 墙壁 #
    Door,       // 门 +
    Stairs,     // 楼梯 >
    Water,      // 水 ~
};

// 物品类型
enum class ItemType {
    Weapon,     // 武器
    Armor,      // 护甲
    Potion,     // 药水
    Scroll,     // 卷轴
    Gold,       // 金币
    Key,        // 钥匙
};

// 敌人类型
enum class EnemyType {
    Rat,        // 老鼠 r
    Goblin,     // 哥布林 g
    Orc,        // 兽人 o
    Troll,      // 巨魔 T
    Dragon,     // 龙 D
};

// 游戏状态
enum class GameState {
    Playing,
    Paused,
    GameOver,
    Victory,
    Inventory,
    Menu,
};

// 位置结构
struct Position {
    int x = 0;
    int y = 0;
    
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
    
    Position operator+(const Position& other) const {
        return {x + other.x, y + other.y};
    }
};

// 统计数据
struct Stats {
    int hp = 100;
    int maxHp = 100;
    int attack = 10;
    int defense = 5;
    int speed = 10;
    int level = 1;
    int exp = 0;
    int expToNext = 100;
};

// 消息日志
struct Message {
    std::string text;
    int color = 7; // 默认白色
};

} // namespace Roguelike
