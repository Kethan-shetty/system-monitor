#include "log_parser.h"
#include <fstream>
#include <iostream>

LogParser::LogParser() {
    infoCount = 0;
    warningCount = 0;
    errorCount = 0;
}

void LogParser::parseLogFile(const std::string& filePath) {
    std::ifstream file(filePath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not open log file.\n";
        return;
    }

    std::string line;

    while (std::getline(file, line)) {
        if (line.find("INFO") != std::string::npos) {
            infoCount++;
        }
        else if (line.find("WARNING") != std::string::npos) {
            warningCount++;
        }
        else if (line.find("ERROR") != std::string::npos) {
            errorCount++;
        }
    }

    file.close();
}

int LogParser::getInfoCount() const {
    return infoCount;
}

int LogParser::getWarningCount() const {
    return warningCount;
}

int LogParser::getErrorCount() const {
    return errorCount;
}
