/**
 * @file LogicalNot.h
 * @brief AST node for logical negation (yield).
 */
#ifndef LOGICAL_NOT_H_INCLUDED
#define LOGICAL_NOT_H_INCLUDED

#include "Expression.h"
#include "Value.h"

/** @brief Logical NOT, e.g. @c yield flag. Grammar: @c unary */
class LogicalNot : public Expression {
 public:
  /**
   * @brief Creates a logical NOT node.
   * @param e The boolean operand.
   */
  explicit LogicalNot(ExprPtr e);

  /**
   * @brief Evaluates the operand and inverts its truth value.
   * @param env The environment in which to evaluate the operand.
   * @return The inverted boolean Value.
   * @throws DriveError if the operand is not a boolean.
   */
  Value interpret(Environment& env) const override;

 private:
  ExprPtr operand;  ///< the boolean expression being inverted
};

#endif  // LOGICAL_NOT_H_INCLUDED
