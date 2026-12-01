/**
 * @file LogicalNot.cpp
 * @brief Implementation of LogicalNot.
 */
#include "LogicalNot.h"

#include <utility>

LogicalNot::LogicalNot(ExprPtr e) : operand(std::move(e)) {}

Value LogicalNot::interpret(Environment& env) const {
  return Value(!operand->interpret(env).asBool());
}
