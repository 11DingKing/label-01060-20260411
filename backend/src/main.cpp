#include "Game.h"
#include "Logger.h"
#include <iostream>
#include <exception>

int main() {
    try {
        // 初始化日志系统
        Roguelike::Logger::getInstance().init("roguelike.log");
        LOG_INFO("Game starting...");
        
        Roguelike::Game game;
        game.run();
        
        LOG_INFO("Game ended normally");
        Roguelike::Logger::getInstance().shutdown();
    } catch (const std::exception& e) {
        LOG_ERROR(std::string("Fatal error: ") + e.what());
        Roguelike::Logger::getInstance().shutdown();
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
