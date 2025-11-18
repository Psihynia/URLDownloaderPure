#include "Logger.h"

void Logger::log(const std::string& message) {
    std::cout << "[" << getCurrentTime() << "] " << message << std::endl;
}

void Logger::error(const std::string& message) {
    std::cerr << "[" << getCurrentTime() << "] ERROR: " << message << std::endl;
}

std::string Logger::getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    ss << "." << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}