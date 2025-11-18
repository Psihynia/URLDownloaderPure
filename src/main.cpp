#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include "Logger/Logger.h"
#include "FileManager/FileManager.h"
#include "ThreadPool/ThreadPool.h"
#include "HTTPClient/HTTPClient.h"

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
    
    // Тестируем FileManager
    Logger::log("Testing FileManager...");
    
    if (FileManager::createDirectory(outputDir)) {
        Logger::log("Directory created successfully: " + outputDir);
        
        // Тест безопасного имени файла
        std::string safeName = FileManager::generateSafeFilename("file<with>invalid*chars?.txt");
        Logger::log("Safe filename generated: " + safeName);
        
        // Тест уникального имени
        std::string uniqueName = FileManager::getUniqueFilename(outputDir, "test_file.txt");
        Logger::log("Unique filename: " + uniqueName);
        
        // Тест записи файла
        std::vector<char> testData = {'T', 'e', 's', 't', ' ', 'd', 'a', 't', 'a'};
        if (FileManager::writeFile(uniqueName, testData)) {
            Logger::log("Test file written successfully: " + uniqueName);
        } else {
            Logger::error("Failed to write test file");
        }
    } else {
        Logger::error("Failed to create directory: " + outputDir);
    }
    
    // Тестируем ThreadPool
    Logger::log("Testing ThreadPool...");
    
    try {
        ThreadPool pool(2);
        std::vector<std::future<int>> results;
        
        for (int i = 0; i < 5; ++i) {
            results.emplace_back(
                pool.enqueue([i] {
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    return i * i;
                })
            );
        }
        
        pool.waitAll();
        
        Logger::log("ThreadPool test completed");
        for (size_t i = 0; i < results.size(); ++i) {
            Logger::log("Task " + std::to_string(i) + " result: " + std::to_string(results[i].get()));
        }
    } catch (const std::exception& e) {
        Logger::error("ThreadPool test failed: " + std::string(e.what()));
    }
    
    // Тестируем HTTPClient
    Logger::log("Testing HTTPClient...");
    
    try {
        HTTPClient httpClient;
        HTTPResponse response = httpClient.download("http://httpbin.org/json", 10000);
        
        Logger::log("HTTP Response: " + std::to_string(response.statusCode) + " " + response.statusMessage);
        Logger::log("Content-Length: " + std::to_string(response.body.size()));
        
        if (response.statusCode == 200 && !response.body.empty()) {
            std::string filename = FileManager::getUniqueFilename(outputDir, "http_test.json");
            if (FileManager::writeFile(filename, response.body)) {
                Logger::log("HTTP test file saved: " + filename);
            } else {
                Logger::error("Failed to save HTTP test file");
            }
        } else {
            Logger::error("HTTP request failed with status: " + std::to_string(response.statusCode));
        }
    } catch (const std::exception& e) {
        Logger::error("HTTPClient test failed: " + std::string(e.what()));
    }
    
    Logger::log("Program finished successfully");
    return 0;
}