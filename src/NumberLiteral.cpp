/**
 * @file NumberLiteral.cpp
 * @brief Implementation of NumberLiteral.
 */
#include "NumberLiteral.h"

NumberLiteral::NumberLiteral(int64_t v) : value(v) {}

Value NumberLiteral::interpret(Environment&) const {
  return Value(value);
}
