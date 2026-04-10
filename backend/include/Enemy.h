#pragma once

#include "Types.h"

namespace Roguelike {

class Player;
class Map;

class Enemy {
public:
    Enemy(EnemyType type, Position pos, int dungeonLevel);
    virtual ~Enemy() = default;
    
    // Getters
    EnemyType getType() const { return type; }
    const std::string& getName() const { return name; }
    Position getPosition() const { return position; }
    char getSymbol() const { return symbol; }
    const Stats& getStats() const { return stats; }
    bool isAlive() const { return stats.hp > 0; }
    int getExpReward() const { return expReward; }
    int getGoldDrop() const { return goldDrop; }
    
    // Setters
    void setPosition(Position pos) { position = pos; }
    
    // 行动
    void update(Player& player, Map& map);
    void takeDamage(int damage);
    int calculateDamage() const;
    
    // AI 行为
    void moveTowards(const Position& target, Map& map);
    void moveRandom(Map& map);
    bool canSeePlayer(const Player& player, const Map& map) const;
    
    // 工厂方法
    static std::unique_ptr<Enemy> createRandom(Position pos, int dungeonLevel);
    
private:
    EnemyType type;
    std::string name;
    Position position;
    char symbol;
    Stats stats;
    int expReward;
    int goldDrop;
    int sightRange = 8;
    bool isAggro = false;
};

} // namespace Roguelike
