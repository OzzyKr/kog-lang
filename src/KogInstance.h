#ifndef KOG_LANG_KOGINSTANCE_H
#define KOG_LANG_KOGINSTANCE_H

#include <map>
#include <memory>
#include <string>
#include "Token.h"
#include "ErrorRep.h"

class KogClass;

class KogInstance : public std::enable_shared_from_this<KogInstance> {
public:
    explicit KogInstance(std::shared_ptr<KogClass> mClass)
        : mClass{std::move(mClass)} {}

    Literal get(const Token& name);

    void set(const Token& name, const Literal& value) {
        fields[name.lexeme] = value;
    }

    [[nodiscard]] std::string stringify() const;
    std::shared_ptr<KogClass> mClass;

private:
    std::map<std::string, Literal> fields;
};

#endif