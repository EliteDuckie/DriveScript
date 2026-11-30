/**
 * @file Negation.cpp
 * @brief Implementation of Negation.
 */
#include "Negation.h"

#include <utility>

Negation::Negation(ExprPtr e) : operand(std::move(e)) {}

int64_t Negation::interpret(Environment& env) const {
  return -operand->interpret(env);
}
