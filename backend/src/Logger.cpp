#include "Logger.h"
#include <iostream>

namespace Roguelike {

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::~Logger() {
    shutdown();
}

void Logger::init(const std::string& filename) {
    std::lock_guard<std::mutex> lock(logMutex);
    
    if (initialized) {
        return;
    }
    
    logFile.open(filename, std::ios::out | std::ios::app);
    if (logFile.is_open()) {
        initialized = true;
        logFile << "\n========================================\n";
        logFile << "Log session started at " << getTimestamp() << "\n";
        logFile << "========================================\n";
        logFile.flush();
    }
}

void Logger::shutdown() {
    std::lock_guard<std::mutex> lock(logMutex);
    
    if (initialized && logFile.is_open()) {
        logFile << "Log session ended at " << getTimestamp() << "\n";
        logFile << "========================================\n";
        logFile.close();
        initialized = false;
    }
}

void Logger::debug(const std::string& message) {
    log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level < minLevel) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(logMutex);
    
    if (!initialized || !logFile.is_open()) {
        return;
    }
    
    logFile << "[" << getTimestamp() << "] "
            << "[" << getLevelString(level) << "] "
            << message << "\n";
    logFile.flush();
}

std::string Logger::getLevelString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO ";
        case LogLevel::WARNING: return "WARN ";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKN ";
    }
}

std::string Logger::getTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    ss << "." << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}

} // namespace Roguelike
