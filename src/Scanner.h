#ifndef KOG_LANG_SCANNER_H
#define KOG_LANG_SCANNER_H

#include <string>
#include <vector>
#include "Token.h"

class Scanner {
public:
    explicit Scanner(std::string sourceFile);
    std::vector<Token> scanTokens();
    int currentLine = 1;
    int currentToken = 0;

private:
    const std::string sourceFile;
    std::vector<Token> tokens;
    int startToken = 0;

    bool atEnd(int offset = 0) const;
    bool match(char c);
    char peek(int offset = 0) const;

    void scanToken();
    void createAndAddToken(TokenType type);
    void createAndAddToken(TokenType type, Literal literal);

    void litString();
    void litNumber();
    void litIdentifier();
};

#endif