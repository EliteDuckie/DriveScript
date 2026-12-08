/**
 * @file BoolLiteral.h
 * @brief AST node for a boolean literal (green-light / red-light).
 */
#ifndef BOOL_LITERAL_H_INCLUDED
#define BOOL_LITERAL_H_INCLUDED

#include "Expression.h"
#include "Value.h"

/** @brief A literal boolean. Grammar: @c boolean */
class BoolLiteral : public Expression {
 public:
  /**
   * @brief Creates a boolean literal.
   * @param v True for green-light, false for red-light.
   */
  explicit BoolLiteral(bool v);

  /**
   * @brief Returns the literal's boolean value.
   * @param env Unused.
   * @return The boolean value given to the constructor.
   */
  Value interpret(Environment& env) const override;

 private:
  bool value;  ///< the literal's truth value
};

#endif  // BOOL_LITERAL_H_INCLUDED
