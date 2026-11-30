/**
 * @file Negation.h
 * @brief AST node for unary minus.
 */
#ifndef NEGATION_H_INCLUDED
#define NEGATION_H_INCLUDED

#include <cstdint>

#include "Expression.h"

/** @brief Unary minus, e.g. @c -x. Grammar: @c "-", @c factor */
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
   * @return The negated value.
   */
  int64_t interpret(Environment& env) const override;

 private:
  ExprPtr operand;  ///< the value being negated
};

#endif  // NEGATION_H_INCLUDED
