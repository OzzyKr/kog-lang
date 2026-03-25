#include "Interpreter.h"

#include <iostream>
#include <cmath>
#include <ctime>

#include "Callable.h"
#include "ErrorRep.h"
#include "KogFunc.h"
#include "KogClass.h"
#include "KogInstance.h"
#include "ReturnException.h"
#include "Stat.h"
#include "Stringify.h"
#include "UserFunc.h"

void Interpreter::eval(const Stat& stat) {
    std::visit(overloaded{
        [this](const Class& e) -> void {
            std::shared_ptr<KogClass> superClass = nullptr;
            if (e.superClass.has_value()) {
                Literal supVal = eval(e.superClass.value());
                auto superCallable = std::get<std::shared_ptr<Callable>>(supVal);
                superClass = std::dynamic_pointer_cast<KogClass>(superCallable);
                if (!superClass)
                    throw kog::RuntimeError{e.name, "Superclass is not a class"};
            }

            env->defineVar(e.name.lexeme, std::monostate{});

            if (superClass) {
                env = std::make_shared<Environment>(env);
                env->defineVar("super", std::static_pointer_cast<Callable>(superClass));
            }

            std::map<std::string, std::shared_ptr<UserFunc>> methods;
            for (const auto& method : *e.methods) {
                bool isConstr = (method.name.lexeme == "construct");
                methods[method.name.lexeme] = std::make_shared<UserFunc>(method, env, isConstr);
            }

            bool hasSuperClass = (superClass != nullptr);
            auto mClass = std::make_shared<KogClass>(e.name.lexeme, std::move(methods), std::move(superClass));

            if (hasSuperClass)
                env = env->enclosing;

            env->updateVar(e.name, std::static_pointer_cast<Callable>(mClass));
        },
        [this](const Print& e) -> void {
            std::cout << stringify(eval(*e.expression)) << "\n";
        },
        [this](const Expression& e) -> void {
            eval(*e.expression);
        },
        [this](const If& e) -> void {
            if (isTruth(eval(*e.condition)))
                eval(*e.thenBlock);
            else if (e.elseBlock.has_value())
                eval(*e.elseBlock.value());
        },
        [this](const Var& e) -> void {
            Literal val = e.initializer.has_value() ? eval(*e.initializer) : Literal{std::monostate{}};
            env->defineVar(e.name.lexeme, val);
        },
        [this](const Block& e) -> void {
            executeBlock(*e.statements, std::make_shared<Environment>(env));
        },
        [this](const While& e) -> void {
            while (isTruth(eval(*e.condition)))
                eval(*e.execBlock);
        },
        [this](const Function& e) -> void {
            env->defineVar(e.name.lexeme, std::make_shared<UserFunc>(e, env));
        },
        [this](const Return& e) -> void {
            Literal value = std::monostate{};
            if (e.value != nullptr)
                value = eval(*e.value);
            throw ReturnException{value};
        }
    }, stat);
}

