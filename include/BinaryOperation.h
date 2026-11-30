/**
 * @file BinaryOperation.h
 * @brief AST node for a binary arithmetic operation.
 */
#ifndef BINARY_OPERATION_H_INCLUDED
#define BINARY_OPERATION_H_INCLUDED

#include <cstdint>

#include "Expression.h"
#include "Token.h"

/**
 * @brief A binary arithmetic operation, e.g. @c a+b.
 *        Grammar: @c expression and @c term
 */
class BinaryOperation : public Expression {
 public:
  /**
   * @brief Creates a binary operation.
   * @param l Left operand.
   * @param o Operator character: + - * /
   * @param r Right operand.
   */
  BinaryOperation(ExprPtr l, TokenType o, ExprPtr r);

  /**
   * @brief Evaluates both operands, then applies the operator.
   * @param env The environment in which to evaluate the operands.
   * @return The result of the operation.
   * @throws CalcError on division by zero.
   */
  int64_t interpret(Environment& env) const override;

 private:
  ExprPtr left;   ///< left operand
  TokenType op;        ///< operator character
  ExprPtr right;  ///< right operand
};

#endif  // BINARY_OPERATION_H_INCLUDED
