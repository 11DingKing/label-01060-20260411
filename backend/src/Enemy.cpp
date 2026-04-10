#include "Enemy.h"
#include "Player.h"
#include "Map.h"
#include "Utils.h"
#include <cmath>

namespace Roguelike {

Enemy::Enemy(EnemyType type, Position pos, int dungeonLevel)
    : type(type), position(pos) {
    
    switch (type) {
        case EnemyType::Rat:
            name = "老鼠";
            symbol = 'r';
            stats = {8, 8, 3, 0, 12, 1, 0, 0};
            expReward = 5;
            goldDrop = Utils::randomInt(1, 5);
            sightRange = 5;
            break;
            
        case EnemyType::Goblin:
            name = "哥布林";
            symbol = 'g';
            stats = {15, 15, 6, 2, 10, 1, 0, 0};
            expReward = 15;
            goldDrop = Utils::randomInt(5, 15);
            sightRange = 7;
            break;
            
        case EnemyType::Orc:
            name = "兽人";
            symbol = 'o';
            stats = {30, 30, 10, 4, 8, 1, 0, 0};
            expReward = 30;
            goldDrop = Utils::randomInt(10, 30);
            sightRange = 6;
            break;
            
        case EnemyType::Troll:
            name = "巨魔";
            symbol = 'T';
            stats = {50, 50, 15, 6, 6, 1, 0, 0};
            expReward = 60;
            goldDrop = Utils::randomInt(20, 50);
            sightRange = 5;
            break;
            
        case EnemyType::Dragon:
            name = "巨龙";
            symbol = 'D';
            stats = {100, 100, 25, 10, 10, 1, 0, 0};
            expReward = 200;
            goldDrop = Utils::randomInt(100, 200);
            sightRange = 10;
            break;
    }
    
    // 根据地下城层数增强
    float multiplier = 1.0f + (dungeonLevel - 1) * 0.15f;
    stats.hp = static_cast<int>(stats.hp * multiplier);
    stats.maxHp = stats.hp;
    stats.attack = static_cast<int>(stats.attack * multiplier);
    stats.defense = static_cast<int>(stats.defense * multiplier);
    expReward = static_cast<int>(expReward * multiplier);
    goldDrop = static_cast<int>(goldDrop * multiplier);
}

void Enemy::update(Player& player, Map& map) {
    if (!isAlive()) return;
    
    int dist = Utils::manhattanDistance(position, player.getPosition());
    
    // 检测玩家
    if (dist <= sightRange && canSeePlayer(player, map)) {
        isAggro = true;
    }
    
    if (isAggro) {
        // 追击玩家
        if (dist == 1) {
            // 已经相邻，不移动（战斗在Game中处理）
        } else {
            moveTowards(player.getPosition(), map);
        }
    } else {
        // 随机移动
        if (Utils::randomChance(30)) {
            moveRandom(map);
        }
    }
}

void Enemy::takeDamage(int damage) {
    int actualDamage = std::max(1, damage - stats.defense);
    stats.hp -= actualDamage;
    if (stats.hp < 0) stats.hp = 0;
}

int Enemy::calculateDamage() const {
    return Utils::randomInt(stats.attack / 2, stats.attack);
}

void Enemy::moveTowards(const Position& target, Map& map) {
    int dx = target.x - position.x;
    int dy = target.y - position.y;
    
    Position newPos = position;
    
    // 简单的追踪AI
    if (std::abs(dx) > std::abs(dy)) {
        newPos.x += (dx > 0) ? 1 : -1;
    } else if (dy != 0) {
        newPos.y += (dy > 0) ? 1 : -1;
    }
    
    // 检查是否可以移动
    if (map.isWalkable(newPos) && !map.getEnemyAt(newPos)) {
        position = newPos;
    } else {
        // 尝试另一个方向
        newPos = position;
        if (dy != 0) {
            newPos.y += (dy > 0) ? 1 : -1;
        } else if (dx != 0) {
            newPos.x += (dx > 0) ? 1 : -1;
        }
        
        if (map.isWalkable(newPos) && !map.getEnemyAt(newPos)) {
            position = newPos;
        }
    }
}

void Enemy::moveRandom(Map& map) {
    static const Position offsets[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    int dir = Utils::randomInt(0, 3);
    
    Position newPos = position + offsets[dir];
    if (map.isWalkable(newPos) && !map.getEnemyAt(newPos)) {
        position = newPos;
    }
}

bool Enemy::canSeePlayer(const Player& player, const Map& map) const {
    // 简单的视线检测
    Position playerPos = player.getPosition();
    int dx = playerPos.x - position.x;
    int dy = playerPos.y - position.y;
    int steps = std::max(std::abs(dx), std::abs(dy));
    
    if (steps == 0) return true;
    
    float xStep = static_cast<float>(dx) / steps;
    float yStep = static_cast<float>(dy) / steps;
    
    float x = static_cast<float>(position.x);
    float y = static_cast<float>(position.y);
    
    for (int i = 0; i < steps; ++i) {
        x += xStep;
        y += yStep;
        int checkX = static_cast<int>(std::round(x));
        int checkY = static_cast<int>(std::round(y));
        
        if (!map.isTransparent(checkX, checkY)) {
            return false;
        }
    }
    
    return true;
}

std::unique_ptr<Enemy> Enemy::createRandom(Position pos, int dungeonLevel) {
    int roll = Utils::randomInt(1, 100);
    EnemyType type;
    
    // 根据层数调整敌人出现概率
    if (dungeonLevel <= 2) {
        if (roll <= 60) type = EnemyType::Rat;
        else type = EnemyType::Goblin;
    } else if (dungeonLevel <= 4) {
        if (roll <= 30) type = EnemyType::Rat;
        else if (roll <= 70) type = EnemyType::Goblin;
        else type = EnemyType::Orc;
    } else if (dungeonLevel <= 7) {
        if (roll <= 20) type = EnemyType::Goblin;
        else if (roll <= 50) type = EnemyType::Orc;
        else if (roll <= 85) type = EnemyType::Troll;
        else type = EnemyType::Dragon;
    } else {
        if (roll <= 15) type = EnemyType::Orc;
        else if (roll <= 45) type = EnemyType::Troll;
        else type = EnemyType::Dragon;
    }
    
    return std::make_unique<Enemy>(type, pos, dungeonLevel);
}

} // namespace Roguelike
