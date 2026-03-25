#include "Resolver.h"
#include "Interpreter.h"

Resolver::Resolver(Interpreter& interpreter) : interpreter(interpreter) {}

void Resolver::beginScope() { scopes.emplace_back(); }
void Resolver::endScope()   { scopes.pop_back(); }

void Resolver::resolve(const std::vector<Stat>& statements) {
    for (const Stat& stat : statements)
        resolve(stat);
}

void Resolver::resolve(const Stat& stat) {
    std::visit([this](const auto& s) { resolveStatement(s); }, stat);
}

void Resolver::resolve(const Expr& expr) {
    std::visit([this, &expr](const auto& e) {
        resolveExpression(expr, e);
    }, expr);
}

void Resolver::resolveStatement(const Block& s) {
    beginScope();
    resolve(*s.statements);
    endScope();
}

void Resolver::resolveStatement(const If& s) {
    resolve(*s.condition);
    resolve(*s.thenBlock);
    if (s.elseBlock.has_value())
        resolve(*s.elseBlock.value());
}

void Resolver::resolveStatement(const Print& s) {
    resolve(*s.expression);
}

void Resolver::resolveStatement(const Expression& s) {
    resolve(*s.expression);
}

void Resolver::resolveStatement(const Class& s) {
    ClassType enclosingClass = currentClass;
    currentClass = ClassType::CLASS;
    declare(s.name);
    define(s.name);

    if (s.superClass.has_value() &&
        s.name.lexeme == std::get<Variable>(s.superClass.value()).name.lexeme) {
        kog::report(s.name.line, s.name.lexeme, "A class cannot inherit from itself");
    }

    if (s.superClass.has_value()) {
        currentClass = ClassType::SUPERFUL;
        resolve(s.superClass.value());
        beginScope();
        scopes.back()["super"] = true;
    }

    beginScope();
    scopes.back()["this"] = true;

    for (const auto& method : *s.methods) {
        FuncType declaration = FuncType::METHOD;
        if (method.name.lexeme == "construct")
            declaration = FuncType::CONSTRUCTOR;
        resolveFunction(method, declaration);
    }

    endScope();
    if (s.superClass.has_value())
        endScope();

    currentClass = enclosingClass;
}

void Resolver::resolveFunction(const Function& function, FuncType type) {
    FuncType enc = currentFunction;
    currentFunction = type;

    beginScope();
    for (const auto& param : function.params) {
        declare(param);
        define(param);
    }
    resolve(*function.body);
    endScope();

    currentFunction = enc;
}

void Resolver::resolveStatement(const Function& s) {
    declare(s.name);
    define(s.name);
    resolveFunction(s, FuncType::FUNCTIONREAL);
}

void Resolver::resolveStatement(const Var& s) {
    declare(s.name);
    if (s.initializer.has_value())
        resolve(s.initializer.value());
    define(s.name);
}

void Resolver::resolveStatement(const While& s) {
    resolve(*s.condition);
    resolve(*s.execBlock);
}

void Resolver::resolveStatement(const Return& s) {
    if (currentFunction == FuncType::NOFUNC) {
        kog::report(s.key.line, s.key.lexeme, "Can't return from top-level code.");
        return;
    }
    if (s.value != nullptr) {
        if (currentFunction == FuncType::CONSTRUCTOR) {
            kog::report(s.key.line, s.key.lexeme, "Can't return a value from a constructor.");
            return;
        }
        resolve(*s.value);
    }
}

void Resolver::resolveLocal(const Expr& e, const Token& name) const {
    for (int i = static_cast<int>(scopes.size()) - 1; i >= 0; --i) {
        if (scopes[i].contains(name.lexeme)) {
            interpreter.resolve(e, static_cast<int>(scopes.size()) - 1 - i);
            return;
        }
    }
}

void Resolver::resolveExpression(const Expr& owner, const Variable& e) const {
    if (!scopes.empty() && scopes.back().contains(e.name.lexeme) && !scopes.back().at(e.name.lexeme)) {
        kog::report(e.name.line, " at '" + e.name.lexeme + "'", "Can't read local variable at its own initialiser");
        return;
    }
    resolveLocal(owner, e.name);
}

void Resolver::resolveExpression(const Expr& owner, const This& e) const {
    if (currentClass == ClassType::NOCLASS) {
        kog::report(e.keyword.line, e.keyword.lexeme, "Can't use 'this' outside of a class.");
        return;
    }
    resolveLocal(owner, e.keyword);
}

void Resolver::resolveExpression(const Expr& owner, const Assign& e) {
    resolve(*e.value);
    resolveLocal(owner, e.name);
}

void Resolver::resolveExpression(const Expr& owner, const Binary& e) {
    resolve(*e.left);
    resolve(*e.right);
}

void Resolver::resolveExpression(const Expr& owner, const Grouping& e) {
    resolve(*e.expression);
}

void Resolver::resolveExpression(const Expr& owner, const LiteralExp&) {}

void Resolver::resolveExpression(const Expr& owner, const Logical& e) {
    resolve(*e.left);
    resolve(*e.right);
}

void Resolver::resolveExpression(const Expr& owner, const Get& e) {
    resolve(*e.object);
}

void Resolver::resolveExpression(const Expr& owner, const Set& e) {
    resolve(*e.value);
    resolve(*e.object);
}

void Resolver::resolveExpression(const Expr& owner, const Call& e) {
    resolve(*e.callee);
    for (const auto& arg : *e.args)
        resolve(arg);
}

void Resolver::resolveExpression(const Expr& owner, const Unary& e) {
    resolve(*e.right);
}

void Resolver::resolveExpression(const Expr& owner, const Super& e) {
    if (currentClass == ClassType::NOCLASS)
        kog::error(e.keyword.line, "Can't use 'super' outside of a class.");
    else if (currentClass != ClassType::SUPERFUL)
        kog::error(e.keyword.line, "Can't use 'super' in a class with no superclass.");
    resolveLocal(owner, e.keyword);
}

void Resolver::declare(const Token& name) {
    if (scopes.empty()) return;
    auto& scope = scopes.back();
    if (scope.contains(name.lexeme)) {
        kog::report(name.line, " at '" + name.lexeme + "'", "Already a variable with the same name in the same scope.");
        return;
    }
    scope[name.lexeme] = false;
}

void Resolver::define(const Token& name) {
    if (scopes.empty()) return;
    scopes.back()[name.lexeme] = true;
}