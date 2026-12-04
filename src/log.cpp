#include "log.h"
#include <iostream>
#include <string>

void logInfo(const std::string& msg) {
    std::cout << "\033[32m[INFO]\033[0m " << msg << "\n";
}

void logWarn(const std::string& msg) {
    std::cout << "\033[33m[WARN]\033[0m " << msg << "\n";
}

void logErr(const std::string& msg) {
    std::cerr << "\033[31m[ERROR]\033[0m " << msg << "\n";
}
