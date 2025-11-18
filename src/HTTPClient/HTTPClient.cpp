#include "HTTPClient.h"
#include <sstream>
#include <algorithm>
#include <regex>

HTTPClient::HTTPClient() = default;

HTTPClient::~HTTPClient() = default;

HTTPResponse HTTPClient::download(const std::string& url, size_t timeoutMs) {
    if (!URLParser::isValidURL(url)) {
        throw std::invalid_argument("Invalid URL: " + url);
    }
    
    ParsedURL parsedUrl = URLParser::parse(url);
    return executeRequest(parsedUrl, timeoutMs);
}

HTTPResponse HTTPClient::executeRequest(const ParsedURL& parsedUrl, size_t timeoutMs) {
    Socket socket;
    
    if (!socket.connect(parsedUrl.host, parsedUrl.port)) {
        throw std::runtime_error("Failed to connect to " + parsedUrl.host + ":" + parsedUrl.port);
    }
    
    std::string request = buildHTTPRequest(parsedUrl);
    if (!socket.send(request)) {
        throw std::runtime_error("Failed to send HTTP request");
    }
    
    std::vector<char> responseData;
    if (!socket.receive(response