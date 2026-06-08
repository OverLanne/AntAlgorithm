#include "FileLogger.h"
#include <iostream>

FileLogger::FileLogger(const std::string& filename) {
    file.open(filename);
}

FileLogger::~FileLogger() {
    if (file.is_open()) {
        file.close();
    }
}

void FileLogger::log(const std::string& text) { if (file.is_open()) file << text; }
void FileLogger::log(double value) { if (file.is_open()) file << value; }
void FileLogger::log(int value) { if (file.is_open()) file << value; }
void FileLogger::log(const char* text) { if (file.is_open()) file << text; }

void FileLogger::logLine(const std::string& text) {
    std::cout << text << std::endl;
    if (file.is_open()) file << text << std::endl;
}

void FileLogger::logLine(double value) {
    std::cout << value << std::endl;
    if (file.is_open()) file << value << std::endl;
}

void FileLogger::logLine(int value) {
    std::cout << value << std::endl;
    if (file.is_open()) file << value << std::endl;
}

void FileLogger::logLine(const char* text) {
    std::cout << text << std::endl;
    if (file.is_open()) file << text << std::endl;
}
