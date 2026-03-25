#ifndef KOG_LANG_PARSER_H
#define KOG_LANG_PARSER_H

#include <vector>

#include "Expr.h"
#include "Token.h"
#include "ErrorRep.h"
#include "Stat.h"

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);
    std::vector<Stat> parse();

private:
    struct ParseError : std::runtime_error {
        ParseError() : std::runtime_error("") {}
    };

    std::vector<Token> tokens;
    int currentToken = 0;

    bool atEnd(int offset = 0) const;
    bool check(TokenType type) const;
    bool match(std::initializer_list<TokenType> types);
    Token peek(int offset = 0) const;
    Token advance();
    Token previousToken();
    Token consume(TokenType token, const std::string& message);
    void synch();

    static ParseError error(const Token& token, const std::string& message);

    std::optional<Stat> declaration();
    Stat declareVar();
    Stat declareFunction(std::string type);
    Stat declareClass();

    Stat statement();
    Stat ifStat();
    Stat whileStat();
    Stat forStat();
    Stat printStat();
    Stat exprStat();
    Stat returnStat();
    std::vector<Stat> block();

    Expr expression();
    Expr assignment();
    Expr orExpr();
    Expr andExp();
    Expr equality();
    Expr comparison();
    Expr term();
    Expr factor();
    Expr unary();
    Expr call();
    Expr finishCall(Expr callee);
    Expr primary();
};

#endif