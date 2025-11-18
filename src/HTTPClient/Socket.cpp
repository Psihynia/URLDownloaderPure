#include "Socket.h"
#include <iostream>
#include <stdexcept>
#include <vector>

#ifdef _WIN32
    #define close_socket(s) closesocket(s)
    #define socketerrno WSAGetLastError()
#else
    #define close_socket(s) close(s)
#endif

Socket::Socket() : initialized(false) {
#ifdef _WIN32
    socketfd = INVALID_SOCKET;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        throw std::runtime_error("WSAStartup failed");
    }
#endif
    initialized = true;
}

Socket::~Socket() {
    close();
#ifdef _WIN32
    if (initialized) {
        WSACleanup();
    }
#endif
}

bool Socket::connect(const std::string& host, const std::string& port) {
#ifdef _WIN32
    socketfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (socketfd == INVALID_SOCKET) {
        return false;
    }
#else
    socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketfd < 0) {
        return false;
    }
#endif

    struct addrinfo hints = {}, *result;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    if (getaddrinfo(host.c_str(), port.c_str(), &hints, &result) != 0) {
        close();
        return false;
    }

    bool connected = false;
    for (struct addrinfo* ptr = result; ptr != nullptr; ptr = ptr->ai_next) {
#ifdef _WIN32
        if (::connect(socketfd, ptr->ai_addr, (int)ptr->ai_addrlen) == 0) {
#else
        if (::connect(socketfd, ptr->ai_addr, ptr->ai_addrlen) == 0) {
#endif
            connected = true;
            break;
        }
    }

    freeaddrinfo(result);
    
    if (!connected) {
        close();
        return false;
    }

    return true;
}

bool Socket::send(const std::string& data) {
    if (data.empty()) return true;

#ifdef _WIN32
    int result = ::send(socketfd, data.c_str(), (int)data.length(), 0);
#else
    int result = ::send(socketfd, data.c_str(), data.length(), 0);
#endif

    return result > 0;
}

bool Socket::receive(std::vector<char>& buffer, size_t timeoutMs) {
    buffer.clear();
    std::vector<char> tempBuffer(4096);
    bool dataReceived = false;
    
    // Получаем данные пока они есть
    while (true) {
#ifdef _WIN32
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(socketfd, &readfds);
        
        timeval timeout;
        timeout.tv_sec = timeoutMs / 1000;
        timeout.tv_usec = (timeoutMs % 1000) * 1000;
        
        int result = select(0, &readfds, nullptr, nullptr, &timeout);
        if (result <= 0) {
            break; // Таймаут или ошибка
        }
#else
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(socketfd, &readfds);
        
        timeval timeout;
        timeout.tv_sec = timeoutMs / 1000;
        timeout.tv_usec = (timeoutMs % 1000) * 1000;
        
        int result = select(socketfd + 1, &readfds, nullptr, nullptr, &timeout);
        if (result <= 0) {
            break;
        }
#endif

#ifdef _WIN32
        int bytesReceived = recv(socketfd, tempBuffer.data(), (int)tempBuffer.size(), 0);
#else
        int bytesReceived = recv(socketfd, tempBuffer.data(), tempBuffer.size(), 0);
#endif

        if (bytesReceived > 0) {
            buffer.insert(buffer.end(), tempBuffer.begin(), tempBuffer.begin() + bytesReceived);
            dataReceived = true;
            
            // Уменьшаем таймаут для следующих чтений
            timeoutMs = 1000;
        } else if (bytesReceived == 0) {
            // Соединение закрыто
            break;
        } else {
            // Ошибка
            break;
        }
    }
    
    return dataReceived;
}

void Socket::close() {
    if (socketfd != INVALID_SOCKET) {
        close_socket(socketfd);
#ifdef _WIN32
        socketfd = INVALID_SOCKET;
#else
        socketfd = -1;
#endif
    }
}