#include "FileManager.h"
#include <regex>

bool FileManager::createDirectory(const std::string& path) {
    try {
        std::filesystem::create_directories(path);
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

std::string FileManager::sanitizeFilename(const std::string& filename) {
    // Заменяем недопустимые символы на _
    std::string sanitized = filename;
    std::regex invalid_chars("[<>:\"/\\|?*]");
    sanitized = std::regex_replace(sanitized, invalid_chars, "_");
    
    // Удаляем начальные и конечные пробелы и точки
    sanitized = std::regex_replace(sanitized, std::regex("^[\\s.]+|[\\s.]+$"), "");
    
    return sanitized.empty() ? "downloaded_file" : sanitized;
}

std::string FileManager::generateSafeFilename(const std::string& originalName) {
    return sanitizeFilename(originalName);
}

std::string FileManager::getUniqueFilename(const std::string& directory, const std::string& filename) {
    std::filesystem::path basePath = std::filesystem::path(directory) / filename;
    std::string baseName = basePath.stem().string();
    std::string extension = basePath.extension().string();
    
    std::string finalPath = basePath.string();
    int counter = 1;
    
    while (std::filesystem::exists(finalPath)) {
        finalPath = (std::filesystem::path(directory) / (baseName + "(" + std::to_string(counter) + ")" + extension)).string();
        counter++;
    }
    
    return finalPath;
}

bool FileManager::writeFile(const std::string& filepath, const std::vector<char>& data) {
    try {
        std::ofstream file(filepath, std::ios::binary);
        if (!file.is_open()) {
            return false;
        }
        file.write(data.data(), data.size());
        return file.good();
    } catch (const std::exception& e) {
        return false;
    }
}