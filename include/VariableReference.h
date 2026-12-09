/**
 * @file VariableReference.h
 * @brief AST node for reading a variable.
 */
#ifndef VARIABLE_REFERENCE_H_INCLUDED
#define VARIABLE_REFERENCE_H_INCLUDED

#include <string>

#include "Expression.h"
#include "Value.h"

/** @brief A use of a variable, e.g. @c x. Grammar: @c identifier */
class VariableReference : public Expression {
 public:
  /**
   * @brief Creates a variable reference.
   * @param n The variable's name.
   */
  explicit VariableReference(const std::string& n);

  /**
   * @brief Looks the variable up in the environment.
   * @param env The environment in which to look up the variable.
   * @return The variable's current Value.
   * @throws DriveError if the variable is not declared.
   */
  Value interpret(Environment& env) const override;

 private:
  std::string name;  ///< the variable's name
};

#endif  // VARIABLE_REFERENCE_H_INCLUDED
