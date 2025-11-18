#pragma once

#include <string>

struct ParsedURL {
    std::string protocol;
    std::string host;
    std::string port;
    std::string path;
    std::string query;
};

class URLParser {
public:
    static ParsedURL parse(const std::string& url);
    static bool isValidURL(const std::string& url);
    
private:
    static std::string getDefaultPort(const std::string& protocol);
};