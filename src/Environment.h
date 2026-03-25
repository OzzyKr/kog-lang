#ifndef KOG_LANG_ENVIRONMENT_H
#define KOG_LANG_ENVIRONMENT_H
#include <map>
#include <memory>
#include "ErrorRep.h"
#include "Token.h"

class Environment {
public:
    std::shared_ptr<Environment> enclosing = nullptr;
    std::map<std::string, Literal> envs;

    Environment() = default;
    explicit Environment(std::shared_ptr<Environment> enclosing) : enclosing(std::move(enclosing)) {}

    void defineVar(const std::string &name, Literal value) {
        envs[name] = std::move(value);
    }

    Literal get(const Token &name) {
        auto it = envs.find(name.lexeme);
        if (it != envs.end()) return it->second;
        if (enclosing) return enclosing->get(name);
        throw kog::RuntimeError{name, "Undefined variable '" + name.lexeme + "'."};
    }

    void updateVar(const Token &name, const Literal &value) {
        auto it = envs.find(name.lexeme);
        if (it != envs.end()) { envs[name.lexeme] = value; return; }
        if (enclosing) { enclosing->updateVar(name, value); return; }
        throw kog::RuntimeError(name, "Undefined variable '" + name.lexeme + "'.");
    }

    Environment* ancestor(int distance) {
        Environment* env = this;
        for (int i = 0; i < distance; i++)
            env = env->enclosing.get();
        return env;
    }

    Literal getAt(int distance, const std::string& name) {
        return ancestor(distance)->envs[name];
    }

    void assignAt(int distance, const Token& name, const Literal& value) {
        ancestor(distance)->envs[name.lexeme] = value;
    }

};
#endif