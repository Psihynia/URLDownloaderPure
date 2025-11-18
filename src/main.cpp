#include <iostream>
#include <string>
#include "Logger/Logger.h"

void printUsage() {
    std::cout << "Usage: URLDownloaderPure <urls_file> <output_directory> <thread_count>" << std::endl;
    std::cout << "Parameters:" << std::endl;
    std::cout << "  urls_file        - File containing list of URLs" << std::endl;
    std::cout << "  output_directory - Directory to save downloaded files" << std::endl;
    std::cout << "  thread_count     - Number of concurrent downloads (1-999)" << std::endl;
}

int main(int argc, char* argv[]) {
    Logger::log("Program started");
    
    // Проверяем количество аргументов
    if (argc != 4) {
        Logger::error("Invalid number of arguments. Expected 3, got " + std::to_string(argc - 1));
        printUsage();
        return 1;
    }
    
    // Парсим аргументы
    std::string urlsFile = argv[1];
    std::string outputDir = argv[2];
    std::string threadCountStr = argv[3];
    
    // Логируем параметры
    Logger::log("Input parameters:");
    Logger::log("  URLs file: " + urlsFile);
    Logger::log("  Output directory: " + outputDir);
    Logger::log("  Thread count: " + threadCountStr);
    
    // TODO: Реализовать загрузку файлов
    
    Logger::log("Program finished successfully");
    return 0;
}