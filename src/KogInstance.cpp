#include "KogInstance.h"
#include "KogClass.h"
#include "UserFunc.h"

Literal KogInstance::get(const Token& name) {
    auto it = fields.find(name.lexeme);
    if (it != fields.end()) return it->second;

    auto method = mClass->findMethod(name.lexeme);
    if (method) {
        return std::static_pointer_cast<Callable>(method->bind(shared_from_this()));
    }

    throw kog::RuntimeError{name, "Undefined property '" + name.lexeme + "'."};
}

std::string KogInstance::stringify() const {
    return mClass->name + " instance";
}