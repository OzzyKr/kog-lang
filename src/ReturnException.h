#ifndef KOG_LANG_RETURNEXCEPTION_H
#define KOG_LANG_RETURNEXCEPTION_H

#include "Token.h"

class ReturnException {
public:
    Literal value;
    explicit ReturnException(Literal value) : value(std::move(value)) {}
};

#endif