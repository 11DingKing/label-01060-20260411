#include "Game.h"
#include "Utils.h"
#include "Logger.h"
#include <iostream>

namespace Roguelike {

Game::Game() {
    Utils::initRandom();
}

Game::~Game() {
    ui.cleanup();
}

void Game::run() {
    init();
    
    while (running) {
        render();
        int key = ui.getInput();
        handleInput(key);
        
        if (state == GameState::Playing) {
            update();
        }
    }
}

void Game::init() {
    LOG_INFO("Initializing game...");
    ui.init();
    state = GameState::Menu;
    LOG_INFO("Game initialized, showing menu");
}

void Game::newGame() {
    LOG_INFO("Starting new game...");
    player = std::make_unique<Player>("勇者");
    map = std::make_unique<Map>(MAP_WIDTH, MAP_HEIGHT, 1);
    player->setPosition(map->getStartPosition());
    player->setDungeonLevel(1);
    
    map->computeFOV(player->getPosition(), 8);
    
    ui.clearMessages();
    ui.addMessage("欢迎来到地下城！按?查看帮助", 14);
    
    state = GameState::Playing;
    turnCount = 0;
    LOG_INFO("New game started, player at level 1");
}

void Game::nextLevel() {
    int newLevel = player->getDungeonLevel() + 1;
    
    if (newLevel > MAX_DUNGEON_LEVEL) {
        LOG_INFO("Player reached final level, victory!");
        state = GameState::Victory;
        return;
    }
    
    LOG_INFO("Generating level " + std::to_string(newLevel) + "...");
    map = std::make_unique<Map>(MAP_WIDTH, MAP_HEIGHT, newLevel);
    player->setPosition(map->getStartPosition());
    player->setDungeonLevel(newLevel);
    
    map->computeFOV(player->getPosition(), 8);
    
    ui.addMessage("进入第" + std::to_string(newLevel) + "层", 13);
    LOG_INFO("Level " + std::to_string(newLevel) + " generated successfully");
}

void Game::handleInput(int key) {
    switch (state) {
        case GameState::Menu:
            handleMenuInput(key);
            break;
        case GameState::Playing:
            handlePlayingInput(key);
            break;
        case GameState::Inventory:
            handleInventoryInput(key);
            break;
        case GameState::GameOver:
        case GameState::Victory:
            running = false;
            break;
        default:
            break;
    }
}

void Game::handleMenuInput(int key) {
    switch (key) {
        case 'n':
        case 'N':
            newGame();
            break;
        case 'h':
        case 'H':
            ui.renderHelp();
            ui.getInput();
            break;
        case 'q':
        case 'Q':
            running = false;
            break;
    }
}

void Game::handlePlayingInput(int key) {
    bool moved = false;
    Direction dir = Direction::None;
    
    switch (key) {
        case 'w':
        case 'W':
            dir = Direction::Up;
            break;
        case 's':
        case 'S':
            dir = Direction::Down;
            break;
        case 'a':
        case 'A':
            dir = Direction::Left;
            break;
        case 'd':
        case 'D':
            dir = Direction::Right;
            break;
        case 'g':
        case 'G':
            checkPickup();
            moved = true;
            break;
        case 'i':
        case 'I':
            state = GameState::Inventory;
            break;
        case '.':
            player->rest();
            ui.addMessage("休息中...", 7);
            moved = true;
            break;
        case '>':
            checkStairs();
            break;
        case '?':
            ui.renderHelp();
            ui.getInput();
            break;
        case 'q':
        case 'Q':
            running = false;
            break;
    }
    
    if (dir != Direction::None) {
        Position offset = Utils::directionToOffset(dir);
        Position newPos = player->getPosition() + offset;
        
        // 检查是否有敌人
        Enemy* enemy = map->getEnemyAt(newPos);
        if (enemy) {
            combat(*enemy);
            moved = true;
        } else if (player->move(dir, *map)) {
            moved = true;
            map->computeFOV(player->getPosition(), 8);
            
            // 检查脚下物品
            Item* item = map->getItemAt(player->getPosition());
            if (item) {
                ui.addMessage("发现: " + item->getDescription(), 11);
            }
        }
    }
    
    if (moved) {
        ++turnCount;
    }
}

void Game::handleInventoryInput(int key) {
    if (key == 27 || key == 'i' || key == 'I') { // ESC or I
        state = GameState::Playing;
        inventoryPage = 0;
        return;
    }
    
    int totalItems = static_cast<int>(player->getInventory().size());
    int itemsPerPage = 10;
    int totalPages = (totalItems + itemsPerPage - 1) / itemsPerPage;
    if (totalPages == 0) totalPages = 1;
    
    // 翻页: < 或 ,
    if (key == ',' || key == '<') {
        if (inventoryPage > 0) {
            inventoryPage--;
            ui.renderInventory(*player, inventoryPage);
        }
        return;
    }
    
    // 翻页: > 或 .
    if (key == '.' || key == '>') {
        if (inventoryPage < totalPages - 1) {
            inventoryPage++;
            ui.renderInventory(*player, inventoryPage);
        }
        return;
    }
    
    // X键进入丢弃模式
    if (key == 'x' || key == 'X') {
        // 直接在背包界面显示丢弃模式提示
        ui.renderInventory(*player, inventoryPage, true); // true表示丢弃模式
        int dropKey = ui.getInput();
        int displayIndex = -1;
        if (dropKey >= '1' && dropKey <= '9') {
            displayIndex = dropKey - '1';
        } else if (dropKey == '0') {
            displayIndex = 9;
        }
        if (displayIndex >= 0) {
            int actualIndex = inventoryPage * itemsPerPage + displayIndex;
            if (actualIndex < totalItems) {
                const auto& item = player->getInventory()[actualIndex];
                ui.addMessage("丢弃了 " + item->getName(), 7);
                player->dropItem(actualIndex, *map);
                ui.renderInventory(*player, inventoryPage);
            }
        }
        return;
    }
    
    // 1-9, 0 选择物品使用/装备
    int displayIndex = -1;
    if (key >= '1' && key <= '9') {
        displayIndex = key - '1';
    } else if (key == '0') {
        displayIndex = 9;
    }
    
    if (displayIndex >= 0) {
        int actualIndex = inventoryPage * itemsPerPage + displayIndex;
        if (actualIndex < totalItems) {
            const auto& item = player->getInventory()[actualIndex];
            std::string itemName = item->getName();
            ItemType itemType = item->getType();
            player->useItem(actualIndex);
            
            if (itemType == ItemType::Potion) {
                ui.addMessage("喝下了 " + itemName, 10);
            } else {
                ui.addMessage("装备了 " + itemName, 14);
            }
            ui.renderInventory(*player, inventoryPage);
        }
    }
}

void Game::update() {
    if (!player->isAlive()) {
        LOG_INFO("Player died, game over");
        state = GameState::GameOver;
        return;
    }
    
    updateEnemies();
    map->removeDeadEnemies();
}

void Game::updateEnemies() {
    for (auto& enemy : map->getEnemies()) {
        if (!enemy->isAlive()) continue;
        
        enemy->update(*player, *map);
        
        // 检查敌人是否与玩家相邻
        int dist = Utils::manhattanDistance(enemy->getPosition(), player->getPosition());
        if (dist == 1) {
            int damage = enemy->calculateDamage();
            player->takeDamage(damage);
            ui.addMessage(enemy->getName() + "攻击你 -" + std::to_string(damage) + "HP", 12);
            
            if (!player->isAlive()) {
                ui.addMessage("被" + enemy->getName() + "击杀!", 12);
            }
        }
    }
}

void Game::checkPickup() {
    // 先检查是否有物品
    Item* itemPtr = map->getItemAt(player->getPosition());
    if (!itemPtr) {
        ui.addMessage("这里没有东西", 7);
        return;
    }
    
    std::string itemDesc = itemPtr->getDescription();
    ItemType itemType = itemPtr->getType();
    
    if (itemType == ItemType::Gold) {
        auto item = map->removeItemAt(player->getPosition());
        player->addGold(item->getValue());
        ui.addMessage("获得" + std::to_string(item->getValue()) + "金币", 14);
    } else {
        // 检查背包是否已满
        if (player->getInventory().size() >= 20) {
            ui.addMessage("背包已满，无法拾取!", 12);
            return;
        }
        auto item = map->removeItemAt(player->getPosition());
        player->pickupItem(std::move(item));
        ui.addMessage("拾取了 " + itemDesc, 10);
    }
}

void Game::checkStairs() {
    if (player->getPosition() == map->getStairsPosition()) {
        nextLevel();
    } else {
        ui.addMessage("这里没有楼梯", 7);
    }
}

void Game::combat(Enemy& enemy) {
    int damage = player->calculateDamage();
    enemy.takeDamage(damage);
    
    ui.addMessage("攻击" + enemy.getName() + " -" + std::to_string(damage) + "HP", 10);
    
    if (!enemy.isAlive()) {
        ui.addMessage("击杀了" + enemy.getName() + "!", 14);
        player->gainExp(enemy.getExpReward());
        player->addGold(enemy.getGoldDrop());
        
        ui.addMessage("+" + std::to_string(enemy.getExpReward()) + "经验 +" +
                     std::to_string(enemy.getGoldDrop()) + "金币", 14);
        
        // 检查升级
        if (player->getStats().exp >= player->getStats().expToNext) {
            ui.addMessage("升级了! 等级" + std::to_string(player->getStats().level + 1), 14);
        }
    }
}

void Game::render() {
    switch (state) {
        case GameState::Menu:
            ui.renderTitle();
            break;
        case GameState::Playing:
            ui.render(*map, *player);
            break;
        case GameState::Inventory:
            ui.renderInventory(*player, inventoryPage);
            break;
        case GameState::GameOver:
            ui.renderGameOver(*player, false);
            break;
        case GameState::Victory:
            ui.renderGameOver(*player, true);
            break;
        default:
            break;
    }
}

} // namespace Roguelike
