#include "Item.h"
#include "Utils.h"

namespace Roguelike {

Item::Item(ItemType type, const std::string& name, Position pos)
    : type(type), name(name), position(pos), value(0), bonus(0) {
    switch (type) {
        case ItemType::Weapon:
            symbol = '/';
            break;
        case ItemType::Armor:
            symbol = '[';
            break;
        case ItemType::Potion:
            symbol = '!';
            break;
        case ItemType::Scroll:
            symbol = '?';
            break;
        case ItemType::Gold:
            symbol = '$';
            break;
        case ItemType::Key:
            symbol = '*';
            break;
    }
}

std::string Item::getDescription() const {
    std::string desc = name;
    if (type == ItemType::Weapon) {
        desc += " (+" + std::to_string(bonus) + "攻击)";
    } else if (type == ItemType::Armor) {
        desc += " (+" + std::to_string(bonus) + "防御)";
    } else if (type == ItemType::Potion) {
        desc += " (+" + std::to_string(bonus) + "HP)";
    } else if (type == ItemType::Gold) {
        desc += " (" + std::to_string(value) + "金)";
    }
    return desc;
}

std::unique_ptr<Item> Item::createRandom(Position pos, int dungeonLevel) {
    int roll = Utils::randomInt(1, 100);
    
    if (roll <= 40) {
        return createGold(pos, Utils::randomInt(5, 20) * dungeonLevel);
    } else if (roll <= 60) {
        return createPotion(pos);
    } else if (roll <= 80) {
        return createWeapon(pos, dungeonLevel);
    } else {
        return createArmor(pos, dungeonLevel);
    }
}

std::unique_ptr<Item> Item::createWeapon(Position pos, int level) {
    static const std::vector<std::string> weaponNames = {
        "匕首", "短剑", "长剑", "战斧", "钉锤",
        "连枷", "长矛", "戟", "巨剑", "战锤"
    };
    
    int tier = std::min(level, static_cast<int>(weaponNames.size()));
    int index = Utils::randomInt(0, tier - 1);
    
    auto item = std::make_unique<Item>(ItemType::Weapon, weaponNames[index], pos);
    item->bonus = Utils::randomInt(1, 3) + level;
    item->value = item->bonus * 10;
    return item;
}

std::unique_ptr<Item> Item::createArmor(Position pos, int level) {
    static const std::vector<std::string> armorNames = {
        "布甲", "皮甲", "镶钉皮甲", "锁子甲",
        "鳞甲", "板甲", "龙鳞甲", "秘银甲"
    };
    
    int tier = std::min(level, static_cast<int>(armorNames.size()));
    int index = Utils::randomInt(0, tier - 1);
    
    auto item = std::make_unique<Item>(ItemType::Armor, armorNames[index], pos);
    item->bonus = Utils::randomInt(1, 2) + level;
    item->value = item->bonus * 15;
    return item;
}

std::unique_ptr<Item> Item::createPotion(Position pos) {
    static const std::vector<std::pair<std::string, int>> potions = {
        {"小型治疗药水", 20},
        {"治疗药水", 40},
        {"大型治疗药水", 60},
        {"完全治疗药水", 100}
    };
    
    int index = Utils::randomInt(0, static_cast<int>(potions.size()) - 1);
    auto item = std::make_unique<Item>(ItemType::Potion, potions[index].first, pos);
    item->bonus = potions[index].second;
    item->value = item->bonus / 2;
    return item;
}

std::unique_ptr<Item> Item::createGold(Position pos, int amount) {
    auto item = std::make_unique<Item>(ItemType::Gold, "金币", pos);
    item->value = amount;
    return item;
}

} // namespace Roguelike
