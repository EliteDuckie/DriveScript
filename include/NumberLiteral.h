/**
 * @file NumberLiteral.h
 * @brief AST node for an integer literal.
 */
#ifndef NUMBER_LITERAL_H_INCLUDED
#define NUMBER_LITERAL_H_INCLUDED

#include <cstdint>

#include "Expression.h"
#include "Value.h"

/** @brief A literal number, e.g. 42. Grammar: @c number */
class NumberLiteral : public Expression {
 public:
  /**
   * @brief Creates a literal.
   * @param v The literal's value.
   */
  explicit NumberLiteral(int64_t v);

  /**
   * @brief Returns the literal's value.
   * @param env Unused.
   * @return The integer Value given to the constructor.
   */
  Value interpret(Environment& env) const override;

 private:
  int64_t value;  ///< the literal's value
};

#endif  // NUMBER_LITERAL_H_INCLUDED
