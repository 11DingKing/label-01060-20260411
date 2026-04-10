#include "UI.h"
#include "Map.h"
#include "Player.h"
#include "Utils.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#endif

namespace Roguelike {

UI::UI() {
#ifdef _WIN32
    hConsole = nullptr;
    originalMode = 0;
#else
    originalTermios = nullptr;
#endif
}

UI::~UI() {
    cleanup();
}

void UI::init() {
#ifdef _WIN32
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(hConsole, &mode);
    originalMode = mode;
    mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hConsole, mode);
    
    // 设置控制台代码页为UTF-8
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    // 设置控制台大小
    SMALL_RECT windowSize = {0, 0, 119, 27};
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
#else
    // Linux/macOS 设置 locale 支持 UTF-8
    setlocale(LC_ALL, "");
    
    originalTermios = new struct termios;
    tcgetattr(STDIN_FILENO, static_cast<struct termios*>(originalTermios));
    enableRawMode();
#endif
    getTerminalSize();
    clear();
}

void UI::cleanup() {
#ifdef _WIN32
    if (hConsole) {
        SetConsoleMode(hConsole, originalMode);
    }
#else
    if (originalTermios) {
        disableRawMode();
        delete static_cast<struct termios*>(originalTermios);
        originalTermios = nullptr;
    }
#endif
    resetColor();
    std::cout << "\033[?25h"; // 显示光标
}

void UI::enableRawMode() {
#ifndef _WIN32
    struct termios raw = *static_cast<struct termios*>(originalTermios);
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
#endif
}

void UI::disableRawMode() {
#ifndef _WIN32
    if (originalTermios) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, static_cast<struct termios*>(originalTermios));
    }
#endif
}

void UI::getTerminalSize() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
        termWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        termHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
#else
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
        termWidth = w.ws_col;
        termHeight = w.ws_row;
    }
#endif
}

void UI::clear() {
    std::cout << "\033[2J\033[H";
    std::cout.flush();
}

void UI::refresh() {
    std::cout.flush();
}

void UI::setCursor(int x, int y) {
    std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H";
}

int UI::getInput() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        ch = _getch();
        switch (ch) {
            case 72: return 'w'; // Up
            case 80: return 's'; // Down
            case 75: return 'a'; // Left
            case 77: return 'd'; // Right
        }
    }
    return ch;
#else
    char c;
    if (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\033') {
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) == 1 &&
                read(STDIN_FILENO, &seq[1], 1) == 1) {
                if (seq[0] == '[') {
                    switch (seq[1]) {
                        case 'A': return 'w'; // Up
                        case 'B': return 's'; // Down
                        case 'C': return 'd'; // Right
                        case 'D': return 'a'; // Left
                    }
                }
            }
        }
        return c;
    }
    return -1;
#endif
}

std::string UI::getStringInput(const std::string& prompt) {
    std::cout << prompt;
    std::cout.flush();
    
#ifndef _WIN32
    disableRawMode();
#endif
    
    std::string input;
    std::getline(std::cin, input);
    
#ifndef _WIN32
    enableRawMode();
#endif
    
    return input;
}

void UI::setColor(int color) {
    static const char* colors[] = {
        "\033[30m",   // 0: 黑
        "\033[34m",   // 1: 蓝
        "\033[32m",   // 2: 绿
        "\033[36m",   // 3: 青
        "\033[31m",   // 4: 红
        "\033[35m",   // 5: 紫
        "\033[33m",   // 6: 棕/黄
        "\033[37m",   // 7: 白
        "\033[90m",   // 8: 亮黑/灰
        "\033[94m",   // 9: 亮蓝
        "\033[92m",   // 10: 亮绿
        "\033[96m",   // 11: 亮青
        "\033[91m",   // 12: 亮红
        "\033[95m",   // 13: 亮紫
        "\033[93m",   // 14: 亮黄
        "\033[97m",   // 15: 亮白
    };
    
    if (color >= 0 && color < 16) {
        std::cout << colors[color];
    }
}

