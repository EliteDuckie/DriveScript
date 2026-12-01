/**
 * @file Negation.cpp
 * @brief Implementation of Negation.
 */
#include "Negation.h"

#include <utility>

Negation::Negation(ExprPtr e) : operand(std::move(e)) {}

Value Negation::interpret(Environment& env) const {
  return Value(-operand->interpret(env).asInt());
}
