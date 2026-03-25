#ifndef KOG_LANG_KOGCLASS_H
#define KOG_LANG_KOGCLASS_H

#include <string>
#include <map>
#include <memory>
#include "Callable.h"
#include "UserFunc.h"


class KogClass : public Callable {
public:
    const std::string name;
    const std::shared_ptr<KogClass> superClass;

    KogClass(std::string name, std::map<std::string, std::shared_ptr<UserFunc>> methods, std::shared_ptr<KogClass> superClass)
        : name{std::move(name)}, methods{std::move(methods)}, superClass{std::move(superClass)} {}

    std::shared_ptr<UserFunc> findMethod(const std::string& methodName) {
        auto it = methods.find(methodName);
        if (it != methods.end()) return it->second;
        if (superClass) return superClass->findMethod(methodName);
        return nullptr;
    }

    int arity() override {
        auto initializer = findMethod("construct");
        if (!initializer) return 0;
        return initializer->arity();
    }

    Literal call(Interpreter& interpreter, std::vector<Literal> arguments) override;

    [[nodiscard]] std::string stringify() const override {
        return name;
    }

private:
    std::map<std::string, std::shared_ptr<UserFunc>> methods;
};

#endif