#include "Organizer.h"
#include "FileSystemHelper.h"
#include <iostream>
#include <dirent.h>
#include <vector>

namespace fs = FileSystemHelper;

Organizer::Organizer() {}

void Organizer::organizeDirectory(const std::string& directoryPath) {
    if (!fs::exists(directoryPath) || !fs::isDirectory(directoryPath)) {
        std::cerr << "Invalid directory path: " << directoryPath << std::endl;
        return;
    }

    std::cout << "Scanning directory: " << directoryPath << "..." << std::endl;

    int filesMoved = 0;
    DIR* dir;
    struct dirent* ent;
    if ((dir = opendir(directoryPath.c_str())) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            std::string fileName = ent->d_name;
            if (fileName == "." || fileName == "..") continue;

            std::string filePath = fs::joinPath(directoryPath, fileName);

            // Skip directories
            if (fs::isDirectory(filePath)) continue;

            // Skip the executable itself if it's in the same folder
            if (fileName == "AIFileOrganizer.exe") continue;

            std::string category = classifier.predictCategory(filePath);
            
            std::cout << "File: " << fileName << " -> Category: " << category << std::endl;
            
            moveFile(filePath, category, directoryPath);
            filesMoved++;
        }
        closedir(dir);
    } else {
        std::cerr << "Could not open directory: " << directoryPath << std::endl;
        return;
    }

    if (filesMoved == 0) {
        std::cout << "No files were organized. (Note: This tool only organizes files in the root of the folder, not inside subfolders.)" << std::endl;
    } else {
        std::cout << "Organization complete. Moved " << filesMoved << " files." << std::endl;
    }
}

void Organizer::moveFile(const std::string& filePath, const std::string& category, const std::string& rootDir) {
    std::string targetDir = fs::joinPath(rootDir, category);
    
    if (!fs::exists(targetDir)) {
        fs::createDirectory(targetDir);
    }

    std::string fileName = fs::getFileName(filePath);
    std::string targetPath = fs::joinPath(targetDir, fileName);

    // Handle duplicate filenames
    int counter = 1;
    while (fs::exists(targetPath)) {
        std::string stem = fs::getStem(filePath);
        std::string ext = fs::getExtension(filePath);
        std::string newName = stem + "_" + std::to_string(counter++) + ext;
        targetPath = fs::joinPath(targetDir, newName);
    }

    if (!fs::renameFile(filePath, targetPath)) {
        std::cerr << "Error moving file: " << filePath << " to " << targetPath << std::endl;
    }
}
