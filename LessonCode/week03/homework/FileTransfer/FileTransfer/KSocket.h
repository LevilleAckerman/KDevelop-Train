#pragma once

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET SocketType;
#define INVALID_SOCKET_VALUE INVALID_SOCKET
#define SOCKET_ERROR_VALUE SOCKET_ERROR
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
typedef int SocketType;
#define INVALID_SOCKET_VALUE -1
#define SOCKET_ERROR_VALUE -1
#define closesocket close
#endif

#include <string>
#include <stdexcept>

class KSocket {
public:
    KSocket();
    ~KSocket();

    // 服务器端方法
    bool bind(uint16_t port);
    bool listen(int backlog = 10);
    KSocket accept();

    // 客户端方法
    bool connect(const std::string& ip, uint16_t port);

    // 数据传输
    bool send(const void* data, size_t length);
    bool receive(void* buffer, size_t length);

    // 工具方法
    void close();
    bool isValid() const;
    std::string getPeerAddress() const;

    static bool initialize();
    static void cleanup();

private:
    SocketType m_socket;
    bool m_initialized;

    KSocket(SocketType socket); // 用于accept创建的socket
};
