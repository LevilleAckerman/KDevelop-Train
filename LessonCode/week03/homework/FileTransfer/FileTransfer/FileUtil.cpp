#include "FileUtil.h"
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/stat.h>
#endif

std::string FileUtil::convertPath(const std::string& path) {
    std::string result = path;
#ifdef _WIN32
    std::replace(result.begin(), result.end(), '/', '\\');
#else
    std::replace(result.begin(), result.end(), '\\', '/');
#endif
    return result;
}

std::string FileUtil::getRelativePath(const std::string& basePath, const std::string& fullPath) {
    std::filesystem::path base(basePath);
    std::filesystem::path full(fullPath);

    // 获取相对路径
    std::filesystem::path relative = std::filesystem::relative(full, base);
    return convertPath(relative.string());
}

bool FileUtil::createDirectories(const std::string& path) {
    try {
        return std::filesystem::create_directories(path);
    }
    catch (...) {
        return false;
    }
}

uint64_t FileUtil::getFileSize(const std::string& filePath) {
    try {
        return std::filesystem::file_size(filePath);
    }
    catch (...) {
        return 0;
    }
}

bool FileUtil::fileExists(const std::string& filePath) {
    return std::filesystem::exists(filePath);
}

std::vector<std::string> FileUtil::listFilesRecursive(const std::string& directory) {
    std::vector<std::string> files;
    try {
        for (const auto& entry : std::filesystem::recursive_directory_iterator(directory)) {
            if (entry.is_regular_file()) {
                files.push_back(entry.path().string());
            }
        }
    }
    catch (...) {
        // 处理目录遍历异常
    }
    return files;
}

char FileUtil::getPathSeparator() {
#ifdef _WIN32
    return '\\';
#else
    return '/';
#endif
}