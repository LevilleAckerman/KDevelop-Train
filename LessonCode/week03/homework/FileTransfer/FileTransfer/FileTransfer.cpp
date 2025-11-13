#include "FileTransfer.h"
#include <iostream>
#include <fstream>
#include <thread>

bool FileTransfer::startServer(uint16_t port, const std::string& receiveDir) {
    KSocket serverSocket;

    if (!serverSocket.bind(port)) {
        std::cerr << "Failed to bind to port " << port << std::endl;
        return false;
    }

    if (!serverSocket.listen()) {
        std::cerr << "Failed to listen on port " << port << std::endl;
        return false;
    }

    std::cout << "Server started, listening on port " << port << std::endl;
    std::cout << "Receive directory: " << receiveDir << std::endl;

    // 创建接收目录
    if (!FileUtil::createDirectories(receiveDir)) {
        std::cerr << "Failed to create receive directory: " << receiveDir << std::endl;
        return false;
    }

    while (true) {
        try {
            KSocket clientSocket = serverSocket.accept();
            std::string clientAddr = clientSocket.getPeerAddress();
            std::cout << "Client connected: " << clientAddr << std::endl;

            // 为每个客户端创建新线程处理
            std::thread([this, clientSocket = std::move(clientSocket), receiveDir, clientAddr]() mutable {
                handleClient(std::move(clientSocket), receiveDir);
                std::cout << "Client disconnected: " << clientAddr << std::endl;
                }).detach();

        }
        catch (const std::exception& e) {
            std::cerr << "Error accepting client: " << e.what() << std::endl;
        }
    }

    return true;
}

bool FileTransfer::startClient(const std::string& serverIP, uint16_t port,
    const std::vector<std::string>& filePaths) {
    KSocket socket;

    if (!socket.connect(serverIP, port)) {
        std::cerr << "Failed to connect to server " << serverIP << ":" << port << std::endl;
        return false;
    }

    std::cout << "Connected to server " << serverIP << ":" << port << std::endl;

    for (const auto& path : filePaths) {
        if (isDirectory(path)) {
            if (!sendDirectory(socket, path)) {
                std::cerr << "Failed to send directory: " << path << std::endl;
                return false;
            }
        }
        else {
            if (!sendFile(socket, path)) {
                std::cerr << "Failed to send file: " << path << std::endl;
                return false;
            }
        }
    }

    // 发送结束标记
    FileTransferProtocol::FileHeader endHeader;
    endHeader.cmd = FileTransferProtocol::Command::END_TRANSFER;
    endHeader.fileSize = 0;
    endHeader.fileNameLength = 0;

    if (!socket.send(&endHeader, sizeof(endHeader))) {
        std::cerr << "Failed to send end marker" << std::endl;
        return false;
    }

    std::cout << "All files transferred successfully" << std::endl;
    return true;
}

void FileTransfer::handleClient(KSocket clientSocket, const std::string& baseDir) {
    while (true) {
        FileTransferProtocol::FileHeader header;
        if (!clientSocket.receive(&header, sizeof(header))) {
            break;
        }

        switch (header.cmd) {
        case FileTransferProtocol::Command::FILE_TRANSFER:
            if (!receiveFile(clientSocket, baseDir)) {
                return;
            }
            break;

        case FileTransferProtocol::Command::DIRECTORY_TRANSFER:
            if (!receiveDirectory(clientSocket, baseDir)) {
                return;
            }
            break;

        case FileTransferProtocol::Command::END_TRANSFER:
            return;

        default:
            std::cerr << "Unknown command received" << std::endl;
            return;
        }
    }
}

bool FileTransfer::receiveFile(KSocket& socket, const std::string& baseDir) {
    FileTransferProtocol::FileHeader header;
    if (!socket.receive(&header, sizeof(header))) {
        return false;
    }

    // 读取文件名
    std::vector<char> fileNameBuffer(header.fileNameLength + 1);
    if (!socket.receive(fileNameBuffer.data(), header.fileNameLength)) {
        return false;
    }
    fileNameBuffer[header.fileNameLength] = '\0';
    std::string fileName = FileUtil::convertPath(std::string(fileNameBuffer.data()));

    // 构建完整保存路径
    std::string savePath = baseDir + FileUtil::getPathSeparator() + fileName;
    std::string dirPath = std::filesystem::path(savePath).parent_path().string();

    // 创建目录
    if (!FileUtil::createDirectories(dirPath)) {
        std::cerr << "Failed to create directory: " << dirPath << std::endl;
        return false;
    }

    std::cout << "Receiving file: " << fileName << " (" << header.fileSize << " bytes)" << std::endl;

    // 创建文件
    std::ofstream file(savePath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to create file: " << savePath << std::endl;
        return false;
    }

    // 接收文件数据
    ProgressBar progressBar("Receiving " + fileName);
    uint64_t totalReceived = 0;
    char buffer[FileTransferProtocol::BUFFER_SIZE];

    while (totalReceived < header.fileSize) {
        uint64_t remaining = header.fileSize - totalReceived;
        uint32_t chunkSize = static_cast<uint32_t>(
            remaining > FileTransferProtocol::BUFFER_SIZE ?
            FileTransferProtocol::BUFFER_SIZE : remaining);

        if (!socket.receive(buffer, chunkSize)) {
            std::cerr << "Failed to receive file data" << std::endl;
            return false;
        }

        file.write(buffer, chunkSize);
        totalReceived += chunkSize;

        progressBar.update(totalReceived, header.fileSize);
    }

    progressBar.finish();
    std::cout << "File received: " << savePath << std::endl;

    return true;
}

