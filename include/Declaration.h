/**
 * @file Declaration.h
 * @brief AST node for declaring a new variable.
 */
#ifndef DECLARATION_H_INCLUDED
#define DECLARATION_H_INCLUDED

#include <string>

#include "Expression.h"
#include "Statement.h"
#include "Token.h"

/**
 * @brief <tt>type id transport expr!</tt> creates a new typed variable.
 *        Grammar: @c declaration
 */
class Declaration : public Statement {
 public:
  /**
   * @brief Creates a declaration.
   * @param n Variable name.
   * @param e Initial value expression.
   * @param t Variable data type.
   */
  Declaration(const std::string& n, ExprPtr e, TokenType t);

  /**
   * @brief Evaluates the initial value and binds it in the environment.
   * @param env The environment in which to create the variable.
   * @throws DriveError if the variable is already declared in the current scope
   *         or if the evaluated value does not match the declared type.
   */
  void execute(Environment& env) const override;

 private:
  std::string name;  ///< variable being declared
  ExprPtr init;      ///< initial value
  TokenType type;    ///< variable type
};

#endif  // DECLARATION_H_INCLUDED
