#ifndef KOG_LANG_TOKEN_H
#define KOG_LANG_TOKEN_H

#include <memory>
#include <string>
#include <variant>
#include <ostream>

#include "TokenType.h"

class Callable;
class KogInstance;

using Literal = std::variant<std::monostate, std::string, bool, double, std::shared_ptr<Callable>, std::shared_ptr<KogInstance>>;

class Token {
public:
    TokenType   type;
    std::string lexeme;
    Literal     literal;
    int         line;

    Token(TokenType type, std::string lexeme, Literal literal, int line)
        : type(type), lexeme(std::move(lexeme)), literal(std::move(literal)), line(line) {}

    friend std::ostream& operator<<(std::ostream& os, const Token& token) {
        os << "[" << tokenTypeToString(token.type) << "] '" << token.lexeme;

        std::visit([&os](const auto& val) {
            using T = std::decay_t<decltype(val)>;
            if      constexpr (std::is_same_v<T, std::monostate>)               os << "'";
            else if constexpr (std::is_same_v<T, std::string>)                  os << "' -> " << val;
            else if constexpr (std::is_same_v<T, double>)                       os << "' -> " << val;
            else if constexpr (std::is_same_v<T, bool>)                         os << "' -> " << (val ? "true" : "false");
            else if constexpr (std::is_same_v<T, std::shared_ptr<Callable>>)    os << "' -> <callable>";
            else if constexpr (std::is_same_v<T, std::shared_ptr<KogInstance>>) os << "' -> <instance>";
        }, token.literal);

        return os;
    }
};

#endif