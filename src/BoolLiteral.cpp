/**
 * @file BoolLiteral.cpp
 * @brief Implementation of BoolLiteral.
 */
#include "BoolLiteral.h"

BoolLiteral::BoolLiteral(bool v) : value(v) {}

Value BoolLiteral::interpret(Environment&) const {
  return Value(value);
}