void UI::resetColor() {
    std::cout << "\033[0m";
}

void UI::render(const Map& map, const Player& player) {
    clear();
    renderMap(map, player);
    renderMessages();
    renderStats(player);
    refresh();
}

void UI::renderMap(const Map& map, const Player& player) {
    for (int y = 0; y < map.getHeight(); ++y) {
        setCursor(0, y);
        for (int x = 0; x < map.getWidth(); ++x) {
            Position pos = {x, y};
            const Tile& tile = map.getTile(pos);
            
            if (pos == player.getPosition()) {
                setColor(14);
                std::cout << '@';
                continue;
            }
            
            bool hasEnemy = false;
            for (const auto& enemy : map.getEnemies()) {
                if (enemy->isAlive() && enemy->getPosition() == pos && tile.visible) {
                    setColor(Utils::getColorCode(enemy->getSymbol()));
                    std::cout << enemy->getSymbol();
                    hasEnemy = true;
                    break;
                }
            }
            if (hasEnemy) continue;
            
            bool hasItem = false;
            for (const auto& item : map.getItems()) {
                if (!item->isPickedUp() && item->getPosition() == pos && tile.visible) {
                    setColor(Utils::getColorCode(item->getSymbol()));
                    std::cout << item->getSymbol();
                    hasItem = true;
                    break;
                }
            }
            if (hasItem) continue;
            
            if (tile.visible) {
                setColor(getTileColor(tile.type, true, true));
                std::cout << getTileChar(tile.type);
            } else if (tile.explored) {
                setColor(8);
                std::cout << getTileChar(tile.type);
            } else {
                std::cout << ' ';
            }
        }
    }
    resetColor();
}

void UI::renderStats(const Player& player) {
    int panelX = MAP_WIDTH + 2;
    int panelY = MAX_MESSAGES + 4;  // 消息面板下方
    int panelWidth = MSG_PANEL_WIDTH;
    
    // 绘制状态面板边框
    setColor(8);
    setCursor(panelX, panelY);
    std::cout << "+";
    for (int i = 0; i < panelWidth - 2; ++i) std::cout << "-";
    std::cout << "+";
    
    setCursor(panelX, panelY + 1);
    std::cout << "|";
    setColor(14);
    std::cout << "                 [ ";
    setColor(15);
    std::cout << "玩家状态";
    setColor(14);
    std::cout << " ]                 ";
    setColor(8);
    std::cout << "|";
    
    setCursor(panelX, panelY + 2);
    std::cout << "+";
    for (int i = 0; i < panelWidth - 2; ++i) std::cout << "-";
    std::cout << "+";
    
    // 第一行：生命、金币
    setCursor(panelX, panelY + 3);
    setColor(8);
    std::cout << "| ";
    setColor(12);
    std::cout << "生命:" << player.getStats().hp << "/" << player.getStats().maxHp;
    resetColor();
    std::cout << "  ";
    setColor(14);
    std::cout << "金币:" << player.getGold();
    resetColor();
    // 填充空白
    setCursor(panelX + panelWidth - 1, panelY + 3);
    setColor(8);
    std::cout << "|";
    
    // 第二行：等级、经验、层数
    setCursor(panelX, panelY + 4);
    setColor(8);
    std::cout << "| ";
    setColor(10);
    std::cout << "等级:" << player.getStats().level;
    resetColor();
    std::cout << "  ";
    setColor(11);
    std::cout << "经验:" << player.getStats().exp << "/" << player.getStats().expToNext;
    resetColor();
    std::cout << "  ";
    setColor(13);
    std::cout << "层数:" << player.getDungeonLevel();
    resetColor();
    setCursor(panelX + panelWidth - 1, panelY + 4);
    setColor(8);
    std::cout << "|";
    
    // 第三行：攻击、防御
    setCursor(panelX, panelY + 5);
    setColor(8);
    std::cout << "| ";
    setColor(9);
    std::cout << "攻击:" << player.getAttackPower();
    resetColor();
    std::cout << "  ";
    setColor(3);
    std::cout << "防御:" << player.calculateDefense();
    resetColor();
    setCursor(panelX + panelWidth - 1, panelY + 5);
    setColor(8);
    std::cout << "|";
    
    // 第四行：武器
    setCursor(panelX, panelY + 6);
    setColor(8);
    std::cout << "| ";
    setColor(12);
    std::cout << "武器:";
    resetColor();
    if (player.getEquippedWeapon()) {
        std::cout << player.getEquippedWeapon()->getName();
    } else {
        setColor(8);
        std::cout << "无";
        resetColor();
    }
    setCursor(panelX + panelWidth - 1, panelY + 6);
    setColor(8);
    std::cout << "|";
    
    // 第五行：护甲
    setCursor(panelX, panelY + 7);
    setColor(8);
    std::cout << "| ";
    setColor(11);
    std::cout << "护甲:";
    resetColor();
    if (player.getEquippedArmor()) {
        std::cout << player.getEquippedArmor()->getName();
    } else {
        setColor(8);
        std::cout << "无";
        resetColor();
    }
    setCursor(panelX + panelWidth - 1, panelY + 7);
    setColor(8);
    std::cout << "|";
    
    // 底部边框
    setCursor(panelX, panelY + 8);
    std::cout << "+";
    for (int i = 0; i < panelWidth - 2; ++i) std::cout << "-";
    std::cout << "+";
    
    resetColor();
}

