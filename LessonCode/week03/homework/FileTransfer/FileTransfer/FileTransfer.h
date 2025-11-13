#pragma once
#include "KSocket.h"
#include "FileUtil.h"
#include "Protocol.h"
#include "ProgressBar.h"
#include <string>
#include <vector>

class FileTransfer {
public:
    // 服务器模式
    bool startServer(uint16_t port, const std::string& receiveDir);

    // 客户端模式
    bool startClient(const std::string& serverIP, uint16_t port,
        const std::vector<std::string>& filePaths);

private:
    // 服务器端处理
    void handleClient(KSocket clientSocket, const std::string& receiveDir);
    bool receiveFile(KSocket& socket, const std::string& baseDir);
    bool receiveDirectory(KSocket& socket, const std::string& baseDir);

    // 客户端发送
    bool sendFile(KSocket& socket, const std::string& filePath);
    bool sendDirectory(KSocket& socket, const std::string& dirPath);

    // 工具方法
    bool isDirectory(const std::string& path);
};