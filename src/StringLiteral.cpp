/**
 * @file StringLiteral.cpp
 * @brief Implementation of StringLiteral.
 */
#include "StringLiteral.h"

#include <string>

StringLiteral::StringLiteral(const std::string& v) : value(v) {}

Value StringLiteral::interpret(Environment&) const {
  return Value(value);
}
