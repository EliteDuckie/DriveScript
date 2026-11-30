/**
 * @file Environment.h
 * @brief Variable bindings: the "context" of the Interpreter pattern.
 */
#ifndef ENVIRONMENT_H_INCLUDED
#define ENVIRONMENT_H_INCLUDED

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include "Token.h"

/**
 * @brief Holds the variables of a running Calc program.
 *
 * Every interpret() and execute() call receives an Environment, so any AST
 * node can read or change variables. This is the Context role in the
 * Interpreter pattern.
 *
 * Calc has no functions or blocks, so a single flat table of variables is
 * enough. Your language will need more: think about what each function call
 * needs, and how a variable inside a function relates to one with the same
 * name outside it.
 */
class Environment {
 public:
  /**
   * @brief Creates a new variable.
   * @param name  Variable name.
   * @param value Initial value.
   * @param type Variable type.
   * @throws CalcError if the name is already declared.
   * @throws CalcError if the value doesn't match the type.
   */
  void define(const std::string& name, int64_t value, TokenType type);

  /**
   * @brief Changes an existing variable.
   * @param name  Variable name.
   * @param value New value.
   * @throws CalcError if the variable is not declared.
   */
  void assign(const std::string& name, int64_t value);

  /**
   * @brief Looks up a variable.
   * @param name Variable name.
   * @return The variable's current value.
   * @throws CalcError if the variable is not declared.
   */
  int64_t lookup(const std::string& name) const;

 private:
  // std::map<std::string, int64_t> vars;  ///< variable name to value
  std::map<std::string, std::pair<TokenType, int64_t>> vars;   ///< variable name to type-value pair

  //must change map to accomodate string, bool, or int.
};

#endif  // ENVIRONMENT_H_INCLUDED
