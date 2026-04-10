#pragma once

#include "Types.h"
#include "Map.h"
#include "Player.h"
#include "UI.h"
#include <memory>

namespace Roguelike {

class Game {
public:
    Game();
    ~Game();
    
    // 游戏主循环
    void run();
    
    // 游戏状态
    GameState getState() const { return state; }
    void setState(GameState newState) { state = newState; }
    
private:
    // 初始化
    void init();
    void newGame();
    void nextLevel();
    
    // 输入处理
    void handleInput(int key);
    void handlePlayingInput(int key);
    void handleInventoryInput(int key);
    void handleMenuInput(int key);
    
    // 游戏逻辑
    void update();
    void updateEnemies();
    void checkPickup();
    void checkStairs();
    void combat(Enemy& enemy);
    
    // 渲染
    void render();
    
    // 成员变量
    GameState state = GameState::Menu;
    std::unique_ptr<Map> map;
    std::unique_ptr<Player> player;
    UI ui;
    
    int turnCount = 0;
    bool running = true;
    int inventoryPage = 0;
    
    // 常量
    static const int MAP_WIDTH = 60;
    static const int MAP_HEIGHT = 20;
    static const int MAX_DUNGEON_LEVEL = 10;
};

} // namespace Roguelike
