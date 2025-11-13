#pragma once
#include <string>
#include <vector>
#include <filesystem>

class FileUtil {
public:
    // 路径处理
    static std::string convertPath(const std::string& path);
    static std::string getRelativePath(const std::string& basePath, const std::string& fullPath);

    // 文件操作
    static bool createDirectories(const std::string& path);
    static uint64_t getFileSize(const std::string& filePath);
    static bool fileExists(const std::string& filePath);

    // 目录遍历
    static std::vector<std::string> listFilesRecursive(const std::string& directory);

    // 路径分隔符
    static char getPathSeparator();
};