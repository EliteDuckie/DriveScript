/**
 * @file Environment.h
 * @brief Variable bindings: the "context" of the Interpreter pattern.
 */
#ifndef ENVIRONMENT_H_INCLUDED
#define ENVIRONMENT_H_INCLUDED

#include <map>
#include <string>

#include "Token.h"
#include "Value.h"

/**
 * @brief Holds the variables of a running DriveScript program.
 *
 * Every interpret() and execute() call receives an Environment, so any AST
 * node can read or change variables. This is the Context role in the
 * Interpreter pattern.
 */
class Environment {
 public:
  /**
   * @brief Creates a new variable with type checking.
   * @param name  Variable name.
   * @param value Initial value.
   * @param type  Declared variable type token (car, bus, or train).
   * @throws CalcError if the name is already declared or types do not match.
   */
  void define(const std::string& name, const Value& value, TokenType type);

  /**
   * @brief Changes an existing variable while preserving its declared type.
   * @param name  Variable name.
   * @param value New value.
   * @throws CalcError if undeclared or if the new value's type does not match.
   */
  void assign(const std::string& name, const Value& value);

  /**
   * @brief Looks up a variable.
   * @param name Variable name.
   * @return The variable's current value.
   * @throws CalcError if the variable is not declared.
   */
  Value lookup(const std::string& name) const;

 private:
  std::map<std::string, Value> vars;  ///< variable name to typed value
};

#endif  // ENVIRONMENT_H_INCLUDED
