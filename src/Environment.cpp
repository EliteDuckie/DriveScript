/**
 * @file Environment.cpp
 * @brief Implementation of Environment.
 */
#include "Environment.h"

#include <string>

#include "DriveError.h"
#include "Token.h"
#include "Value.h"

Environment::Environment(Environment* enclosing) : parent(enclosing) {}

void Environment::define(const std::string& name, const Value& value,
                         TokenType type) {
  if (vars.count(name) > 0) {
    throw DriveError("Car Crash: Variable '" + name + "' is already declared");
  }

  bool typeMatches =
      (type == TokenType::IntType && value.getType() == ValueType::Int) ||
      (type == TokenType::BoolType && value.getType() == ValueType::Bool) ||
      (type == TokenType::StringType && value.getType() == ValueType::String);

  if (!typeMatches) {
    throw DriveError("Car Crash: Type mismatch in declaration of '" +
                    name + "'");
  }

  vars.emplace(name, value);
}

void Environment::assign(const std::string& name, const Value& value) {
  auto it = vars.find(name);
  if (it != vars.end()) {
    if (it->second.getType() != value.getType()) {
      throw DriveError("Car Crash: Type mismatch in assignment to '" +
                      name + "'");
    }
    it->second = value;
    return;
  }
  // Walk up the enclosing parent chain until the owning scope is found.
  if (parent != nullptr) {
    parent->assign(name, value);
    return;
  }
  throw DriveError("Car Crash: Assignment to undeclared variable '" +
                  name + "'");
}

Value Environment::lookup(const std::string& name) const {
  auto it = vars.find(name);
  if (it != vars.end()) {
    return it->second;
  }
  // Not declared locally; search enclosing scopes up to the global frame.
  if (parent != nullptr) {
    return parent->lookup(name);
  }
  throw DriveError("Car Crash: Undeclared variable '" + name + "'");
}

void Environment::defineFunction(const std::string& name,
                                 const FunctionDef* fn) {
  if (functions.count(name) > 0) {
    throw DriveError("Car Crash: Function '" + name + "' is already defined");
  }
  functions[name] = fn;
}

const FunctionDef* Environment::getFunction(const std::string& name) const {
  auto it = functions.find(name);
  if (it != functions.end()) {
    return it->second;
  }
  // Walk up the parent chain so inner blocks and calls can resolve outer fns.
  if (parent != nullptr) {
    return parent->getFunction(name);
  }
  throw DriveError("Car Crash: Undefined function '" + name + "'");
}

Environment* Environment::getFunctionScope(const std::string& name) {
  if (functions.count(name) > 0) {
    return this;
  }
  // Recursively locate the defining scope to preserve lexical scoping on call.
  if (parent != nullptr) {
    return parent->getFunctionScope(name);
  }
  throw DriveError("Car Crash: Undefined function '" + name + "'");
}
