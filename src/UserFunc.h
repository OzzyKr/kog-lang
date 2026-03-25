#ifndef KOG_LANG_USERFUNC_H
#define KOG_LANG_USERFUNC_H

#include "Callable.h"
#include "Environment.h"
#include "Stat.h"
#include "KogInstance.h"
#include "Interpreter.h"
#include "ReturnException.h"

class UserFunc : public Callable {
public:
    UserFunc(const Function& decl, std::shared_ptr<Environment> closure, bool isConstructor = false)
        : declaration(&decl), closure(std::move(closure)), isConstructor(isConstructor) {}

    int arity() override {
        return declaration->params.size();
    }

    Literal call(Interpreter& interpreter, std::vector<Literal> arguments) override {
        auto env = std::make_shared<Environment>(closure);
        for (int i = 0; i < static_cast<int>(declaration->params.size()); i++)
            env->defineVar(declaration->params[i].lexeme, arguments[i]);

        try {
            interpreter.executeBlock(*declaration->body, env);
        } catch (ReturnException& ret) {
            if (isConstructor) return closure->getAt(0, "this");
            return ret.value;
        }

        if (isConstructor) return closure->getAt(0, "this");
        return std::monostate{};
    }

    std::shared_ptr<UserFunc> bind(std::shared_ptr<KogInstance> instance) {
        auto env = std::make_shared<Environment>(closure);
        env->defineVar("this", std::move(instance));
        return std::make_shared<UserFunc>(*declaration, env, isConstructor);
    }

    [[nodiscard]] std::string stringify() const override {
        return "<fn " + declaration->name.lexeme + ">";
    }

private:
    const Function* declaration;
    std::shared_ptr<Environment> closure;
    bool isConstructor;
};

#endif