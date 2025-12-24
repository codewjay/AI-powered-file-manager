#include <iostream>
#include <string>
#include "Organizer.h"

int main(int argc, char* argv[]) {
    std::cout << "==========================================" << std::endl;
    std::cout << "   AI-Powered Directory Management System" << std::endl;
    std::cout << "==========================================" << std::endl;

    std::string targetDir;

    if (argc > 1) {
        targetDir = argv[1];
    } else {
        std::cout << "Enter directory path to organize: ";
        std::getline(std::cin, targetDir);
    }

    if (targetDir.empty()) {
        std::cout << "No directory provided. Exiting." << std::endl;
        return 1;
    }

    Organizer organizer;
    organizer.organizeDirectory(targetDir);

    return 0;
}
