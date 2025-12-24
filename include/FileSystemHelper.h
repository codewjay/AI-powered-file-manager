#ifndef FILESYSTEMHELPER_H
#define FILESYSTEMHELPER_H

#include <string>
#include <vector>

namespace FileSystemHelper {
    std::string getExtension(const std::string& filePath);
    std::string getFileName(const std::string& filePath);
    std::string getStem(const std::string& filePath);
    bool exists(const std::string& path);
    bool isDirectory(const std::string& path);
    bool createDirectory(const std::string& path);
    bool renameFile(const std::string& oldPath, const std::string& newPath);
    std::string joinPath(const std::string& dir, const std::string& file);
}

#endif // FILESYSTEMHELPER_H
