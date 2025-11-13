#pragma once
#include <cstdint>
#include <string>

namespace FileTransferProtocol {
    // 命令类型
    enum class Command : uint32_t {
        FILE_TRANSFER = 1,
        DIRECTORY_TRANSFER = 2,
        END_TRANSFER = 3
    };

    // 文件传输头
    struct FileHeader {
        Command cmd;
        uint64_t fileSize;
        uint64_t fileNameLength;
        // 文件名会紧跟在header后面
    };

    // 目录传输头
    struct DirectoryHeader {
        Command cmd;
        uint64_t pathLength;
        // 路径会紧跟在header后面
    };

    const uint32_t BUFFER_SIZE = 8192;
    const uint32_t DEFAULT_PORT = 8888;
}