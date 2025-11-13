#include "KSocket.h"
#include <iostream>
#include <cstring>

KSocket::KSocket() : m_socket(INVALID_SOCKET_VALUE), m_initialized(false) {
#ifdef _WIN32
    if (!initialize()) {
        throw std::runtime_error("Failed to initialize Winsock");
    }
#endif
    m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_socket == INVALID_SOCKET_VALUE) {
        throw std::runtime_error("Failed to create socket");
    }
}

KSocket::KSocket(SocketType socket) : m_socket(socket), m_initialized(false) {}

KSocket::~KSocket() {
    close();
}

bool KSocket::bind(uint16_t port) {
    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (::bind(m_socket, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR_VALUE) {
        return false;
    }
    return true;
}

bool KSocket::listen(int backlog) {
    if (::listen(m_socket, backlog) == SOCKET_ERROR_VALUE) {
        return false;
    }
    return true;
}

KSocket KSocket::accept() {
    sockaddr_in clientAddr;
    socklen_t addrLen = sizeof(clientAddr);
    SocketType clientSocket = ::accept(m_socket, (sockaddr*)&clientAddr, &addrLen);
    return KSocket(clientSocket);
}

bool KSocket::connect(const std::string& ip, uint16_t port) {
    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
        return false;
    }

    if (::connect(m_socket, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR_VALUE) {
        return false;
    }
    return true;
}

bool KSocket::send(const void* data, size_t length) {
    const char* buffer = static_cast<const char*>(data);
    size_t totalSent = 0;

    while (totalSent < length) {
        int sent = ::send(m_socket, buffer + totalSent, length - totalSent, 0);
        if (sent <= 0) {
            return false;
        }
        totalSent += sent;
    }
    return true;
}

bool KSocket::receive(void* buffer, size_t length) {
    char* buf = static_cast<char*>(buffer);
    size_t totalReceived = 0;

    while (totalReceived < length) {
        int received = recv(m_socket, buf + totalReceived, length - totalReceived, 0);
        if (received <= 0) {
            return false;
        }
        totalReceived += received;
    }
    return true;
}

void KSocket::close() {
    if (m_socket != INVALID_SOCKET_VALUE) {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET_VALUE;
    }
}

bool KSocket::isValid() const {
    return m_socket != INVALID_SOCKET_VALUE;
}

std::string KSocket::getPeerAddress() const {
    sockaddr_in addr;
    socklen_t len = sizeof(addr);
    if (getpeername(m_socket, (sockaddr*)&addr, &len) == 0) {
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &addr.sin_addr, ip, INET_ADDRSTRLEN);
        return std::string(ip);
    }
    return "unknown";
}

bool KSocket::initialize() {
#ifdef _WIN32
    WSADATA wsaData;
    return WSAStartup(MAKEWORD(2, 2), &wsaData) == 0;
#else
    return true;
#endif
}

void KSocket::cleanup() {
#ifdef _WIN32
    WSACleanup();
#endif
}