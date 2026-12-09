/**
 * @file StringCharacter.h
 * @brief AST node for indexed character access on a string variable (seat).
 */
#ifndef STRING_CHARACTER_H_INCLUDED
#define STRING_CHARACTER_H_INCLUDED

#include <string>

#include "Expression.h"
#include "Value.h"

/**
 * @brief Single-character access: <tt>identifier seat [expr]</tt>.
 *        Grammar: @c string_char
 */
class StringCharacter : public Expression {
 public:
  /**
   * @brief Creates a string character access expression.
   * @param name Name of the string variable to index.
   * @param index Zero-based index expression (must evaluate to an integer).
   */
  StringCharacter(const std::string& name, ExprPtr index);

  /**
   * @brief Looks up the string variable and returns the single character at
   *        the evaluated index as a one-character string Value.
   * @param env The environment in which to look up the variable and evaluate
   *            the index.
   * @return A single-character string Value.
   * @throws DriveError if the variable is undeclared, is not a string, the
   *         index is not an integer, or the index is out of bounds.
   */
  Value interpret(Environment& env) const override;

 private:
  std::string name;  ///< name of the string variable being indexed
  ExprPtr index;     ///< zero-based character index expression
};

#endif  // STRING_CHARACTER_H_INCLUDED
