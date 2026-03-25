#include "Parser.h"
#include "Stat.h"

bool Parser::atEnd(int offset) const {
    return peek(offset).type == TokenType::END_OF_FILE;
}

Token Parser::previousToken() {
    return tokens.at(currentToken - 1);
}

Token Parser::peek(int offset) const {
    return tokens.at(currentToken + offset);
}

Token Parser::advance() {
    if (!atEnd()) currentToken++;
    return previousToken();
}

bool Parser::check(TokenType type) const {
    if (atEnd()) return false;
    return type == peek().type;
}

bool Parser::match(std::initializer_list<TokenType> types) {
    if (std::ranges::any_of(types, [this](TokenType type) { return check(type); })) {
        advance();
        return true;
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();
    throw error(peek(), message);
}

Parser::ParseError Parser::error(const Token& token, const std::string& message) {
    if (token.type == TokenType::END_OF_FILE)
        kog::report(token.line, "at end", message);
    else
        kog::report(token.line, "at '" + token.lexeme + "'", message);
    return ParseError{};
}

void Parser::synch() {
    advance();
    while (!atEnd()) {
        if (previousToken().type == TokenType::SEMICOLON) return;

        switch (peek().type) {
            case TokenType::CLASS:
            case TokenType::FUNCTION:
            case TokenType::VAR:
            case TokenType::FOR:
            case TokenType::IF:
            case TokenType::WHILE:
            case TokenType::PRINT:
            case TokenType::RETURN:
                return;
            default:
                break;
        }
        advance();
    }
}

Expr Parser::expression() {
    return assignment();
}

Expr Parser::assignment() {
    Expr expr = orExpr();

    if (match({TokenType::EQUAL})) {
        Token equals = previousToken();
        Expr value = assignment();

        if (std::holds_alternative<Variable>(expr)) {
            Token name = std::get<Variable>(expr).name;
            return Assign{name, std::make_unique<Expr>(std::move(value))};
        }
        if (std::holds_alternative<Get>(expr)) {
            auto get = std::get<Get>(std::move(expr));
            return Set{std::move(get.object), get.name, std::make_unique<Expr>(std::move(value))};
        }

        error(equals, "Invalid assignment target.");
    }

    return expr;
}

Expr Parser::orExpr() {
    Expr expr = andExp();
    while (match({TokenType::OR})) {
        Token op = previousToken();
        Expr right = andExp();
        expr = Logical(std::make_unique<Expr>(std::move(expr)), op, std::make_unique<Expr>(std::move(right)));
    }
    return expr;
}

Expr Parser::andExp() {
    Expr expr = equality();
    while (match({TokenType::AND})) {
        Token op = previousToken();
        Expr right = equality();
        expr = Logical(std::make_unique<Expr>(std::move(expr)), op, std::make_unique<Expr>(std::move(right)));
    }
    return expr;
}

Expr Parser::equality() {
    Expr expr = comparison();
    while (match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL})) {
        Token op = previousToken();
        Expr right = comparison();
        expr = Binary{std::make_unique<Expr>(std::move(expr)), op, std::make_unique<Expr>(std::move(right))};
    }
    return expr;
}

Expr Parser::comparison() {
    Expr expr = term();
    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL})) {
        Token op = previousToken();
        Expr right = term();
        expr = Binary{std::make_unique<Expr>(std::move(expr)), op, std::make_unique<Expr>(std::move(right))};
    }
    return expr;
}

Expr Parser::term() {
    Expr expr = factor();
    while (match({TokenType::MINUS, TokenType::PLUS})) {
        Token op = previousToken();
        Expr right = factor();
        expr = Binary{std::make_unique<Expr>(std::move(expr)), op, std::make_unique<Expr>(std::move(right))};
    }
    return expr;
}

Expr Parser::factor() {
    Expr expr = unary();
    while (match({TokenType::SLASH, TokenType::STAR})) {
        Token op = previousToken();
        Expr right = unary();
        expr = Binary{std::make_unique<Expr>(std::move(expr)), op, std::make_unique<Expr>(std::move(right))};
    }
    return expr;
}

Expr Parser::unary() {
    if (match({TokenType::BANG, TokenType::MINUS})) {
        Token op = previousToken();
        Expr right = unary();
        return Unary{op, std::make_unique<Expr>(std::move(right))};
    }
    return call();
}

