#include "Classifier.h"
#include "FileSystemHelper.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <sstream>

namespace fs = FileSystemHelper;

Classifier::Classifier() {
    trainModel();
}

void Classifier::trainModel() {
    // Simple keyword-based "training"
    keywordModel["Finance"] = {"invoice", "receipt", "bank", "salary", "tax", "payment", "budget", "cost"};
    keywordModel["Programming"] = {"include", "class", "void", "int", "function", "import", "def", "return", "const"};
    keywordModel["Research"] = {"abstract", "introduction", "conclusion", "methodology", "analysis", "data", "results"};
    keywordModel["Personal"] = {"dear", "love", "diary", "schedule", "holiday", "family", "friend"};

    // Extension mapping for non-text files
    extensionMap[".jpg"] = "Images";
    extensionMap[".jpeg"] = "Images";
    extensionMap[".png"] = "Images";
    extensionMap[".gif"] = "Images";
    extensionMap[".mp4"] = "Videos";
    extensionMap[".mkv"] = "Videos";
    extensionMap[".avi"] = "Videos";
    extensionMap[".mp3"] = "Audio";
    extensionMap[".wav"] = "Audio";
    extensionMap[".zip"] = "Archives";
    extensionMap[".rar"] = "Archives";
    extensionMap[".exe"] = "Executables";
    extensionMap[".pdf"] = "Documents"; // Treat PDF as generic docs for now, parsing is hard in vanilla C++
    extensionMap[".docx"] = "Documents";
    extensionMap[".xlsx"] = "Documents";
    extensionMap[".pptx"] = "Documents";
    
    // Fallback for code files if content analysis fails
    extensionMap[".cpp"] = "Programming";
    extensionMap[".h"] = "Programming";
    extensionMap[".c"] = "Programming";
    extensionMap[".py"] = "Programming";
    extensionMap[".java"] = "Programming";
    extensionMap[".js"] = "Programming";
    extensionMap[".html"] = "Programming";
    extensionMap[".css"] = "Programming";
}

std::string Classifier::getExtension(const std::string& filePath) {
    return fs::getExtension(filePath);
}

bool Classifier::isTextFile(const std::string& extension) {
    return extension == ".txt" || extension == ".md" || extension == ".log" || extension == ".csv" ||
           extension == ".cpp" || extension == ".h" || extension == ".hpp" || extension == ".c" ||
           extension == ".py" || extension == ".java" || extension == ".js" || extension == ".ts" ||
           extension == ".html" || extension == ".css" || extension == ".json" || extension == ".xml";
}

std::string Classifier::readFileContent(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) return "";
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string Classifier::classifyText(const std::string& content) {
    std::string lowerContent = content;
    std::transform(lowerContent.begin(), lowerContent.end(), lowerContent.begin(), ::tolower);

    std::string bestCategory = "Uncategorized_Text";
    int maxScore = 0;

    for (const auto& pair : keywordModel) {
        const std::string& category = pair.first;
        const std::vector<std::string>& keywords = pair.second;
        int score = 0;
        for (const auto& keyword : keywords) {
            size_t pos = 0;
            while ((pos = lowerContent.find(keyword, pos)) != std::string::npos) {
                score++;
                pos += keyword.length();
            }
        }

        if (score > maxScore) {
            maxScore = score;
            bestCategory = category;
        }
    }

    return bestCategory;
}

std::string Classifier::predictCategory(const std::string& filePath) {
    std::string ext = getExtension(filePath);
    
    // Normalize extension to lowercase
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    std::string category = "Others";

    // 1. Try Content-Based Classification (AI)
    if (isTextFile(ext)) {
        std::string content = readFileContent(filePath);
        if (!content.empty()) {
            std::string predicted = classifyText(content);
            if (predicted != "Uncategorized_Text") {
                return predicted;
            }
        }
    }

    // 2. Fallback to Extension-Based Classification
    if (extensionMap.find(ext) != extensionMap.end()) {
        return extensionMap[ext];
    }

    return category;
}
