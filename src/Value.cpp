/**
 * @file Value.cpp
 * @brief Implementation of Value.
 */
#include "Value.h"

#include <string>

#include "DriveError.h"

Value::Value(int64_t v)
    : type(ValueType::Int), intVal(v), boolVal(false), strVal() {}

Value::Value(bool v)
    : type(ValueType::Bool), intVal(0), boolVal(v), strVal() {}

Value::Value(const std::string& v)
    : type(ValueType::String), intVal(0), boolVal(false), strVal(v) {}

ValueType Value::getType() const {
  return type;
}

int64_t Value::asInt() const {
  if (type != ValueType::Int) {
    throw DriveError("Car Crash: Type error: expected a 'car' (integer)");
  }
  return intVal;
}

bool Value::asBool() const {
  if (type != ValueType::Bool) {
    throw DriveError("Car Crash: Type error: expected a 'bus' (boolean)");
  }
  return boolVal;
}

const std::string& Value::asString() const {
  if (type != ValueType::String) {
    throw DriveError("Car Crash: Type error: expected a 'train' (string)");
  }
  return strVal;
}

std::string Value::toString() const {
  if (type == ValueType::Int) {
    return std::to_string(intVal);
  }
  if (type == ValueType::Bool) {
    return boolVal ? "green-light" : "red-light";
  }
  return strVal;
}
