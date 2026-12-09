/**
 * @file BinaryOperation.h
 * @brief AST node for binary arithmetic, string, relational, and logical operations.
 */
#ifndef BINARY_OPERATION_H_INCLUDED
#define BINARY_OPERATION_H_INCLUDED

#include "Expression.h"
#include "Token.h"
#include "Value.h"

/**
 * @brief A binary operation, e.g. @c a accelerate b or @c a same_lane b.
 *        Grammar : @c expression and @c term
 */
class BinaryOperation : public Expression {
 public:
  /**
   * @brief Creates a binary operation.
   * @param l Left operand.
   * @param o Operator token type.
   * @param r Right operand.
   */
  BinaryOperation(ExprPtr l, TokenType o, ExprPtr r);

  /**
   * @brief Evaluates operands and applies the operator (with short-circuiting
   *        for logical AND/OR).
   * @param env The environment in which to evaluate the operands.
   * @return The result of the operation.
   * @throws DriveError on division/modulo by zero or type mismatch.
   */
  Value interpret(Environment& env) const override;

 private:
  ExprPtr left;   ///< left operand
  TokenType op;   ///< operator token
  ExprPtr right;  ///< right operand
};

#endif  // BINARY_OPERATION_H_INCLUDED