Expr Parser::call() {
    Expr expr = primary();
    while (true) {
        if (match({TokenType::LEFT_PAREN})) {
            expr = finishCall(std::move(expr));
        } else if (match({TokenType::DOT})) {
            Token name = consume(TokenType::IDENTIFIER, "Expected field name after '.'.");
            expr = Get{std::make_unique<Expr>(std::move(expr)), name};
        } else {
            break;
        }
    }
    return expr;
}

Expr Parser::finishCall(Expr callee) {
    std::vector<Expr> args;
    if (!check(TokenType::RIGHT_PAREN)) {
        do {
            if (args.size() >= 127)
                error(peek(), "Can't have more than 127 arguments.");
            args.push_back(expression());
        } while (match({TokenType::COMMA}));
    }
    Token op = consume(TokenType::RIGHT_PAREN, "Expected ')' after arguments.");
    return Call{std::make_unique<Expr>(std::move(callee)), op, std::make_unique<std::vector<Expr>>(std::move(args))};
}

Expr Parser::primary() {
    if (match({TokenType::FALSE})) return LiteralExp{false};
    if (match({TokenType::TRUE})) return LiteralExp{true};
    if (match({TokenType::NIL})) return LiteralExp{std::monostate{}};
    if (match({TokenType::NUMBER, TokenType::STRING})) return LiteralExp{previousToken().literal};

    if (match({TokenType::SUPER})) {
        Token keyword = previousToken();
        consume(TokenType::DOT, "Expect '.' after 'super'.");
        Token method = consume(TokenType::IDENTIFIER, "Expected superclass method name.");
        return Super{keyword, std::move(method)};
    }

    if (match({TokenType::THIS})) return This{previousToken()};
    if (match({TokenType::IDENTIFIER})) return Variable{previousToken()};

    if (match({TokenType::LEFT_PAREN})) {
        Expr expr = expression();
        consume(TokenType::RIGHT_PAREN, "Missing ')' after expression.");
        return Grouping{std::make_unique<Expr>(std::move(expr))};
    }

    throw error(peek(), "Expected expression.");
}

std::optional<Stat> Parser::declaration() {
    try {
        if (match({TokenType::CLASS})) return declareClass();
        if (match({TokenType::FUNCTION})) return declareFunction("function");
        if (match({TokenType::VAR})) return declareVar();
        return statement();
    } catch (const ParseError&) {
        synch();
        return std::nullopt;
    }
}

Stat Parser::declareClass() {
    Token name = consume(TokenType::IDENTIFIER, "Expected name for class");
    std::optional<Expr> superclass;
    if (match({TokenType::EXTENDS})) {
        consume(TokenType::IDENTIFIER, "Expected superclass name.");
        superclass = Variable{previousToken()};
    }
    consume(TokenType::LEFT_BRACE, "Expected '{' before class body.");

    std::vector<Function> methods;
    while (!check(TokenType::RIGHT_BRACE) && !atEnd()) {
        auto func = declareFunction("method");
        methods.push_back(std::move(std::get<Function>(func)));
    }
    consume(TokenType::RIGHT_BRACE, "Expected '}' after class body.");

    return Class{std::move(name), std::make_unique<std::vector<Function>>(std::move(methods)), std::move(superclass)};
}

Stat Parser::declareFunction(std::string type) {
    Token name = consume(TokenType::IDENTIFIER, "Expected identifier.");
    consume(TokenType::LEFT_PAREN, "Expect '(' after identifier");

    std::vector<Token> params;
    if (!check(TokenType::RIGHT_PAREN)) {
        do {
            if (params.size() >= 127)
                error(peek(), "127 is the maximum number of allowed parameters");
            params.push_back(consume(TokenType::IDENTIFIER, "Expected parameter name"));
        } while (match({TokenType::COMMA}));
    }
    consume(TokenType::RIGHT_PAREN, "Expected ')' after function declaration.");
    consume(TokenType::LEFT_BRACE, "Expected '{' before function body.");

    std::vector<Stat> body = block();
    return Function(std::move(name), std::move(params), std::make_unique<std::vector<Stat>>(std::move(body)));
}

