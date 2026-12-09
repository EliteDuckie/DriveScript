/**
 * @file StringLength.h
 * @brief AST node for computing the length of a string (mileage).
 */
#ifndef STRING_LENGTH_H_INCLUDED
#define STRING_LENGTH_H_INCLUDED

#include "Expression.h"
#include "Value.h"

/**
 * @brief String length expression: <tt>mileage(expr)</tt>.
 *        Grammar: @c string_len
 */
class StringLength : public Expression {
 public:
  /**
   * @brief Creates a string length expression.
   * @param operand Expression whose string length will be computed.
   */
  explicit StringLength(ExprPtr operand);

  /**
   * @brief Evaluates the operand as a string and returns its length as a car
   *        (integer) Value.
   * @param env The environment in which to evaluate the operand.
   * @return The length of the string as an integer Value.
   * @throws DriveError if the operand does not evaluate to a string.
   */
  Value interpret(Environment& env) const override;

 private:
  ExprPtr operand;  ///< string expression whose length is measured
};

#endif  // STRING_LENGTH_H_INCLUDED
