#ifndef FILELOGGER_H
#define FILELOGGER_H

#include <fstream>
#include <string>

class FileLogger {
private:
    std::ofstream file;
public:
    FileLogger(const std::string& filename);
    ~FileLogger();

    void log(const std::string& text);
    void log(double value);
    void log(int value);
    void log(const char* text);
    void logLine(const std::string& text);
    void logLine(double value);
    void logLine(int value);
    void logLine(const char* text);
};

#endif
