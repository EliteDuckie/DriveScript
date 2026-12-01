/**
 * @file Environment.cpp
 * @brief Implementation of Environment.
 */
#include "Environment.h"

#include <string>

#include "CalcError.h"
#include "Token.h"
#include "Value.h"

void Environment::define(const std::string& name, const Value& value,
                         TokenType type) {
  if (vars.count(name) > 0) {
    throw CalcError("Car Crash: Variable '" + name + "' is already declared");
  }

  bool typeMatches =
      (type == TokenType::IntType && value.getType() == ValueType::Int) ||
      (type == TokenType::BoolType && value.getType() == ValueType::Bool) ||
      (type == TokenType::StringType && value.getType() == ValueType::String);

  if (!typeMatches) {
    throw CalcError("Car Crash: Type mismatch in declaration of '" +
                    name + "'");
  }

  vars.emplace(name, value);
}

void Environment::assign(const std::string& name, const Value& value) {
  auto it = vars.find(name);
  if (it == vars.end()) {
    throw CalcError("Car Crash: Assignment to undeclared variable '" +
                    name + "'");
  }
  if (it->second.getType() != value.getType()) {
    throw CalcError("Car Crash: Type mismatch in assignment to '" +
                    name + "'");
  }
  it->second = value;
}

Value Environment::lookup(const std::string& name) const {
  auto it = vars.find(name);
  if (it == vars.end()) {
    throw CalcError("Car Crash: Undeclared variable '" + name + "'");
  }
  return it->second;
}
