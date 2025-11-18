#pragma once

#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include <map>
#include "URLParser.h"
#include "Socket.h"

struct HTTPResponse {
    int statusCode;
    std::string statusMessage;
    std::map<std::string, std::string> headers;
    std::vector<char> body;
    std::string contentDisposition;
};

class HTTPClient {
public:
    HTTPClient();
    ~HTTPClient();
    
    HTTPResponse download(const std::string& url, size_t timeoutMs = 10000);
    static std::string extractFilenameFromURL(const std::string& url);
    
private:
    HTTPResponse executeRequest(const ParsedURL& parsedUrl, size_t timeoutMs);
    std::string buildHTTPRequest(const ParsedURL& parsedUrl);
    HTTPResponse parseHTTPResponse(const std::vector<char>& responseData);
    std::string extractFilenameFromHeaders(const std::map<std::string, std::string>& headers);
};