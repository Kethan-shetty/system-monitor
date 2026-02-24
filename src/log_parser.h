#ifndef LOG_PARSER_H
#define LOG_PARSER_H

#include <string>

class LogParser {
private:
    int infoCount;
    int warningCount;
    int errorCount;

public:
    LogParser();

    void parseLogFile(const std::string& filePath);

    int getInfoCount() const;
    int getWarningCount() const;
    int getErrorCount() const;
};

#endif