void UI::renderMessages() {
    int panelX = MAP_WIDTH + 2;
    int panelY = 0;
    int contentWidth = MSG_PANEL_WIDTH - 4;
    
    // 绘制消息面板边框
    setColor(8);
    setCursor(panelX, panelY);
    std::cout << "+";
    for (int i = 0; i < MSG_PANEL_WIDTH - 2; ++i) std::cout << "-";
    std::cout << "+";
    
    setCursor(panelX, panelY + 1);
    std::cout << "|";
    setColor(14);
    std::cout << "                 [ ";
    setColor(15);
    std::cout << "消息记录";
    setColor(14);
    std::cout << " ]                 ";
    setColor(8);
    std::cout << "|";
    
    setCursor(panelX, panelY + 2);
    std::cout << "+";
    for (int i = 0; i < MSG_PANEL_WIDTH - 2; ++i) std::cout << "-";
    std::cout << "+";
    
    // 绘制消息内容
    int msgY = panelY + 3;
    int lineCount = 0;
    
    for (const auto& msg : messages) {
        if (lineCount >= MAX_MESSAGES) break;
        
        setCursor(panelX, msgY + lineCount);
        setColor(8);
        std::cout << "| ";
        
        setColor(msg.color);
        std::string text = msg.text;
        
        // 直接输出，不截断（面板已经足够宽）
        std::cout << text;
        
        // 填充空白到面板边缘
        // 计算显示宽度（中文字符占2个显示宽度）
        size_t displayWidth = 0;
        for (size_t i = 0; i < text.length(); ) {
            unsigned char c = text[i];
            if ((c & 0x80) == 0) {
                displayWidth += 1;
                i += 1;
            } else if ((c & 0xE0) == 0xC0) {
                displayWidth += 2;
                i += 2;
            } else if ((c & 0xF0) == 0xE0) {
                displayWidth += 2;
                i += 3;
            } else if ((c & 0xF8) == 0xF0) {
                displayWidth += 2;
                i += 4;
            } else {
                displayWidth += 1;
                i += 1;
            }
        }
        
        int padding = contentWidth - static_cast<int>(displayWidth);
        if (padding > 0) {
            for (int i = 0; i < padding; ++i) std::cout << " ";
        }
        
        setColor(8);
        std::cout << " |";
        
        ++lineCount;
    }
    
    // 填充空行
    while (lineCount < MAX_MESSAGES) {
        setCursor(panelX, msgY + lineCount);
        setColor(8);
        std::cout << "|";
        for (int i = 0; i < MSG_PANEL_WIDTH - 2; ++i) std::cout << " ";
        std::cout << "|";
        ++lineCount;
    }
    
    // 底部边框
    setCursor(panelX, msgY + MAX_MESSAGES);
    std::cout << "+";
    for (int i = 0; i < MSG_PANEL_WIDTH - 2; ++i) std::cout << "-";
    std::cout << "+";
    
    resetColor();
}

