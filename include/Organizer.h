#ifndef ORGANIZER_H
#define ORGANIZER_H

#include <string>
#include "Classifier.h"

class Organizer {
public:
    Organizer();
    void organizeDirectory(const std::string& directoryPath);

private:
    Classifier classifier;
    void moveFile(const std::string& filePath, const std::string& category, const std::string& rootDir);
};

#endif // ORGANIZER_H
