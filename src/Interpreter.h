#ifndef KOG_LANG_INTERPRETER_H
#define KOG_LANG_INTERPRETER_H

#include <unordered_map>

#include "Environment.h"
#include "Expr.h"
#include "Stat.h"
#include "Token.h"

class Interpreter {
    template<typename... Ts> struct overloaded : Ts... { using Ts::operator()...; };
    template<typename... Ts> overloaded(Ts...) -> overloaded<Ts...>;

public:
    Interpreter();

    void interpret(const std::vector<Stat> &stats);
    void executeBlock(const std::vector<Stat> &stats, std::shared_ptr<Environment> environment);

    void resolve(const Expr &expr, size_t depth) {
        locals[&expr] = depth;
    }

    std::shared_ptr<Environment> global = std::make_shared<Environment>();
    std::shared_ptr<Environment> env = global;
    std::unordered_map<const Expr*, int> locals;

private:
    static bool isEqual(const Literal &left, const Literal &right);
    static bool isTruth(const Literal &right);
    static void checkNumberOperand(const Token &op, const Literal &operand);
    static void checkNumberOperand(const Token &op, const Literal &left, const Literal &right);

    void eval(const Stat &stat);
    Literal eval(const Expr &expr);
};

#endif