Literal Interpreter::eval(const Expr& expr) {
    return std::visit(overloaded{
        [this, &expr](const This& e) -> Literal {
            auto it = locals.find(&expr);
            if (it != locals.end())
                return env->getAt(it->second, "this");
            return global->get(e.keyword);
        },
        [this](const Set& e) -> Literal {
            Literal obj = eval(*e.object);
            if (!std::holds_alternative<std::shared_ptr<KogInstance>>(obj))
                throw kog::RuntimeError{e.name, "Only instances can have fields."};

            Literal value = eval(*e.value);
            std::get<std::shared_ptr<KogInstance>>(obj)->set(e.name, value);
            return value;
        },
        [this](const Get& e) -> Literal {
            Literal obj = eval(*e.object);
            if (std::holds_alternative<std::shared_ptr<KogInstance>>(obj))
                return std::get<std::shared_ptr<KogInstance>>(obj)->get(e.name);
            throw kog::RuntimeError{e.name, "Only instances can have properties"};
        },
        [](const LiteralExp& e) -> Literal {
            return e.value;
        },
        [this](const Grouping& e) -> Literal {
            return eval(*e.expression);
        },
        [this](const Unary& e) -> Literal {
            Literal right = eval(*e.right);
            switch (e.op.type) {
                case TokenType::BANG:
                    return !isTruth(right);
                case TokenType::MINUS:
                    checkNumberOperand(e.op, right);
                    return -std::get<double>(right);
                default: break;
            }
            return std::monostate{};
        },
        [this](const Binary& e) -> Literal {
            Literal left = eval(*e.left);
            Literal right = eval(*e.right);
            switch (e.op.type) {
                case TokenType::MINUS:
                    checkNumberOperand(e.op, left, right);
                    return std::get<double>(left) - std::get<double>(right);
                case TokenType::PLUS:
                    if (std::holds_alternative<double>(left) && std::holds_alternative<double>(right))
                        return std::get<double>(left) + std::get<double>(right);
                    if (std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right))
                        return std::get<std::string>(left) + std::get<std::string>(right);
                    if (std::holds_alternative<std::string>(left) && std::holds_alternative<double>(right))
                        return std::get<std::string>(left) + stringify(std::get<double>(right));
                    if (std::holds_alternative<double>(left) && std::holds_alternative<std::string>(right))
                        return stringify(std::get<double>(left)) + std::get<std::string>(right);
                    throw kog::RuntimeError{e.op, "Cannot perform PLUS on operands"};
                case TokenType::STAR:
                    checkNumberOperand(e.op, left, right);
                    return std::get<double>(left) * std::get<double>(right);
                case TokenType::SLASH:
                    checkNumberOperand(e.op, left, right);
                    return std::get<double>(left) / std::get<double>(right);
                case TokenType::GREATER:
                    checkNumberOperand(e.op, left, right);
                    return std::get<double>(left) > std::get<double>(right);
                case TokenType::LESS:
                    checkNumberOperand(e.op, left, right);
                    return std::get<double>(left) < std::get<double>(right);
                case TokenType::GREATER_EQUAL:
                    checkNumberOperand(e.op, left, right);
                    return std::get<double>(left) >= std::get<double>(right);
                case TokenType::LESS_EQUAL:
                    checkNumberOperand(e.op, left, right);
                    return std::get<double>(left) <= std::get<double>(right);
                case TokenType::EQUAL_EQUAL: return isEqual(left, right);
                case TokenType::BANG_EQUAL:  return !isEqual(left, right);
                default: break;
            }
            return std::monostate{};
        },
        [this, &expr](const Variable& e) -> Literal {
            auto it = locals.find(&expr);
            if (it != locals.end())
                return env->getAt(it->second, e.name.lexeme);
            return global->get(e.name);
        },
        [this, &expr](const Assign& e) -> Literal {
            Literal val = eval(*e.value);
            auto it = locals.find(&expr);
            if (it != locals.end())
                env->assignAt(it->second, e.name, val);
            else
                global->updateVar(e.name, val);
            return val;
        },
        [this](const Logical& e) -> Literal {
            Literal left = eval(*e.left);
            if (e.op.type == TokenType::OR) {
                if (isTruth(left)) return left;
            } else {
                if (!isTruth(left)) return left;
            }
            return eval(*e.right);
        },
        [this](const Call& e) -> Literal {
            Literal callee = eval(*e.callee);
            std::vector<Literal> args;
            for (const auto& arg : *e.args)
                args.push_back(eval(arg));

            if (!std::holds_alternative<std::shared_ptr<Callable>>(callee))
                throw kog::RuntimeError{e.op, "Can only call functions and classes."};

            auto function = std::get<std::shared_ptr<Callable>>(callee);
            if (args.size() != static_cast<size_t>(function->arity()))
                throw kog::RuntimeError{e.op, "Argument count and parameter count must match."};

            return function->call(*this, args);
        },
        [this, &expr](const Super& e) -> Literal {
            int distance = locals[&expr];
            auto superCallable = std::get<std::shared_ptr<Callable>>(env->getAt(distance, "super"));
            auto superClass = std::dynamic_pointer_cast<KogClass>(superCallable);
            auto obj = std::get<std::shared_ptr<KogInstance>>(env->getAt(distance - 1, "this"));

            auto method = superClass->findMethod(e.methodName.lexeme);
            if (!method)
                throw kog::RuntimeError{e.methodName, "Method does not exist"};

            return method->bind(obj);
        }
    }, expr);
}

bool Interpreter::isEqual(const Literal& left, const Literal& right) {
    return left == right;
}

bool Interpreter::isTruth(const Literal& right) {
    if (std::holds_alternative<std::monostate>(right)) return false;
    if (std::holds_alternative<bool>(right)) return std::get<bool>(right);
    if (std::holds_alternative<double>(right)) return std::get<double>(right) != 0;
    return true;
}

void Interpreter::checkNumberOperand(const Token& op, const Literal& operand) {
    if (std::holds_alternative<double>(operand)) return;
    throw kog::RuntimeError{op, "Operand must be a number."};
}

void Interpreter::checkNumberOperand(const Token& op, const Literal& left, const Literal& right) {
    if (std::holds_alternative<double>(left) && std::holds_alternative<double>(right)) return;
    throw kog::RuntimeError{op, "Operands must be numbers."};
}

void Interpreter::interpret(const std::vector<Stat>& stats) {
    try {
        for (const auto& stat : stats)
            eval(stat);
    } catch (const kog::RuntimeError& e) {
        kog::report(e.token.line, " at '" + e.token.lexeme + "'", e.what());
    }
}

void Interpreter::executeBlock(const std::vector<Stat>& stats, std::shared_ptr<Environment> environment) {
    std::shared_ptr<Environment> prev = this->env;
    try {
        this->env = std::move(environment);
        for (const auto& stat : stats)
            eval(stat);
        this->env = prev;
    } catch (const kog::RuntimeError& e) {
        this->env = prev;
        kog::report(e.token.line, " at '" + e.token.lexeme + "'", e.what());
    } catch (const ReturnException&) {
        this->env = prev;
        throw;
    }
}

Interpreter::Interpreter() {
    global->defineVar("clock", std::make_shared<KogFunc>(
        [](Interpreter&, const std::vector<Literal>&) -> Literal {
            return static_cast<double>(time(nullptr));
        }, 0));

    global->defineVar("floor", std::make_shared<KogFunc>(
        [](Interpreter&, const std::vector<Literal>& args) -> Literal {
            return std::floor(std::get<double>(args[0]));
        }, 1));
}