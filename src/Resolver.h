#ifndef KOG_LANG_RESOLVER_H
#define KOG_LANG_RESOLVER_H

#include <map>
#include <string>
#include <vector>
#include "Expr.h"
#include "Stat.h"

class Interpreter;

class Resolver {
public:
    explicit Resolver(Interpreter& interpreter);

    void resolve(const std::vector<Stat>& statements);
    void resolve(const Stat& stat);
    void resolve(const Expr& expr);

private:
    enum class FuncType { NOFUNC, FUNCTIONREAL, METHOD, CONSTRUCTOR };
    enum class ClassType { NOCLASS, CLASS, SUPERFUL };

    Interpreter& interpreter;
    FuncType currentFunction = FuncType::NOFUNC;
    ClassType currentClass = ClassType::NOCLASS;
    std::vector<std::map<std::string, bool>> scopes;

    void beginScope();
    void endScope();
    void declare(const Token& name);
    void define(const Token& name);
    void resolveFunction(const Function& function, FuncType type);
    void resolveLocal(const Expr& expr, const Token& name) const;

    void resolveStatement(const Block& s);
    void resolveStatement(const If& s);
    void resolveStatement(const Print& s);
    void resolveStatement(const Expression& s);
    void resolveStatement(const Class& s);
    void resolveStatement(const Function& s);
    void resolveStatement(const Var& s);
    void resolveStatement(const While& s);
    void resolveStatement(const Return& s);

    void resolveExpression(const Expr&, const Variable& e) const;
    void resolveExpression(const Expr&, const This& e) const;
    void resolveExpression(const Expr&, const Assign& e);
    void resolveExpression(const Expr&, const Get& e);
    void resolveExpression(const Expr&, const Set& e);
    void resolveExpression(const Expr&, const Binary& e);
    void resolveExpression(const Expr&, const Grouping& e);
    void resolveExpression(const Expr&, const LiteralExp& e);
    void resolveExpression(const Expr&, const Logical& e);
    void resolveExpression(const Expr&, const Call& e);
    void resolveExpression(const Expr&, const Unary& e);
    void resolveExpression(const Expr&, const Super& e);
};

#endif