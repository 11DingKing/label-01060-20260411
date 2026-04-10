#pragma once

#include "Types.h"
#include <vector>
#include <string>
#include <deque>

namespace Roguelike {

class Map;
class Player;

class UI {
public:
    UI();
    ~UI();
    
    // 初始化和清理
    void init();
    void cleanup();
    
    // 屏幕操作
    void clear();
    void refresh();
    void setCursor(int x, int y);
    
    // 输入
    int getInput();
    std::string getStringInput(const std::string& prompt);
    
    // 渲染
    void render(const Map& map, const Player& player);
    void renderMap(const Map& map, const Player& player);
    void renderStats(const Player& player);
    void renderMessages();
    void renderInventory(const Player& player, int page, bool dropMode = false);
    void renderHelp();
    void renderGameOver(const Player& player, bool victory);
    void renderTitle();
    
    // 消息系统
    void addMessage(const std::string& text, int color = 7);
    void clearMessages();
    
    // 颜色
    void setColor(int color);
    void resetColor();
    
    // 获取终端尺寸
    int getTerminalWidth() const { return termWidth; }
    int getTerminalHeight() const { return termHeight; }
    
private:
    int termWidth = 120;
    int termHeight = 30;
    std::deque<Message> messages;
    static const int MAX_MESSAGES = 10;
    static const int MSG_PANEL_WIDTH = 55;
    static const int MAP_WIDTH = 60;
    
    // 平台相关
    void enableRawMode();
    void disableRawMode();
    void getTerminalSize();
    
    // 渲染辅助
    char getTileChar(TileType type) const;
    int getTileColor(TileType type, bool visible, bool explored) const;
    void drawBox(int x, int y, int width, int height);
    void printAt(int x, int y, const std::string& text);
    void printCentered(int y, const std::string& text);
    
#ifdef _WIN32
    void* hConsole;
    unsigned long originalMode;
#else
    void* originalTermios;
#endif
};

} // namespace Roguelike
