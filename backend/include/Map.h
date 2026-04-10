#pragma once

#include "Types.h"
#include "Item.h"
#include "Enemy.h"
#include <vector>
#include <memory>

namespace Roguelike {

struct Tile {
    TileType type = TileType::Wall;
    bool explored = false;
    bool visible = false;
};

struct Room {
    int x, y, width, height;
    
    Position center() const {
        return {x + width / 2, y + height / 2};
    }
    
    bool intersects(const Room& other) const {
        return x <= other.x + other.width && x + width >= other.x &&
               y <= other.y + other.height && y + height >= other.y;
    }
};

class Map {
public:
    Map(int width, int height, int dungeonLevel);
    ~Map() = default;
    
    // Getters
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getDungeonLevel() const { return dungeonLevel; }
    Position getStartPosition() const { return startPos; }
    Position getStairsPosition() const { return stairsPos; }
    
    // 瓦片操作
    Tile& getTile(int x, int y);
    Tile& getTile(const Position& pos);
    const Tile& getTile(int x, int y) const;
    const Tile& getTile(const Position& pos) const;
    bool isInBounds(int x, int y) const;
    bool isInBounds(const Position& pos) const;
    bool isWalkable(int x, int y) const;
    bool isWalkable(const Position& pos) const;
    bool isTransparent(int x, int y) const;
    
    // 视野计算
    void computeFOV(const Position& origin, int radius);
    void clearVisibility();
    
    // 物品管理
    void addItem(std::unique_ptr<Item> item);
    Item* getItemAt(const Position& pos);
    std::unique_ptr<Item> removeItemAt(const Position& pos);
    const std::vector<std::unique_ptr<Item>>& getItems() const { return items; }
    
    // 敌人管理
    void addEnemy(std::unique_ptr<Enemy> enemy);
    Enemy* getEnemyAt(const Position& pos);
    void removeDeadEnemies();
    std::vector<std::unique_ptr<Enemy>>& getEnemies() { return enemies; }
    const std::vector<std::unique_ptr<Enemy>>& getEnemies() const { return enemies; }
    
    // 地图生成
    void generate();
    
private:
    int width;
    int height;
    int dungeonLevel;
    std::vector<Tile> tiles;
    std::vector<Room> rooms;
    std::vector<std::unique_ptr<Item>> items;
    std::vector<std::unique_ptr<Enemy>> enemies;
    Position startPos;
    Position stairsPos;
    
    // 生成辅助方法
    void createRoom(const Room& room);
    void createHCorridor(int x1, int x2, int y);
    void createVCorridor(int y1, int y2, int x);
    void placeItems();
    void placeEnemies();
    
    // FOV 辅助
    void castLight(int cx, int cy, int row, float start, float end,
                   int radius, int xx, int xy, int yx, int yy);
};

} // namespace Roguelike
