#include "KogClass.h"
#include "KogInstance.h"
#include "UserFunc.h"

Literal KogClass::call(Interpreter& interpreter, std::vector<Literal> arguments) {
    auto self = std::dynamic_pointer_cast<KogClass>(shared_from_this());
    auto instance = std::make_shared<KogInstance>(self);

    auto initializer = findMethod("construct");
    if (initializer) {
        initializer->bind(instance)->call(interpreter, arguments);
    }

    return instance;
}