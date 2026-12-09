/**
 * @file Assignment.h
 * @brief AST node for changing an existing variable.
 */
#ifndef ASSIGNMENT_H_INCLUDED
#define ASSIGNMENT_H_INCLUDED

#include <string>

#include "Expression.h"
#include "Statement.h"

/**
 * @brief <tt>id transport expr!</tt> changes an existing variable.
 *        Grammar: @c assignment
 */
class Assignment : public Statement {
 public:
  /**
   * @brief Creates an assignment.
   * @param n Variable name.
   * @param e New value expression.
   */
  Assignment(const std::string& n, ExprPtr e);

  /**
   * @brief Evaluates the new value and stores it in the variable.
   * @param env The environment in which to find the variable.
   * @throws DriveError if the variable is not declared or if the new value's
   *         type does not match the variable's declared type.
   */
  void execute(Environment& env) const override;

 private:
  std::string name;  ///< variable being assigned
  ExprPtr value;     ///< new value
};

#endif  // ASSIGNMENT_H_INCLUDED
