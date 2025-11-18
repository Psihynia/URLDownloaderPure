#pragma once

#include <string>
#include <vector>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <netdb.h>
#endif

class Socket {
public:
    Socket();
    ~Socket();
    
    bool connect(const std::string& host, const std::string& port);
    bool send(const std::string& data);
    bool receive(std::vector<char>& buffer, size_t timeoutMs = 5000);
    void close();
    
private:
#ifdef _WIN32
    SOCKET socketfd;
    WSADATA wsaData;
#else
    int socketfd;
#endif
    bool initialized;
};