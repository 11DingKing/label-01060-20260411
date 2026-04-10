#pragma once

#include "Types.h"

namespace Roguelike {

class Item {
public:
    Item(ItemType type, const std::string& name, Position pos);
    virtual ~Item() = default;
    
    // Getters
    ItemType getType() const { return type; }
    const std::string& getName() const { return name; }
    Position getPosition() const { return position; }
    char getSymbol() const { return symbol; }
    int getValue() const { return value; }
    int getBonus() const { return bonus; }
    bool isPickedUp() const { return pickedUp; }
    
    // Setters
    void setPosition(Position pos) { position = pos; }
    void setPickedUp(bool picked) { pickedUp = picked; }
    
    // 获取描述
    std::string getDescription() const;
    
    // 工厂方法
    static std::unique_ptr<Item> createRandom(Position pos, int dungeonLevel);
    static std::unique_ptr<Item> createWeapon(Position pos, int level);
    static std::unique_ptr<Item> createArmor(Position pos, int level);
    static std::unique_ptr<Item> createPotion(Position pos);
    static std::unique_ptr<Item> createGold(Position pos, int amount);
    
private:
    ItemType type;
    std::string name;
    Position position;
    char symbol;
    int value;      // 金币价值
    int bonus;      // 属性加成
    bool pickedUp = false;
};

} // namespace Roguelike
