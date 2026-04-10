#pragma once

#include "Types.h"
#include "Item.h"
#include <vector>
#include <memory>

namespace Roguelike {

class Map;

class Player {
public:
    Player(const std::string& name);
    ~Player() = default;
    
    // Getters
    const std::string& getName() const { return name; }
    Position getPosition() const { return position; }
    const Stats& getStats() const { return stats; }
    int getGold() const { return gold; }
    int getDungeonLevel() const { return dungeonLevel; }
    bool isAlive() const { return stats.hp > 0; }
    const std::vector<std::unique_ptr<Item>>& getInventory() const { return inventory; }
    Item* getEquippedWeapon() const { return equippedWeapon; }
    Item* getEquippedArmor() const { return equippedArmor; }
    
    // Setters
    void setPosition(Position pos) { position = pos; }
    void setDungeonLevel(int level) { dungeonLevel = level; }
    
    // 移动
    bool move(Direction dir, Map& map);
    
    // 战斗
    int calculateDamage() const;      // 战斗时的随机伤害
    int getAttackPower() const;       // 显示用的基础攻击力
    int calculateDefense() const;
    void takeDamage(int damage);
    void heal(int amount);
    
    // 经验和升级
    void gainExp(int amount);
    void levelUp();
    
    // 金币
    void addGold(int amount) { gold += amount; }
    bool spendGold(int amount);
    
    // 物品管理
    bool pickupItem(std::unique_ptr<Item> item);  // 返回是否成功拾取
    void useItem(int index);
    void equipItem(int index);
    void dropItem(int index, Map& map);
    
    // 状态
    void rest();
    
private:
    std::string name;
    Position position;
    Stats stats;
    int gold = 0;
    int dungeonLevel = 1;
    
    std::vector<std::unique_ptr<Item>> inventory;
    Item* equippedWeapon = nullptr;
    Item* equippedArmor = nullptr;
    
    static const int MAX_INVENTORY_SIZE = 20;
};

} // namespace Roguelike
