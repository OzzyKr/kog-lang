#ifndef KOG_LANG_KOGFUNC_H
#define KOG_LANG_KOGFUNC_H

#include <functional>
#include "Callable.h"

class KogFunc : public Callable {
public:
    KogFunc(std::function<Literal(Interpreter&, std::vector<Literal>)> storedFunc, int arity)
        : storedFunc(std::move(storedFunc)), arity_(arity) {}

    Literal call(Interpreter& interpreter, std::vector<Literal> arguments) override {
        return storedFunc(interpreter, arguments);
    }

    int arity() override {
        return arity_;
    }

    [[nodiscard]] std::string stringify() const override {
        return "<native function>";
    }

private:
    std::function<Literal(Interpreter&, std::vector<Literal>)> storedFunc;
    int arity_;
};

#endif