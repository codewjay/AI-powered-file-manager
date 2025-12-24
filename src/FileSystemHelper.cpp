#include "FileSystemHelper.h"
#include <sys/stat.h>
#include <cstdio>
#include <algorithm>

#ifdef _WIN32
#include <direct.h>
#define mkdir(path) _mkdir(path)
#define stat _stat
#else
#include <unistd.h>
#endif

namespace FileSystemHelper {

    std::string getExtension(const std::string& filePath) {
        size_t pos = filePath.find_last_of('.');
        if (pos == std::string::npos) return "";
        return filePath.substr(pos);
    }

    std::string getFileName(const std::string& filePath) {
        size_t pos = filePath.find_last_of("/\\");
        if (pos == std::string::npos) return filePath;
        return filePath.substr(pos + 1);
    }

    std::string getStem(const std::string& filePath) {
        std::string fileName = getFileName(filePath);
        size_t pos = fileName.find_last_of('.');
        if (pos == std::string::npos) return fileName;
        return fileName.substr(0, pos);
    }

    bool exists(const std::string& path) {
        struct stat buffer;
        return (stat(path.c_str(), &buffer) == 0);
    }

    bool isDirectory(const std::string& path) {
        struct stat buffer;
        if (stat(path.c_str(), &buffer) != 0) return false;
        return (buffer.st_mode & S_IFDIR);
    }

    bool createDirectory(const std::string& path) {
        if (exists(path)) return true;
        return (mkdir(path.c_str()) == 0);
    }

    bool renameFile(const std::string& oldPath, const std::string& newPath) {
        return (std::rename(oldPath.c_str(), newPath.c_str()) == 0);
    }

    std::string joinPath(const std::string& dir, const std::string& file) {
        if (dir.empty()) return file;
        char lastChar = dir.back();
        if (lastChar == '/' || lastChar == '\\') {
            return dir + file;
        }
        return dir + "/" + file;
    }
}
