#ifndef CLASSIFIER_H
#define CLASSIFIER_H

#include <string>
#include <vector>
#include <map>

class Classifier {
public:
    Classifier();
    std::string predictCategory(const std::string& filePath);

private:
    std::map<std::string, std::vector<std::string>> keywordModel;
    std::map<std::string, std::string> extensionMap;

    void trainModel(); // Initialize with predefined keywords
    bool isTextFile(const std::string& extension);
    std::string getExtension(const std::string& filePath);
    std::string readFileContent(const std::string& filePath);
    std::string classifyText(const std::string& content);
};

#endif // CLASSIFIER_H
