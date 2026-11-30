/**
 * @file NumberLiteral.cpp
 * @brief Implementation of NumberLiteral.
 */
#include "NumberLiteral.h"

NumberLiteral::NumberLiteral(int64_t v) : value(v) {}

int64_t NumberLiteral::interpret(Environment&) const {
  return value;
}
