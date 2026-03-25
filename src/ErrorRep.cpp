#include "ErrorRep.h"
#include <iostream>
namespace kog {
    bool hadError = false;
    bool hadRunError = false;

    void report(int line, const std::string& where, const std::string& message) {
        std::cerr << "[line " << line << "] Error " << where << ": " << message << "\n";
        hadError = true;
    }

    void error(int line, const std::string& message) {
        report(line, "", message);
    }

}