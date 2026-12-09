/**
 * @file StringCharacter.cpp
 * @brief Implementation of the seat expression.
 */

#include "StringCharacter.h"

#include <cstdint>
#include <string>
#include <utility>

#include "DriveError.h"
#include "Environment.h"

StringCharacter::StringCharacter(const std::string& name, ExprPtr index)
    : name(name), index(std::move(index)) {}

Value StringCharacter::interpret(Environment& env) const {
  const Value value = env.lookup(name);
  const std::string& text = value.asString();
  const int64_t position = index->interpret(env).asInt();

  if (position < 0 || static_cast<uint64_t>(position) >= text.size()) {
    throw DriveError("Car Crash: seat index out of range for '" + name + "'");
  }

  return Value(text.substr(
      static_cast<std::string::size_type>(position), 1));
}
