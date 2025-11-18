#include "URLParser.h"
#include <regex>
#include <stdexcept>

ParsedURL URLParser::parse(const std::string& url) {
    ParsedURL result;
    
    // Регулярное выражение для парсинга URL
    std::regex url_regex(
        R"((https?)://([^:/]+)(?::(\d+))?(/[^?#]*)?(\?[^#]*)?)",
        std::regex::icase
    );
    
    std::smatch matches;
    if (std::regex_match(url, matches, url_regex)) {
        result.protocol = matches[1].str();
        std::transform(result.protocol.begin(), result.protocol.end(), 
                      result.protocol.begin(), ::tolower);
        
        result.host = matches[2].str();
        result.port = matches[3].str();
        
        if (result.port.empty()) {
            result.port = getDefaultPort(result.protocol);
        }
        
        result.path = matches[4].str();
        if (result.path.empty()) {
            result.path = "/";
        }
        
        result.query = matches[5].str();
    } else {
        throw std::invalid_argument("Invalid URL format: " + url);
    }
    
    return result;
}

bool URLParser::isValidURL(const std::string& url) {
    try {
        parse(url);
        return true;
    } catch (...) {
        return false;
    }
}

std::string URLParser::getDefaultPort(const std::string& protocol) {
    if (protocol == "https") return "443";
    return "80"; // http
}