void UI::renderInventory(const Player& player, int page, bool dropMode) {
    clear();
    
    const auto& inventory = player.getInventory();
    int totalItems = static_cast<int>(inventory.size());
    int itemsPerPage = 10;
    int totalPages = (totalItems + itemsPerPage - 1) / itemsPerPage;
    if (totalPages == 0) totalPages = 1;
    if (page >= totalPages) page = totalPages - 1;
    if (page < 0) page = 0;
    
    setColor(14);
    std::stringstream title;
    title << "=== [ 背包 " << (page + 1) << "/" << totalPages << " ] ===";
    printCentered(1, title.str());
    resetColor();
    
    // 丢弃模式提示
    if (dropMode) {
        setCursor(5, 2);
        setColor(12);
        std::cout << "【丢弃模式】按1-0选择要丢弃的物品，其他键取消";
        resetColor();
    }
    
    if (inventory.empty()) {
        setColor(8);
        printCentered(5, "空");
        resetColor();
    } else {
        int y = 3;
        int startIndex = page * itemsPerPage;
        int endIndex = std::min(startIndex + itemsPerPage, totalItems);
        
        for (int i = startIndex; i < endIndex; ++i) {
            const auto& item = inventory[i];
            setCursor(5, y);
            
            bool equipped = (item.get() == player.getEquippedWeapon() ||
                           item.get() == player.getEquippedArmor());
            
            if (equipped) {
                setColor(14);
                std::cout << "[E] ";
            } else {
                std::cout << "    ";
            }
            
            setColor(Utils::getColorCode(item->getSymbol()));
            // 用数字 1-9, 0 代替字母
            int displayIndex = i - startIndex;
            char numKey = (displayIndex < 9) ? ('1' + displayIndex) : '0';
            std::cout << numKey << ") ";
            std::cout << item->getSymbol() << " ";
            resetColor();
            std::cout << item->getDescription();
            
            ++y;
        }
    }
    
    setCursor(0, 18);
    setColor(8);
    if (totalPages > 1) {
        std::cout << "[</>] 翻页  ";
    }
    std::cout << "共" << totalItems << "件物品";
    
    setCursor(0, 20);
    setColor(11);
    std::cout << "[1-0] 使用/装备 | [x] 丢弃 | [</> 翻页] | [ESC/i] 关闭";
    resetColor();
    
    refresh();
}

void UI::renderHelp() {
    clear();
    
    setColor(14);
    printCentered(1, "=== [ 帮助 ] ===");
    resetColor();
    
    int y = 3;
    setColor(11);
    setCursor(5, y++); std::cout << "移动:";
    resetColor();
    setCursor(7, y++); std::cout << "W/上    - 向上";
    setCursor(7, y++); std::cout << "S/下    - 向下";
    setCursor(7, y++); std::cout << "A/左    - 向左";
    setCursor(7, y++); std::cout << "D/右    - 向右";
    y++;
    setColor(11);
    setCursor(5, y++); std::cout << "操作:";
    resetColor();
    setCursor(7, y++); std::cout << "G       - 拾取";
    setCursor(7, y++); std::cout << "I       - 背包";
    setCursor(7, y++); std::cout << ".       - 休息";
    setCursor(7, y++); std::cout << ">       - 下楼";
    y++;
    setColor(11);
    setCursor(5, y++); std::cout << "其他:";
    resetColor();
    setCursor(7, y++); std::cout << "?       - 帮助";
    setCursor(7, y++); std::cout << "Q       - 退出";
    
    setCursor(0, 20);
    setColor(8);
    std::cout << "按任意键继续...";
    resetColor();
    
    refresh();
}

