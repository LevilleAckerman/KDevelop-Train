#include "FileTransfer.h"
#include <iostream>
#include <string>
#include <vector>

void printUsage() {
    std::cout << "跨平台双向文件传输器 - 使用说明" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "服务端模式:" << std::endl;
    std::cout << "  fileTransfer --server -p <端口> [-d <接收目录>]" << std::endl;
    std::cout << "  示例: fileTransfer.exe -s -p 8888 -d ./receive" << std::endl;
    std::cout << std::endl;
    std::cout << "客户端模式:" << std::endl;
    std::cout << "  fileTransfer --client <服务器IP> <服务器端口> <文件/目录路径...>" << std::endl;
    std::cout << "  示例: fileTransfer.exe -c 192.168.1.100 8888 D:\\file.txt C:\\docs" << std::endl;
    std::cout << std::endl;
    std::cout << "选项说明:" << std::endl;
    std::cout << "  --server/-s   服务端模式" << std::endl;
    std::cout << "  --client/-c   客户端模式" << std::endl;
    std::cout << "  -p <端口>     监听端口(1024-65535)" << std::endl;
    std::cout << "  -d <目录>     接收文件目录(默认: ./receive)" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    std::string mode = argv[1];
    FileTransfer transfer;

    try {
        if (mode == "--server" || mode == "-s") {
            // 服务端模式
            uint16_t port = 8888;
            std::string receiveDir = "./receive";

            for (int i = 2; i < argc; i++) {
                std::string arg = argv[i];
                if (arg == "-p" && i + 1 < argc) {
                    port = static_cast<uint16_t>(std::stoi(argv[++i]));
                }
                else if (arg == "-d" && i + 1 < argc) {
                    receiveDir = argv[++i];
                }
                else if (arg == "-h") {
                    printUsage();
                    return 0;
                }
            }

            if (port < 1024 || port > 65535) {
                std::cerr << "端口范围必须在1024-65535之间" << std::endl;
                return 1;
            }

            return transfer.startServer(port, receiveDir) ? 0 : 1;

        }
        else if (mode == "--client" || mode == "-c") {
            // 客户端模式
            if (argc < 5) {
                std::cerr << "客户端模式需要指定服务器IP、端口和文件路径" << std::endl;
                printUsage();
                return 1;
            }

            std::string serverIP = argv[2];
            uint16_t port = static_cast<uint16_t>(std::stoi(argv[3]));

            std::vector<std::string> filePaths;
            for (int i = 4; i < argc; i++) {
                filePaths.push_back(argv[i]);
            }

            if (port < 1024 || port > 65535) {
                std::cerr << "端口范围必须在1024-65535之间" << std::endl;
                return 1;
            }

            return transfer.startClient(serverIP, port, filePaths) ? 0 : 1;

        }
        else {
            std::cerr << "未知模式: " << mode << std::endl;
            printUsage();
            return 1;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }

    KSocket::cleanup();
    return 0;
}