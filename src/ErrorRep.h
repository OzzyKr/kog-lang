#ifndef KOG_LANG_ERRORREP_H
#define KOG_LANG_ERRORREP_H

#include <string>

#include "Token.h"

namespace kog {
    extern bool hadError;
    extern bool hadRunError;

    void report(int line, const std::string& where, const std::string& message);
    void error(int line, const std::string& message);


    struct RuntimeError : std::runtime_error {
        const Token token;
        RuntimeError(Token token, const std::string& message) : std::runtime_error(message), token(std::move(token)) {
            hadError = true;
        }
    };
} // kog

#endif //KOG_LANG_ERRORREP_H