#ifndef KOG_LANG_STRINGIFY_H
#define KOG_LANG_STRINGIFY_H

#include <sstream>
#include <string>

#include "Token.h"

inline std::string stringify(const Literal &val) {
    return std::visit([](const auto& v) -> std::string {
        using T = std::decay_t<decltype(v)>;
        if      constexpr (std::is_same_v<T, std::monostate>)               return "nil";
        else if constexpr (std::is_same_v<T, bool>)                         return v ? "true" : "false";
        else if constexpr (std::is_same_v<T, std::string>)                  return v;
        else if constexpr (std::is_same_v<T, double>) {
            std::ostringstream ss;
            ss << v;
            return ss.str();
        }
        else if constexpr (std::is_same_v<T, std::shared_ptr<Callable>>)    return v->stringify();
        else if constexpr (std::is_same_v<T, std::shared_ptr<KogInstance>>) return v->stringify();
        return "";
    }, val);
}

#endif