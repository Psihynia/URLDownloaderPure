#pragma once

#include <string>
#include <filesystem>
#include <fstream>
#include <vector>

class FileManager {
public:
    static bool createDirectory(const std::string& path);
    static std::string generateSafeFilename(const std::string& originalName);
    static std::string getUniqueFilename(const std::string& directory, const std::string& filename);
    static bool writeFile(const std::string& filepath, const std::vector<char>& data);
    
private:
    static std::string sanitizeFilename(const std::string& filename);
};