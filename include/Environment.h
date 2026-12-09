/**
 * @file Environment.h
 * @brief Variable and function bindings: the "context" of the Interpreter
 *        pattern.
 */
#ifndef ENVIRONMENT_H_INCLUDED
#define ENVIRONMENT_H_INCLUDED

#include <map>
#include <string>

#include "Token.h"
#include "Value.h"

class FunctionDef;

/**
 * @brief Holds the variables and functions of a running DriveScript scope.
 *
 * Every interpret() and execute() call receives an Environment, so any AST
 * node can read or change bindings. This is the Context role in the
 * Interpreter pattern.
 *
 * Environments form a parent-linked chain to support nested block scopes and
 * isolated function call frames. Declarations bind in the current scope only,
 * while variable lookup, assignment, and function lookup walk up the enclosing
 * parent chain.
 */
class Environment {
 public:
  /**
   * @brief Creates a new scope environment.
   * @param enclosing Optional enclosing parent scope (nullptr for global).
   */
  explicit Environment(Environment* enclosing = nullptr);

  /**
   * @brief Creates a new variable in the current local scope with type check.
   * @param name  Variable name.
   * @param value Initial value.
   * @param type  Declared variable type token (car, bus, or train).
   * @throws DriveError if the name is already declared in the current scope
   *         or if the value's type does not match @p type.
   */
  void define(const std::string& name, const Value& value, TokenType type);

  /**
   * @brief Changes an existing variable while preserving its declared type,
   *        searching enclosing scopes if needed.
   * @param name  Variable name.
   * @param value New value.
   * @throws DriveError if undeclared in any enclosing scope or if the new
   *         value's type does not match.
   */
  void assign(const std::string& name, const Value& value);

  /**
   * @brief Looks up a variable, walking up the parent scope chain if needed.
   * @param name Variable name.
   * @return The variable's current typed Value.
   * @throws DriveError if the variable is not declared in any enclosing scope.
   */
  Value lookup(const std::string& name) const;

  /**
   * @brief Registers a function definition in the current scope.
   * @param name Function name.
   * @param fn   Non-owning pointer to the FunctionDef AST node.
   * @throws DriveError if a function with this name is already defined in the
   *         current scope.
   */
  void defineFunction(const std::string& name, const FunctionDef* fn);

  /**
   * @brief Looks up a function by name, walking up the parent scope chain.
   * @param name Function name.
   * @return Non-owning pointer to the FunctionDef AST node.
   * @throws DriveError if no matching function is defined in any enclosing
   *         scope.
   */
  const FunctionDef* getFunction(const std::string& name) const;

  /**
   * @brief Finds the defining scope of a function for lexical scoping.
   *
   * FunctionCall parents each call frame to this scope so recursive calls
   * access globals and peer functions without sharing caller local variables.
   *
   * @param name Function name.
   * @return Pointer to the Environment where the function was defined.
   * @throws DriveError if no matching function is defined in any enclosing
   *         scope.
   */
  Environment* getFunctionScope(const std::string& name);

 private:
  Environment* parent;                                  ///< enclosing scope
  std::map<std::string, Value> vars;                    ///< variable bindings
  std::map<std::string, const FunctionDef*> functions;  ///< function bindings
};

#endif  // ENVIRONMENT_H_INCLUDED