Stat Parser::declareVar() {
    Token name = consume(TokenType::IDENTIFIER, "Expected variable name");
    std::optional<Expr> initializer;
    if (match({TokenType::EQUAL}))
        initializer = expression();
    consume(TokenType::SEMICOLON, "Expected ';' after variable declaration.");
    return Var{name, std::move(initializer)};
}

Stat Parser::statement() {
    if (match({TokenType::IF})) return ifStat();
    if (match({TokenType::PRINT})) return printStat();
    if (match({TokenType::WHILE})) return whileStat();
    if (match({TokenType::FOR})) return forStat();
    if (match({TokenType::RETURN})) return returnStat();
    if (match({TokenType::LEFT_BRACE})) return Block{block()};
    return exprStat();
}

Stat Parser::ifStat() {
    consume(TokenType::LEFT_PAREN, "Expected '(' before condition.");
    Expr condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expected ')' after condition.");

    Stat thenBranch = statement();
    std::optional<std::unique_ptr<Stat>> elseBranch;
    if (match({TokenType::ELSE}))
        elseBranch = std::make_unique<Stat>(statement());

    return If{std::make_unique<Expr>(std::move(condition)), std::make_unique<Stat>(std::move(thenBranch)), std::move(elseBranch)};
}

Stat Parser::whileStat() {
    consume(TokenType::LEFT_PAREN, "Expected '(' before condition.");
    Expr condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expected ')' after condition.");
    Stat body = statement();
    return While(std::make_unique<Expr>(std::move(condition)), std::make_unique<Stat>(std::move(body)));
}

Stat Parser::forStat() {
    consume(TokenType::LEFT_PAREN, "Expect '(' before initialiser.");

    std::optional<Stat> initStat;
    if (match({TokenType::SEMICOLON}))
        initStat = std::nullopt;
    else if (match({TokenType::VAR}))
        initStat = declareVar();
    else
        initStat = exprStat();

    std::optional<Expr> condition;
    if (!check(TokenType::SEMICOLON))
        condition = expression();
    consume(TokenType::SEMICOLON, "Expected ';' after condition.");

    std::optional<Expr> increment;
    if (!check(TokenType::RIGHT_PAREN))
        increment = expression();
    consume(TokenType::RIGHT_PAREN, "Expected ')' after increment clause.");

    Stat body = statement();

    if (increment.has_value()) {
        std::vector<Stat> stmts;
        stmts.push_back(std::move(body));
        stmts.emplace_back(Expression{std::make_unique<Expr>(std::move(*increment))});
        body = Block{std::move(stmts)};
    }
    if (!condition.has_value())
        condition = LiteralExp{true};

    body = While(std::make_unique<Expr>(std::move(*condition)), std::make_unique<Stat>(std::move(body)));

    if (initStat.has_value()) {
        std::vector<Stat> stmts;
        stmts.push_back(std::move(*initStat));
        stmts.push_back(std::move(body));
        body = Block{std::move(stmts)};
    }

    return body;
}

Stat Parser::printStat() {
    Expr expr = expression();
    consume(TokenType::SEMICOLON, "Missing ';' after value.");
    return Print{std::make_unique<Expr>(std::move(expr))};
}

Stat Parser::exprStat() {
    Expr expr = expression();
    consume(TokenType::SEMICOLON, "Missing ';' after value.");
    return Expression{std::make_unique<Expr>(std::move(expr))};
}

Stat Parser::returnStat() {
    Token keyword = previousToken();
    Expr value = LiteralExp{std::monostate{}};
    if (!check(TokenType::SEMICOLON))
        value = expression();
    consume(TokenType::SEMICOLON, "Expected ';' after return statement.");
    return Return(keyword, std::make_unique<Expr>(std::move(value)));
}

std::vector<Stat> Parser::block() {
    std::vector<Stat> statements;
    while (!check(TokenType::RIGHT_BRACE) && !atEnd()) {
        if (auto s = declaration(); s.has_value())
            statements.push_back(std::move(*s));
    }
    consume(TokenType::RIGHT_BRACE, "Expected '}' after block.");
    return statements;
}
std::vector<Stat> Parser::parse() {
    std::vector<Stat> stats;
    while (!atEnd()) {
        if (auto s = declaration(); s.has_value()) stats.push_back(std::move(*s));
    }
    return stats;
}

Parser::Parser(std::vector<Token> tokens) : tokens(std::move(tokens)) {}