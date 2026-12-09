/**
 * @file PrintStatement.h
 * @brief AST node for printing a value.
 */
#ifndef PRINT_STATEMENT_H_INCLUDED
#define PRINT_STATEMENT_H_INCLUDED

#include "Expression.h"
#include "Statement.h"

/**
 * @brief <tt>radio expr!</tt> writes a value to the terminal.
 *        Grammar: @c print
 */
class PrintStatement : public Statement {
 public:
  /**
   * @brief Creates a print statement.
   * @param e Expression to print.
   */
  explicit PrintStatement(ExprPtr e);

  /**
   * @brief Evaluates the expression and writes it, followed by a newline.
   * @param env The environment in which to evaluate the expression.
   * @throws DriveError if evaluating the expression fails at runtime.
   */
  void execute(Environment& env) const override;

 private:
  ExprPtr expr;  ///< value to print
};

#endif  // PRINT_STATEMENT_H_INCLUDED
