#include "Scanner.h"
#include "ErrorRep.h"

using namespace kog;

Scanner::Scanner(std::string sourceFile) : sourceFile(std::move(sourceFile)) {}

bool Scanner::atEnd(int offset) const {
    return currentToken + offset >= static_cast<int>(sourceFile.length());
}

void Scanner::createAndAddToken(TokenType type) {
    createAndAddToken(type, std::monostate{});
}

void Scanner::createAndAddToken(TokenType type, Literal literal) {
    std::string lex = sourceFile.substr(startToken, currentToken - startToken);
    tokens.emplace_back(type, lex, std::move(literal), currentLine);
}

bool Scanner::match(char c) {
    if (atEnd()) return false;
    if (c != sourceFile[currentToken]) return false;
    currentToken++;
    return true;
}

char Scanner::peek(int offset) const {
    if (atEnd(offset)) return '\0';
    return sourceFile[currentToken + offset];
}

void Scanner::litString() {
    while (!atEnd() && peek() != '"') {
        if (peek() == '\n') currentLine++;
        currentToken++;
    }
    if (atEnd()) {
        kog::error(currentLine, "Unterminated string error");
    } else {
        currentToken++;
        std::string value = sourceFile.substr(startToken + 1, currentToken - startToken - 2);
        createAndAddToken(TokenType::STRING, value);
    }
}

void Scanner::litNumber() {
    while (std::isdigit(static_cast<unsigned char>(peek()))) currentToken++;

    if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peek(1)))) {
        currentToken++;
        while (std::isdigit(static_cast<unsigned char>(peek()))) currentToken++;
    }

    createAndAddToken(TokenType::NUMBER, std::stod(sourceFile.substr(startToken, currentToken - startToken)));
}

void Scanner::litIdentifier() {
    while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_') currentToken++;

    std::string text = sourceFile.substr(startToken, currentToken - startToken);
    std::string upper = text;
    std::ranges::transform(upper, upper.begin(), ::toupper);

    auto it = stringToTokenType.find(upper);
    createAndAddToken(it != stringToTokenType.end() ? it->second : TokenType::IDENTIFIER);
}

void Scanner::scanToken() {
    char c = sourceFile[currentToken++];
    switch (c) {
        case '+': createAndAddToken(TokenType::PLUS);  break;
        case '-': createAndAddToken(TokenType::MINUS); break;
        case '*': createAndAddToken(TokenType::STAR);  break;

        case '(': createAndAddToken(TokenType::LEFT_PAREN);  break;
        case ')': createAndAddToken(TokenType::RIGHT_PAREN); break;
        case '{': createAndAddToken(TokenType::LEFT_BRACE);  break;
        case '}': createAndAddToken(TokenType::RIGHT_BRACE); break;

        case ',': createAndAddToken(TokenType::COMMA);     break;
        case '.': createAndAddToken(TokenType::DOT);       break;
        case ';': createAndAddToken(TokenType::SEMICOLON); break;

        case '!': createAndAddToken(match('=') ? TokenType::BANG_EQUAL    : TokenType::BANG);    break;
        case '=': createAndAddToken(match('=') ? TokenType::EQUAL_EQUAL   : TokenType::EQUAL);   break;
        case '<': createAndAddToken(match('=') ? TokenType::LESS_EQUAL    : TokenType::LESS);    break;
        case '>': createAndAddToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;

        case '/':
            if (match('/')) {
                while (peek() != '\n' && !atEnd()) currentToken++;
            } else {
                createAndAddToken(TokenType::SLASH);
            }
            break;

        case '\n': currentLine++; break;
        case '\t':
        case '\r':
        case ' ': break;

        case '"': litString(); break;

        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            litNumber();
            break;

        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
        case 'g': case 'h': case 'i': case 'j': case 'k': case 'l':
        case 'm': case 'n': case 'o': case 'p': case 'q': case 'r':
        case 's': case 't': case 'u': case 'v': case 'w': case 'x':
        case 'y': case 'z':
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
        case 'G': case 'H': case 'I': case 'J': case 'K': case 'L':
        case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
        case 'S': case 'T': case 'U': case 'V': case 'W': case 'X':
        case 'Y': case 'Z':
        case '_':
            litIdentifier();
            break;

        default: kog::error(currentLine, "Unexpected character."); break;
    }
}

std::vector<Token> Scanner::scanTokens() {
    while (!atEnd()) {
        startToken = currentToken;
        scanToken();
    }
    tokens.emplace_back(TokenType::END_OF_FILE, "", std::monostate{}, currentLine);
    return tokens;
}