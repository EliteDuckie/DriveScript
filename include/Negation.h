/**
 * @file Negation.h
 * @brief AST node for unary minus (brake).
 */
#ifndef NEGATION_H_INCLUDED
#define NEGATION_H_INCLUDED

#include "Expression.h"
#include "Value.h"

/** @brief Unary minus, e.g. @c brake x. Grammar: @c unary */
class Negation : public Expression {
 public:
  /**
   * @brief Creates a negation.
   * @param e The operand.
   */
  explicit Negation(ExprPtr e);

  /**
   * @brief Evaluates the operand and negates it.
   * @param env The environment in which to evaluate the operand.
   * @return The negated integer Value.
   * @throws DriveError if the operand is not an integer.
   */
  Value interpret(Environment& env) const override;

 private:
  ExprPtr operand;  ///< the value being negated
};

#endif  // NEGATION_H_INCLUDED
