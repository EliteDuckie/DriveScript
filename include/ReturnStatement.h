/**
 * @file ReturnStatement.h
 * @brief AST node for returning a typed Value from a function (pitstop).
 */
#ifndef RETURN_STATEMENT_H_INCLUDED
#define RETURN_STATEMENT_H_INCLUDED

#include "Expression.h"
#include "Statement.h"
#include "Value.h"

/**
 * @brief Internal control-flow signal thrown to unwind out of a function call.
 *
 * Throwing ReturnSignal lets a @c pitstop statement exit cleanly through any
 * number of nested @c IfStatement or @c WhileStatement scopes until caught by
 * FunctionCall::interpret(). An uncaught signal at top level is converted into
 * a DriveError by Program::run().
 */
struct ReturnSignal {
  Value value;  ///< evaluated typed return value
};

/**
 * @brief Return statement: <tt>pitstop expr!</tt>.
 *        Grammar: @c return_statement
 */
class ReturnStatement : public Statement {
 public:
  /**
   * @brief Creates a return statement.
   * @param e Expression whose Value will be returned.
   */
  explicit ReturnStatement(ExprPtr e);

  /**
   * @brief Evaluates the return expression and throws ReturnSignal.
   * @param env The environment in which to evaluate the expression.
   * @throws ReturnSignal carrying the evaluated Value.
   */
  void execute(Environment& env) const override;

 private:
  ExprPtr expr;  ///< return value expression
};

#endif  // RETURN_STATEMENT_H_INCLUDED