bool FileTransfer::receiveDirectory(KSocket& socket, const std::string& baseDir) {
    FileTransferProtocol::DirectoryHeader header;
    if (!socket.receive(&header, sizeof(header))) {
        return false;
    }

    // 读取目录路径
    std::vector<char> pathBuffer(header.pathLength + 1);
    if (!socket.receive(pathBuffer.data(), header.pathLength)) {
        return false;
    }
    pathBuffer[header.pathLength] = '\0';
    std::string dirPath = FileUtil::convertPath(std::string(pathBuffer.data()));

    std::cout << "Receiving directory: " << dirPath << std::endl;

    // 在基础目录下创建对应目录结构
    std::string fullDirPath = baseDir + FileUtil::getPathSeparator() + dirPath;
    if (!FileUtil::createDirectories(fullDirPath)) {
        std::cerr << "Failed to create directory: " << fullDirPath << std::endl;
        return false;
    }

    return true;
}

bool FileTransfer::sendFile(KSocket& socket, const std::string& filePath) {
    if (!FileUtil::fileExists(filePath)) {
        std::cerr << "File does not exist: " << filePath << std::endl;
        return false;
    }

    uint64_t fileSize = FileUtil::getFileSize(filePath);
    std::string fileName = std::filesystem::path(filePath).filename().string();

    // 发送文件头
    FileTransferProtocol::FileHeader header;
    header.cmd = FileTransferProtocol::Command::FILE_TRANSFER;
    header.fileSize = fileSize;
    header.fileNameLength = fileName.length();

    if (!socket.send(&header, sizeof(header))) {
        return false;
    }

    // 发送文件名
    if (!socket.send(fileName.c_str(), fileName.length())) {
        return false;
    }

    std::cout << "Sending file: " << filePath << " (" << fileSize << " bytes)" << std::endl;

    // 发送文件数据
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return false;
    }

    ProgressBar progressBar("Sending " + fileName);
    uint64_t totalSent = 0;
    char buffer[FileTransferProtocol::BUFFER_SIZE];

    while (totalSent < fileSize) {
        uint64_t remaining = fileSize - totalSent;
        uint32_t chunkSize = static_cast<uint32_t>(
            remaining > FileTransferProtocol::BUFFER_SIZE ?
            FileTransferProtocol::BUFFER_SIZE : remaining);

        file.read(buffer, chunkSize);
        if (!socket.send(buffer, chunkSize)) {
            std::cerr << "Failed to send file data" << std::endl;
            return false;
        }

        totalSent += chunkSize;
        progressBar.update(totalSent, fileSize);
    }

    progressBar.finish();
    std::cout << "File sent: " << filePath << std::endl;

    return true;
}

bool FileTransfer::sendDirectory(KSocket& socket, const std::string& dirPath) {
    if (!std::filesystem::exists(dirPath) || !std::filesystem::is_directory(dirPath)) {
        std::cerr << "Directory does not exist: " << dirPath << std::endl;
        return false;
    }

    // 发送目录头
    FileTransferProtocol::DirectoryHeader header;
    header.cmd = FileTransferProtocol::Command::DIRECTORY_TRANSFER;
    std::string dirName = std::filesystem::path(dirPath).filename().string();
    header.pathLength = dirName.length();

    if (!socket.send(&header, sizeof(header))) {
        return false;
    }

    // 发送目录名
    if (!socket.send(dirName.c_str(), dirName.length())) {
        return false;
    }

    std::cout << "Sending directory: " << dirPath << std::endl;

    // 递归发送目录中的所有文件
    auto files = FileUtil::listFilesRecursive(dirPath);
    for (const auto& file : files) {
        if (!sendFile(socket, file)) {
            return false;
        }
    }

    return true;
}

bool FileTransfer::isDirectory(const std::string& path) {
    try {
        return std::filesystem::is_directory(path);
    }
    catch (...) {
        return false;
    }
}