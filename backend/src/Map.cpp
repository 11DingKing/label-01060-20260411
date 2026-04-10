#include "Map.h"
#include "Utils.h"
#include "Logger.h"
#include <algorithm>
#include <cmath>

namespace Roguelike {

Map::Map(int width, int height, int dungeonLevel)
    : width(width), height(height), dungeonLevel(dungeonLevel) {
    tiles.resize(width * height);
    generate();
}

Tile& Map::getTile(int x, int y) {
    return tiles[y * width + x];
}

Tile& Map::getTile(const Position& pos) {
    return getTile(pos.x, pos.y);
}

const Tile& Map::getTile(int x, int y) const {
    return tiles[y * width + x];
}

const Tile& Map::getTile(const Position& pos) const {
    return getTile(pos.x, pos.y);
}

bool Map::isInBounds(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

bool Map::isInBounds(const Position& pos) const {
    return isInBounds(pos.x, pos.y);
}

bool Map::isWalkable(int x, int y) const {
    if (!isInBounds(x, y)) return false;
    TileType type = getTile(x, y).type;
    return type == TileType::Floor || type == TileType::Door || type == TileType::Stairs;
}

bool Map::isWalkable(const Position& pos) const {
    return isWalkable(pos.x, pos.y);
}

bool Map::isTransparent(int x, int y) const {
    if (!isInBounds(x, y)) return false;
    TileType type = getTile(x, y).type;
    return type != TileType::Wall;
}

void Map::computeFOV(const Position& origin, int radius) {
    clearVisibility();
    
    // 标记玩家位置可见
    if (isInBounds(origin)) {
        getTile(origin).visible = true;
        getTile(origin).explored = true;
    }
    
    // 使用 shadowcasting 算法
    for (int octant = 0; octant < 8; ++octant) {
        int xx, xy, yx, yy;
        switch (octant) {
            case 0: xx = 1;  xy = 0;  yx = 0;  yy = 1;  break;
            case 1: xx = 0;  xy = 1;  yx = 1;  yy = 0;  break;
            case 2: xx = 0;  xy = -1; yx = 1;  yy = 0;  break;
            case 3: xx = -1; xy = 0;  yx = 0;  yy = 1;  break;
            case 4: xx = -1; xy = 0;  yx = 0;  yy = -1; break;
            case 5: xx = 0;  xy = -1; yx = -1; yy = 0;  break;
            case 6: xx = 0;  xy = 1;  yx = -1; yy = 0;  break;
            case 7: xx = 1;  xy = 0;  yx = 0;  yy = -1; break;
            default: xx = 1; xy = 0;  yx = 0;  yy = 1;  break;
        }
        castLight(origin.x, origin.y, 1, 1.0f, 0.0f, radius, xx, xy, yx, yy);
    }
}

void Map::castLight(int cx, int cy, int row, float start, float end,
                    int radius, int xx, int xy, int yx, int yy) {
    if (start < end) return;
    
    float newStart = 0.0f;
    bool blocked = false;
    
    for (int distance = row; distance <= radius && !blocked; ++distance) {
        int dy = -distance;
        for (int dx = -distance; dx <= 0; ++dx) {
            int mapX = cx + dx * xx + dy * xy;
            int mapY = cy + dx * yx + dy * yy;
            
            float leftSlope = (dx - 0.5f) / (dy + 0.5f);
            float rightSlope = (dx + 0.5f) / (dy - 0.5f);
            
            if (start < rightSlope) continue;
            if (end > leftSlope) break;
            
            // 计算距离
            float dist = std::sqrt(static_cast<float>(dx * dx + dy * dy));
            if (dist <= radius && isInBounds(mapX, mapY)) {
                getTile(mapX, mapY).visible = true;
                getTile(mapX, mapY).explored = true;
            }
            
            if (blocked) {
                if (!isTransparent(mapX, mapY)) {
                    newStart = rightSlope;
                } else {
                    blocked = false;
                    start = newStart;
                }
            } else {
                if (!isTransparent(mapX, mapY) && distance < radius) {
                    blocked = true;
                    castLight(cx, cy, distance + 1, start, leftSlope, radius, xx, xy, yx, yy);
                    newStart = rightSlope;
                }
            }
        }
    }
}

void Map::clearVisibility() {
    for (auto& tile : tiles) {
        tile.visible = false;
    }
}

void Map::addItem(std::unique_ptr<Item> item) {
    items.push_back(std::move(item));
}

Item* Map::getItemAt(const Position& pos) {
    for (auto& item : items) {
        if (!item->isPickedUp() && item->getPosition() == pos) {
            return item.get();
        }
    }
    return nullptr;
}

std::unique_ptr<Item> Map::removeItemAt(const Position& pos) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (!(*it)->isPickedUp() && (*it)->getPosition() == pos) {
            auto item = std::move(*it);
            items.erase(it);
            return item;
        }
    }
    return nullptr;
}

void Map::addEnemy(std::unique_ptr<Enemy> enemy) {
    enemies.push_back(std::move(enemy));
}

