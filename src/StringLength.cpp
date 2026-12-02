/**
 * @file StringLength.cpp
 * @brief Implementation of the mileage expression.
 */
#include "StringLength.h"

#include <cstdint>
#include <utility>

StringLength::StringLength(ExprPtr operand) : operand(std::move(operand)) {}

Value StringLength::interpret(Environment& env) const {
  const Value value = operand->interpret(env);
  return Value(static_cast<int64_t>(value.asString().size()));
}
