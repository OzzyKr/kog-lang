#ifndef KOG_LANG_CALLABLE_H
#define KOG_LANG_CALLABLE_H
#include "Token.h"

class Interpreter;
class Callable : public std::enable_shared_from_this<Callable>{
    public:
        virtual int arity() = 0;
        virtual Literal call(Interpreter& interpreter, std::vector<Literal> arguments) = 0;
        virtual ~Callable() = default;
        virtual std::string stringify() const = 0;
    };
#endif //KOG_LANG_CALLABLE_H