void UI::renderGameOver(const Player& player, bool victory) {
    clear();
    
    if (victory) {
        setColor(14);
        printCentered(5, "*** 胜利 ***");
        resetColor();
        printCentered(7, "恭喜通关地下城!");
    } else {
        setColor(12);
        printCentered(5, "*** 游戏结束 ***");
        resetColor();
        printCentered(7, "你死了...");
    }
    
    setColor(11);
    printCentered(10, "最终数据:");
    resetColor();
    
    std::stringstream ss;
    ss << "等级: " << player.getStats().level;
    printCentered(12, ss.str());
    
    ss.str("");
    ss << "金币: " << player.getGold();
    printCentered(13, ss.str());
    
    ss.str("");
    ss << "层数: " << player.getDungeonLevel();
    printCentered(14, ss.str());
    
    setColor(8);
    printCentered(18, "按任意键退出...");
    resetColor();
    
    refresh();
}

void UI::renderTitle() {
    clear();
    
    setColor(14);
    printCentered(3, R"(  ____                        _ _ _        )");
    printCentered(4, R"( |  _ \ ___   __ _ _   _  ___| (_) | _____ )");
    printCentered(5, R"( | |_) / _ \ / _` | | | |/ _ \ | | |/ / _ \)");
    printCentered(6, R"( |  _ < (_) | (_| | |_| |  __/ | |   <  __/)");
    printCentered(7, R"( |_| \_\___/ \__, |\__,_|\___|_|_|_|\_\___|)");
    printCentered(8, R"(             |___/                         )");
    resetColor();
    
    setColor(8);
    printCentered(11, "经典地下城探索游戏");
    resetColor();
    
    setColor(10);
    printCentered(14, "[N] 新游戏");
    printCentered(15, "[H] 帮助");
    printCentered(16, "[Q] 退出");
    resetColor();
    
    setColor(8);
    printCentered(20, "WASD / 方向键移动");
    resetColor();
    
    refresh();
}

void UI::addMessage(const std::string& text, int color) {
    messages.push_front({text, color});
    while (messages.size() > MAX_MESSAGES) {
        messages.pop_back();
    }
}

void UI::clearMessages() {
    messages.clear();
}

char UI::getTileChar(TileType type) const {
    switch (type) {
        case TileType::Floor:  return '.';
        case TileType::Wall:   return '#';
        case TileType::Door:   return '+';
        case TileType::Stairs: return '>';
        case TileType::Water:  return '~';
        default:               return '?';
    }
}

int UI::getTileColor(TileType type, bool visible, bool explored) const {
    if (!visible && !explored) return 0;
    if (!visible) return 8;
    
    switch (type) {
        case TileType::Floor:  return 7;
        case TileType::Wall:   return 8;
        case TileType::Door:   return 6;
        case TileType::Stairs: return 15;
        case TileType::Water:  return 9;
        default:               return 7;
    }
}

void UI::drawBox(int x, int y, int width, int height) {
    setCursor(x, y);
    std::cout << '+';
    for (int i = 0; i < width - 2; ++i) std::cout << '-';
    std::cout << '+';
    
    for (int i = 1; i < height - 1; ++i) {
        setCursor(x, y + i);
        std::cout << '|';
        setCursor(x + width - 1, y + i);
        std::cout << '|';
    }
    
    setCursor(x, y + height - 1);
    std::cout << '+';
    for (int i = 0; i < width - 2; ++i) std::cout << '-';
    std::cout << '+';
}

void UI::printAt(int x, int y, const std::string& text) {
    setCursor(x, y);
    std::cout << text;
}

void UI::printCentered(int y, const std::string& text) {
    int x = (termWidth - static_cast<int>(text.length())) / 2;
    if (x < 0) x = 0;
    setCursor(x, y);
    std::cout << text;
}

} // namespace Roguelike
