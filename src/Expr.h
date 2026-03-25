#ifndef KOG_LANG_EXPR_H
#define KOG_LANG_EXPR_H

#include <string>
#include <variant>
#include <optional>
#include <memory>
#include <vector>
#include "Token.h"

struct Assign;
struct Binary;
struct Grouping;
struct LiteralExp;
struct Logical;
struct Call;
struct Get;
struct Set;
struct Unary;
struct Variable;
struct This;
struct Super;
using Expr = std::variant<Assign, Binary, Grouping, LiteralExp, Logical, Call, Get, Set, Unary, Variable, This, Super>;

struct Assign {
  Token name;
  std::unique_ptr<Expr> value;

  Assign(Token name, std::unique_ptr<Expr> value)
    : name{std::move(name)}, value{std::move(value)} {}
};

struct Binary {
  std::unique_ptr<Expr> left;
  Token op;
  std::unique_ptr<Expr> right;

  Binary(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right)
    : left{std::move(left)}, op{std::move(op)}, right{std::move(right)} {}
};

struct Grouping {
  std::unique_ptr<Expr> expression;

  Grouping(std::unique_ptr<Expr> expression)
    : expression{std::move(expression)} {}
};

struct LiteralExp {
  Literal value;

  LiteralExp(Literal value)
    : value{std::move(value)} {}
};

struct Logical {
  std::unique_ptr<Expr> left;
  Token op;
  std::unique_ptr<Expr> right;

  Logical(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right)
    : left{std::move(left)}, op{std::move(op)}, right{std::move(right)} {}
};

struct Call {
  std::unique_ptr<Expr> callee;
  Token op;
  std::unique_ptr<std::vector<Expr>> args;

  Call(std::unique_ptr<Expr> callee, Token op, std::unique_ptr<std::vector<Expr>> args)
    : callee{std::move(callee)}, op{std::move(op)}, args{std::move(args)} {}
};

struct Get {
  std::unique_ptr<Expr> object;
  Token name;

  Get(std::unique_ptr<Expr> object, Token name)
    : object{std::move(object)}, name{std::move(name)} {}
};

struct Set {
  std::unique_ptr<Expr> object;
  Token name;
  std::unique_ptr<Expr> value;

  Set(std::unique_ptr<Expr> object, Token name, std::unique_ptr<Expr> value)
    : object{std::move(object)}, name{std::move(name)}, value{std::move(value)} {}
};

struct Unary {
  Token op;
  std::unique_ptr<Expr> right;

  Unary(Token op, std::unique_ptr<Expr> right)
    : op{std::move(op)}, right{std::move(right)} {}
};

struct Variable {
  Token name;

  Variable(Token name)
    : name{std::move(name)} {}
};
struct This {
  Token keyword;

  This(Token keyword)
      : keyword{std::move(keyword)} {}
};

struct Super {
  Token keyword;
  Token methodName;

  Super(Token keyword, Token methodName)
      : keyword{std::move(keyword)}, methodName {std::move(methodName)} {}
};

#endif // KOG_LANG_EXPR_H
