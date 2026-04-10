#include "Player.h"
#include "Map.h"
#include "Utils.h"

namespace Roguelike {

Player::Player(const std::string& name)
    : name(name), position({0, 0}) {
    stats.hp = 100;
    stats.maxHp = 100;
    stats.attack = 10;
    stats.defense = 5;
    stats.speed = 10;
    stats.level = 1;
    stats.exp = 0;
    stats.expToNext = 100;
}

bool Player::move(Direction dir, Map& map) {
    Position offset = Utils::directionToOffset(dir);
    Position newPos = position + offset;
    
    if (map.isWalkable(newPos)) {
        position = newPos;
        return true;
    }
    return false;
}

int Player::calculateDamage() const {
    int baseDamage = Utils::randomInt(stats.attack / 2, stats.attack);
    int weaponBonus = equippedWeapon ? equippedWeapon->getBonus() : 0;
    return baseDamage + weaponBonus;
}

int Player::getAttackPower() const {
    int weaponBonus = equippedWeapon ? equippedWeapon->getBonus() : 0;
    return stats.attack + weaponBonus;
}

int Player::calculateDefense() const {
    int armorBonus = equippedArmor ? equippedArmor->getBonus() : 0;
    return stats.defense + armorBonus;
}

void Player::takeDamage(int damage) {
    int actualDamage = std::max(1, damage - calculateDefense());
    stats.hp -= actualDamage;
    if (stats.hp < 0) stats.hp = 0;
}

void Player::heal(int amount) {
    stats.hp = std::min(stats.hp + amount, stats.maxHp);
}

void Player::gainExp(int amount) {
    stats.exp += amount;
    while (stats.exp >= stats.expToNext) {
        levelUp();
    }
}

void Player::levelUp() {
    stats.exp -= stats.expToNext;
    stats.level++;
    stats.expToNext = static_cast<int>(stats.expToNext * 1.5);
    
    // 属性提升
    stats.maxHp += 10;
    stats.hp = stats.maxHp;
    stats.attack += 2;
    stats.defense += 1;
}

bool Player::spendGold(int amount) {
    if (gold >= amount) {
        gold -= amount;
        return true;
    }
    return false;
}

bool Player::pickupItem(std::unique_ptr<Item> item) {
    if (item->getType() == ItemType::Gold) {
        addGold(item->getValue());
        return true;
    } else if (inventory.size() < MAX_INVENTORY_SIZE) {
        item->setPickedUp(true);
        inventory.push_back(std::move(item));
        return true;
    }
    return false;  // 背包已满
}

void Player::useItem(int index) {
    if (index < 0 || index >= static_cast<int>(inventory.size())) return;
    
    Item* item = inventory[index].get();
    
    if (item->getType() == ItemType::Potion) {
        heal(item->getBonus());
        inventory.erase(inventory.begin() + index);
    } else if (item->getType() == ItemType::Weapon || item->getType() == ItemType::Armor) {
        equipItem(index);
    }
}

void Player::equipItem(int index) {
    if (index < 0 || index >= static_cast<int>(inventory.size())) return;
    
    Item* item = inventory[index].get();
    
    if (item->getType() == ItemType::Weapon) {
        equippedWeapon = item;
    } else if (item->getType() == ItemType::Armor) {
        equippedArmor = item;
    }
}

void Player::dropItem(int index, Map& map) {
    if (index < 0 || index >= static_cast<int>(inventory.size())) return;
    
    auto item = std::move(inventory[index]);
    inventory.erase(inventory.begin() + index);
    
    // 检查是否是装备中的物品
    if (item.get() == equippedWeapon) equippedWeapon = nullptr;
    if (item.get() == equippedArmor) equippedArmor = nullptr;
    
    item->setPosition(position);
    item->setPickedUp(false);
    map.addItem(std::move(item));
}

void Player::rest() {
    if (stats.hp < stats.maxHp) {
        heal(1);
    }
}

} // namespace Roguelike
