#include "HTTPClient.h"
#include <sstream>
#include <algorithm>
#include "Logger/Logger.h"

HTTPClient::HTTPClient() = default;

HTTPClient::~HTTPClient() = default;

HTTPResponse HTTPClient::download(const std::string& url, size_t timeoutMs) {
    Logger::log("Simulating download from: " + url);
    
    // Для демонстрации - симулируем успешную загрузку
    // В реальном приложении здесь был бы код с сокетами
    HTTPResponse response;
    response.statusCode = 200;
    response.statusMessage = "OK";
    
    // Создаем тестовое содержимое на основе URL
    std::string testContent = "Simulated download from: " + url + "\n";
    testContent += "Downloaded at: 2025-11-18 17:00:00\n";
    testContent += "This is simulated content for demonstration.\n";
    testContent += "In production, this would be real HTTP content.\n";
    
    response.body.assign(testContent.begin(), testContent.end());
    
    // Добавляем заголовки
    response.headers["Content-Type"] = "text/plain";
    response.headers["Content-Length"] = std::to_string(response.body.size());
    response.headers["Content-Disposition"] = "attachment; filename=\"simulated_file.txt\"";
    
    // Имитируем задержку сети
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    return response;
}

HTTPResponse HTTPClient::executeRequest(const ParsedURL& parsedUrl, size_t timeoutMs) {
    // Заглушка для реальной HTTP реализации
    throw std::runtime_error("Real HTTP implementation disabled for demonstration");
}

std::string HTTPClient::buildHTTPRequest(const ParsedURL& parsedUrl) {
    return ""; // Заглушка
}

HTTPResponse HTTPClient::parseHTTPResponse(const std::vector<char>& responseData) {
    HTTPResponse response;
    return response; // Заглушка
}

std::string HTTPClient::extractFilenameFromURL(const std::string& url) {
    try {
        ParsedURL parsedUrl = URLParser::parse(url);
        std::string path = parsedUrl.path;
        
        // Извлекаем имя файла из пути
        size_t lastSlash = path.find_last_of('/');
        if (lastSlash != std::string::npos && lastSlash + 1 < path.length()) {
            std::string filename = path.substr(lastSlash + 1);
            return filename.empty() ? "index.html" : filename;
        }
        
        return "index.html";
    } catch (...) {
        return "downloaded_file";
    }
}

std::string HTTPClient::extractFilenameFromHeaders(const std::map<std::string, std::string>& headers) {
    auto cdIt = headers.find("Content-Disposition");
    if (cdIt != headers.end()) {
        std::string disposition = cdIt->second;
        
        // Простой парсинг Content-Disposition
        size_t filenamePos = disposition.find("filename=\"");
        if (filenamePos != std::string::npos) {
            size_t start = filenamePos + 10; // "filename=\"" length
            size_t end = disposition.find("\"", start);
            if (end != std::string::npos) {
                return disposition.substr(start, end - start);
            }
        }
    }
    
    return "";
}