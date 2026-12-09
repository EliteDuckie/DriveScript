/**
 * @file IfStatement.h
 * @brief AST node for intersection / detour intersection / detour conditionals.
 */
#ifndef IF_STATEMENT_H_INCLUDED
#define IF_STATEMENT_H_INCLUDED

#include <vector>

#include "Expression.h"
#include "Statement.h"

/**
 * @brief Conditional statement supporting if, else-if, and else branches.
 *        Grammar: @c if_statement
 */
class IfStatement : public Statement {
 public:
  /**
   * @brief Creates a conditional statement.
   * @param conds Condition expressions for the if and any else-if branches.
   * @param bodies Statement lists matching each condition in @p conds.
   * @param elseStmts Statements for the optional detour (else) branch.
   */
  IfStatement(std::vector<ExprPtr> conds,
              std::vector<std::vector<StmtPtr>> bodies,
              std::vector<StmtPtr> elseStmts);

  /**
   * @brief Evaluates conditions in order and executes the first matching body
   *        inside a child Environment scope.
   * @param env The enclosing environment.
   * @throws DriveError if a condition does not evaluate to a boolean.
   */
  void execute(Environment& env) const override;

 private:
  std::vector<ExprPtr> conditions;           ///< if / else-if conditions
  std::vector<std::vector<StmtPtr>> bodies;  ///< bodies matching conditions
  std::vector<StmtPtr> elseBody;             ///< optional else statements
};

#endif  // IF_STATEMENT_H_INCLUDED
