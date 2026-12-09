/**
 * @file FunctionDef.h
 * @brief AST node for defining a DriveScript function (mechanic).
 */
#ifndef FUNCTION_DEF_H_INCLUDED
#define FUNCTION_DEF_H_INCLUDED

#include <string>
#include <vector>

#include "Statement.h"
#include "Token.h"

/** @brief A single formal parameter in a function signature. */
struct Parameter {
  TokenType type;    ///< declared parameter type (car, bus, or train)
  std::string name;  ///< parameter identifier
};

/**
 * @brief Function definition: <tt>mechanic name(params) { ... }</tt>.
 *        Grammar: @c function_def
 *
 * Executing a FunctionDef registers a non-owning pointer to this AST node in
 * the active Environment so later FunctionCall nodes can invoke it.
 */
class FunctionDef : public Statement {
 public:
  /**
   * @brief Creates a function definition.
   * @param fnName Function name.
   * @param fnParams Formal parameters in declaration order.
   * @param fnBody Statements forming the function body.
   */
  FunctionDef(const std::string& fnName, std::vector<Parameter> fnParams,
              std::vector<StmtPtr> fnBody);

  /**
   * @brief Registers this function in the given environment.
   * @param env The environment in which the function is defined.
   * @throws DriveError if a function with the same name is already defined
   *         in the current scope.
   */
  void execute(Environment& env) const override;

  /**
   * @brief Returns the function's name.
   * @return The function identifier.
   */
  const std::string& getName() const;

  /**
   * @brief Returns the function's formal parameter list.
   * @return Vector of parameter descriptors.
   */
  const std::vector<Parameter>& getParams() const;

  /**
   * @brief Returns the statements in the function's body.
   * @return Reference to the body statement list.
   */
  const std::vector<StmtPtr>& getBody() const;

 private:
  std::string name;               ///< function identifier
  std::vector<Parameter> params;  ///< formal parameters
  std::vector<StmtPtr> body;      ///< function body statements
};

#endif  // FUNCTION_DEF_H_INCLUDED
