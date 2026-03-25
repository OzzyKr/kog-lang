#ifndef KOG_LANG_ASTPRINTER_H
#define KOG_LANG_ASTPRINTER_H

#include <string>
#include <sstream>
#include "Expr.h"

template<typename... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<typename... Ts> overloaded(Ts...) -> overloaded<Ts...>;

inline std::string parant(const std::string& toParant) {
    return "(" + toParant + ")";
}

inline std::string print(const Expr& expr) {
    return std::visit(overloaded {
        [](const Assign& e) {
            return parant("assign " + e.name.lexeme + " " + print(*e.value));
        },
        [](const Binary& e) {
            return parant(e.op.lexeme + " " + print(*e.left) + " " + print(*e.right));
        },
        [](const Grouping& e) {
            return parant("group " + print(*e.expression));
        },
        [](const LiteralExp& e) {
            return std::visit(overloaded {
                [](const std::monostate&)                   { return std::string("nil"); },
                [](const std::string& v)                    { return v; },
                [](const bool& v)                           { return std::string(v ? "true" : "false"); },
                [](const double& v) {
                    std::ostringstream ss;
                    ss << v;
                    return ss.str();
                },
                [](const std::shared_ptr<Callable>&)        { return std::string("<callable>"); },
                [](const std::shared_ptr<KogInstance>&)      { return std::string("<instance>"); }
            }, e.value);
        },
        [](const Logical& e) {
            return parant(e.op.lexeme + " " + print(*e.left) + " " + print(*e.right));
        },
        [](const Call& e) {
            std::string result = "call " + print(*e.callee);
            for (const auto& arg : *e.args)
                result += " " + print(arg);
            return parant(result);
        },
        [](const Get& e) {
            return parant("get " + e.name.lexeme + " " + print(*e.object));
        },
        [](const Set& e) {
            return parant("set " + e.name.lexeme + " " + print(*e.object) + " " + print(*e.value));
        },
        [](const Unary& e) {
            return parant(e.op.lexeme + " " + print(*e.right));
        },
        [](const Variable& e) {
            return e.name.lexeme;
        },
        [](const This&) {
            return std::string("this");
        },
        [](const Super& e) {
            return parant("super " + e.methodName.lexeme);
        }
    }, expr);
}

#endif