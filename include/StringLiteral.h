/**
 * @file StringLiteral.h
 * @brief AST node for a string literal (train).
 */
#ifndef STRING_LITERAL_H_INCLUDED
#define STRING_LITERAL_H_INCLUDED

#include <string>

#include "Expression.h"
#include "Value.h"

/** @brief A literal string, e.g. "Hello World". Grammar: @c string */
class StringLiteral : public Expression {
 public:
  /**
   * @brief Creates a string literal.
   * @param v The literal's text content.
   */
  explicit StringLiteral(const std::string& v);

  /**
   * @brief Returns the literal's string value.
   * @param env Unused.
   * @return The string Value given to the constructor.
   */
  Value interpret(Environment& env) const override;

 private:
  std::string value;  ///< the literal's text
};

#endif  // STRING_LITERAL_H_INCLUDED
