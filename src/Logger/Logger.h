#pragma once

#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>

class Logger {
public:
    static void log(const std::string& message);
    static void error(const std::string& message);
    
private:
    static std::string getCurrentTime();
};