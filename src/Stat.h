#ifndef KOG_LANG_STAT_H
#define KOG_LANG_STAT_H

#include <string>
#include <variant>
#include <optional>
#include <memory>
#include <vector>

#include "Expr.h"
#include "Token.h"

struct Block;
struct If;
struct Print;
struct Class;
struct Expression;
struct Function;
struct Return;
struct Var;
struct While;

using Stat = std::variant<Block, If, Print, Class, Expression, Function, Return, Var, While>;


struct Block {
      std::unique_ptr<std::vector<Stat>> statements;

         explicit Block(std::vector<Stat> statements) :
             statements{std::make_unique<std::vector<Stat>>(std::move(statements))} {}
};
struct If {
  std::unique_ptr<Expr> condition;
  std::unique_ptr<Stat> thenBlock;
  std::optional<std::unique_ptr<Stat>> elseBlock;

  If(std::unique_ptr<Expr> condition, std::unique_ptr<Stat> thenBlock, std::optional<std::unique_ptr<Stat>> elseBlock)
    : condition{std::move(condition)}, thenBlock{std::move(thenBlock)}, elseBlock{std::move(elseBlock)} {}
};

struct Print {
  std::unique_ptr<Expr> expression;

  Print(std::unique_ptr<Expr> expression)
    : expression{std::move(expression)} {}
};

struct Class {
  Token name;
  std::unique_ptr<std::vector<Function>> methods;
  std::optional<Expr> superClass;

  Class(Token name, std::unique_ptr<std::vector<Function>> methods, std::optional<Expr> superClass)
    : name{std::move(name)}, methods{std::move(methods)}, superClass {std::move(superClass)} {}
};

struct Expression {
  std::unique_ptr<Expr> expression;

  Expression(std::unique_ptr<Expr> expression)
    : expression{std::move(expression)} {}
};

struct Function {
  Token name;
  std::vector<Token> params;
  std::unique_ptr<std::vector<Stat>> body;

  Function(Token name, std::vector<Token> params, std::unique_ptr<std::vector<Stat>> body)
    : name{std::move(name)}, params{std::move(params)}, body{std::move(body)} {}
};

struct Return {
  Token key;
  std::unique_ptr<Expr> value;

  Return(Token key, std::unique_ptr<Expr> value)
    : key{std::move(key)}, value{std::move(value)} {}
};

struct Var {
  Token name;
  std::optional<Expr> initializer;

  Var(Token name, std::optional<Expr> initializer)
    : name{std::move(name)}, initializer{std::move(initializer)} {}
};

struct While {
  std::unique_ptr<Expr> condition;
  std::unique_ptr<Stat> execBlock;

  While(std::unique_ptr<Expr> condition, std::unique_ptr<Stat> execBlock)
    : condition{std::move(condition)}, execBlock{std::move(execBlock)} {}
};

#endif // KOG_LANG_STAT_H
