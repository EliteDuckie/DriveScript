/**
 * @file WhileStatement.h
 * @brief AST node for cruise_while loop statements.
 */
#ifndef WHILE_STATEMENT_H_INCLUDED
#define WHILE_STATEMENT_H_INCLUDED

#include <vector>

#include "Expression.h"
#include "Statement.h"

/**
 * @brief While loop statement: <tt>cruise_while expr { ... }</tt>.
 *        Grammar: @c while_statement
 *
 * Repeatedly evaluates the condition in the enclosing environment and executes
 * the body in a fresh child Environment per iteration so loop-local variables
 * do not leak into the enclosing scope or collide across iterations.
 */
class WhileStatement : public Statement {
 public:
  /**
   * @brief Creates a while loop statement.
   * @param condition Loop condition expression (must evaluate to a boolean).
   * @param body Statements executed on each iteration.
   */
  WhileStatement(ExprPtr condition, std::vector<StmtPtr> body);

  /**
   * @brief Executes the loop body while the condition evaluates to true.
   * @param env The enclosing environment.
   * @throws DriveError if the condition does not evaluate to a boolean or if
   *         any statement in the body fails at runtime.
   */
  void execute(Environment& env) const override;

 private:
  ExprPtr condition;          ///< loop continuation condition
  std::vector<StmtPtr> body;  ///< statements forming the loop body
};

#endif  // WHILE_STATEMENT_H_INCLUDED
