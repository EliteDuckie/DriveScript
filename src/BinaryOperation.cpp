/**
 * @file BinaryOperation.cpp
 * @brief Implementation of BinaryOperation.
 */
#include "BinaryOperation.h"

#include <string>
#include <utility>

#include "CalcError.h"
#include "Token.h"

BinaryOperation::BinaryOperation(ExprPtr l, TokenType o, ExprPtr r)
    : left(std::move(l)), op(o), right(std::move(r)) {}

int64_t BinaryOperation::interpret(Environment& env) const {
  int64_t a = left->interpret(env);
  int64_t b = right->interpret(env);
  

  switch (op) {
    case TokenType::Plus: return a + b;
    case TokenType::Minus: return a - b;
    case TokenType::Multiply: return a * b;
    case TokenType::Divide:
      if (b == 0) {
        throw CalcError("Division by zero");
      }
      return a / b;
    default:
      throw CalcError(std::string("Unknown operator"));
  }
}
