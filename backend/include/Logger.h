#pragma once

#include <string>
#include <fstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace Roguelike {

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

class Logger {
public:
    static Logger& getInstance();
    
    void init(const std::string& filename = "roguelike.log");
    void shutdown();
    
    void setLevel(LogLevel level) { minLevel = level; }
    
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    
    void log(LogLevel level, const std::string& message);
    
private:
    Logger() = default;
    ~Logger();
    
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    std::string getLevelString(LogLevel level) const;
    std::string getTimestamp() const;
    
    std::ofstream logFile;
    std::mutex logMutex;
    LogLevel minLevel = LogLevel::DEBUG;
    bool initialized = false;
};

// 便捷宏定义
#define LOG_DEBUG(msg) Roguelike::Logger::getInstance().debug(msg)
#define LOG_INFO(msg) Roguelike::Logger::getInstance().info(msg)
#define LOG_WARNING(msg) Roguelike::Logger::getInstance().warning(msg)
#define LOG_ERROR(msg) Roguelike::Logger::getInstance().error(msg)

} // namespace Roguelike
