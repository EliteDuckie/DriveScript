/**
 * @file Environment.cpp
 * @brief Implementation of Environment.
 */
#include "Environment.h"

#include <string>
#include <utility>

#include "CalcError.h"
#include "Token.h"

void Environment::define(const std::string& name, int64_t value, TokenType type) {
  if (vars.count(name) > 0) {
    throw CalcError("Variable '" + name + "' is already declared");
  }
  //if (value not correct type)
    //throw CalcError
  vars[name] = std::make_pair(type, value);
}

void Environment::assign(const std::string& name, int64_t value) {
  auto it = vars.find(name);
  if (it == vars.end()) {
    throw CalcError("Assignment to undeclared variable '" + name + "'");
  }
  it->second.second = value;
}

int64_t Environment::lookup(const std::string& name) const {
  auto it = vars.find(name);
  if (it == vars.end()) {
    throw CalcError("Undeclared variable '" + name + "'");
  }
  return it->second.second;
}
