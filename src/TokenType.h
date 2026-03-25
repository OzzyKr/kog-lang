#ifndef KOG_LANG_TOKENTYPE_H
#define KOG_LANG_TOKENTYPE_H

#include <string>
#include <unordered_map>

#define SINGLE_CHAR_TYPES \
X(LEFT_PAREN)  X(RIGHT_PAREN) X(LEFT_BRACE) X(RIGHT_BRACE) \
X(COMMA)       X(DOT)         X(MINUS)      X(PLUS)        \
X(SEMICOLON)   X(SLASH)       X(STAR)

#define DOUBLE_CHAR_TYPES \
X(BANG)    X(BANG_EQUAL)    \
X(EQUAL)   X(EQUAL_EQUAL)   \
X(GREATER) X(GREATER_EQUAL) \
X(LESS)    X(LESS_EQUAL)

#define LITERAL_TYPES \
X(IDENTIFIER) X(STRING) X(NUMBER)

#define KEYWORD_TYPES \
X(AND)      X(CLASS)    X(ELSE)    X(FALSE)   \
X(FUNCTION) X(FOR)      X(IF)      X(NIL)     \
X(OR)       X(PRINT)    X(RETURN)  X(SUPER)   \
X(THIS)     X(TRUE)     X(VAR)     X(WHILE)   \
X(PUBLIC)   X(STATIC)   X(EXTENDS)

#define TOKEN_TYPES \
SINGLE_CHAR_TYPES \
DOUBLE_CHAR_TYPES \
LITERAL_TYPES     \
KEYWORD_TYPES     \
X(END_OF_FILE)

enum class TokenType {
#define X(name) name,
    TOKEN_TYPES
#undef X
};

inline std::string tokenTypeToString(TokenType type) {
    switch (type) {
#define X(name) case TokenType::name: return #name;
        TOKEN_TYPES
#undef X
    }
    return "UNKNOWN";
}

// https://stackoverflow.com/questions/201593/is-there-a-simple-way-to-convert-c-enum-to-string
inline const std::unordered_map<std::string, TokenType> stringToTokenType {
#define X(name) { #name, TokenType::name },
    KEYWORD_TYPES
#undef X
};

#endif