Enemy* Map::getEnemyAt(const Position& pos) {
    for (auto& enemy : enemies) {
        if (enemy->isAlive() && enemy->getPosition() == pos) {
            return enemy.get();
        }
    }
    return nullptr;
}

void Map::removeDeadEnemies() {
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [](const std::unique_ptr<Enemy>& e) { return !e->isAlive(); }),
        enemies.end()
    );
}

void Map::generate() {
    LOG_INFO("Generating map " + std::to_string(width) + "x" + std::to_string(height) + 
             " for dungeon level " + std::to_string(dungeonLevel));
    
    // 初始化为墙壁
    for (auto& tile : tiles) {
        tile.type = TileType::Wall;
        tile.explored = false;
        tile.visible = false;
    }
    
    rooms.clear();
    
    // 生成房间
    int maxRooms = 10 + dungeonLevel;
    int minRoomSize = 4;
    int maxRoomSize = 10;
    
    for (int i = 0; i < maxRooms * 3; ++i) {
        int w = Utils::randomInt(minRoomSize, maxRoomSize);
        int h = Utils::randomInt(minRoomSize, maxRoomSize);
        int x = Utils::randomInt(1, width - w - 1);
        int y = Utils::randomInt(1, height - h - 1);
        
        Room newRoom = {x, y, w, h};
        
        bool overlaps = false;
        for (const auto& room : rooms) {
            if (newRoom.intersects(room)) {
                overlaps = true;
                break;
            }
        }
        
        if (!overlaps) {
            createRoom(newRoom);
            
            if (!rooms.empty()) {
                Position prevCenter = rooms.back().center();
                Position newCenter = newRoom.center();
                
                if (Utils::randomChance(50)) {
                    createHCorridor(prevCenter.x, newCenter.x, prevCenter.y);
                    createVCorridor(prevCenter.y, newCenter.y, newCenter.x);
                } else {
                    createVCorridor(prevCenter.y, newCenter.y, prevCenter.x);
                    createHCorridor(prevCenter.x, newCenter.x, newCenter.y);
                }
            }
            
            rooms.push_back(newRoom);
            
            if (static_cast<int>(rooms.size()) >= maxRooms) break;
        }
    }
    
    LOG_DEBUG("Generated " + std::to_string(rooms.size()) + " rooms");
    
    // 设置起点和楼梯
    if (!rooms.empty()) {
        startPos = rooms.front().center();
        stairsPos = rooms.back().center();
        getTile(stairsPos).type = TileType::Stairs;
    }
    
    // 放置物品和敌人
    placeItems();
    placeEnemies();
}

void Map::createRoom(const Room& room) {
    for (int y = room.y; y < room.y + room.height; ++y) {
        for (int x = room.x; x < room.x + room.width; ++x) {
            getTile(x, y).type = TileType::Floor;
        }
    }
}

void Map::createHCorridor(int x1, int x2, int y) {
    int minX = std::min(x1, x2);
    int maxX = std::max(x1, x2);
    for (int x = minX; x <= maxX; ++x) {
        if (isInBounds(x, y)) {
            getTile(x, y).type = TileType::Floor;
        }
    }
}

void Map::createVCorridor(int y1, int y2, int x) {
    int minY = std::min(y1, y2);
    int maxY = std::max(y1, y2);
    for (int y = minY; y <= maxY; ++y) {
        if (isInBounds(x, y)) {
            getTile(x, y).type = TileType::Floor;
        }
    }
}

void Map::placeItems() {
    int itemCount = Utils::randomInt(3, 6) + dungeonLevel;
    int placedItems = 0;
    
    for (int i = 0; i < itemCount; ++i) {
        if (rooms.empty()) break;
        
        const Room& room = rooms[Utils::randomInt(0, static_cast<int>(rooms.size()) - 1)];
        Position pos = {
            Utils::randomInt(room.x + 1, room.x + room.width - 2),
            Utils::randomInt(room.y + 1, room.y + room.height - 2)
        };
        
        if (pos != startPos && pos != stairsPos && !getItemAt(pos)) {
            addItem(Item::createRandom(pos, dungeonLevel));
            placedItems++;
        }
    }
    LOG_DEBUG("Placed " + std::to_string(placedItems) + " items");
}

void Map::placeEnemies() {
    int enemyCount = Utils::randomInt(3, 5) + dungeonLevel;
    int placedEnemies = 0;
    
    for (int i = 0; i < enemyCount; ++i) {
        if (rooms.size() < 2) break;
        
        // 不在起始房间放敌人
        int roomIndex = Utils::randomInt(1, static_cast<int>(rooms.size()) - 1);
        const Room& room = rooms[roomIndex];
        
        Position pos = {
            Utils::randomInt(room.x + 1, room.x + room.width - 2),
            Utils::randomInt(room.y + 1, room.y + room.height - 2)
        };
        
        if (pos != startPos && pos != stairsPos && !getEnemyAt(pos)) {
            addEnemy(Enemy::createRandom(pos, dungeonLevel));
            placedEnemies++;
        }
    }
    LOG_DEBUG("Placed " + std::to_string(placedEnemies) + " enemies");
}

} // namespace Roguelike
