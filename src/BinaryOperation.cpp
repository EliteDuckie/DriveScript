/**
 * @file BinaryOperation.cpp
 * @brief Implementation of BinaryOperation.
 */
#include "BinaryOperation.h"

#include <cstdint>
#include <string>
#include <utility>

#include "DriveError.h"
#include "Token.h"
#include "Value.h"

BinaryOperation::BinaryOperation(ExprPtr l, TokenType o, ExprPtr r)
    : left(std::move(l)), op(o), right(std::move(r)) {}

Value BinaryOperation::interpret(Environment& env) const {
  // Short-circuit logical operators before evaluating the right side
  if (op == TokenType::And) {
    if (!left->interpret(env).asBool()) {
      return Value(false);
    }
    return Value(right->interpret(env).asBool());
  }
  if (op == TokenType::Or) {
    if (left->interpret(env).asBool()) {
      return Value(true);
    }
    return Value(right->interpret(env).asBool());
  }

  Value a = left->interpret(env);
  Value b = right->interpret(env);

  switch (op) {
    case TokenType::Plus:
      // If either operand is a string, convert both via toString() to support
      // concatenating strings with ints/booleans (e.g. num accelerate " Odd").
      if (a.getType() == ValueType::String ||
          b.getType() == ValueType::String) {
        return Value(a.toString() + b.toString());
      }
      return Value(a.asInt() + b.asInt());

    case TokenType::Minus:
      return Value(a.asInt() - b.asInt());

    case TokenType::Multiply:
      return Value(a.asInt() * b.asInt());

    case TokenType::Divide: {
      int64_t divisor = b.asInt();
      if (divisor == 0) {
        throw DriveError("Car Crash: Division by zero");
      }
      return Value(a.asInt() / divisor);
    }

    case TokenType::Modulo: {
      int64_t divisor = b.asInt();
      if (divisor == 0) {
        throw DriveError("Car Crash: Modulo by zero");
      }
      return Value(a.asInt() % divisor);
    }

    case TokenType::EqualEqual:
    case TokenType::NotEqual: {
      // Equality requires matching runtime types, then dispatches by active
      // ValueType to compare the underlying int, bool, or string values.
      if (a.getType() != b.getType()) {
        throw DriveError("Car Crash: Cannot compare values of different types");
      }
      bool eq = false;
      if (a.getType() == ValueType::Int) {
        eq = (a.asInt() == b.asInt());
      } else if (a.getType() == ValueType::Bool) {
        eq = (a.asBool() == b.asBool());
      } else {
        eq = (a.asString() == b.asString());
      }
      return Value(op == TokenType::EqualEqual ? eq : !eq);
    }

    case TokenType::Less:
      return Value(a.asInt() < b.asInt());
    case TokenType::Greater:
      return Value(a.asInt() > b.asInt());
    case TokenType::LessEqual:
      return Value(a.asInt() <= b.asInt());
    case TokenType::GreaterEqual:
      return Value(a.asInt() >= b.asInt());

    default:
      throw DriveError(std::string("Car Crash: Unknown operator"));
  }
}
