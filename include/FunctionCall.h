/**
 * @file FunctionCall.h
 * @brief AST node for invoking a DriveScript function.
 */
#ifndef FUNCTION_CALL_H_INCLUDED
#define FUNCTION_CALL_H_INCLUDED

#include <string>
#include <vector>

#include "Expression.h"
#include "Value.h"

/**
 * @brief Function call expression: <tt>name(arg1, arg2, ...)</tt>.
 *        Grammar: @c function_call
 *
 * Evaluates arguments in the caller's environment, creates a fresh child
 * Environment parented to the function's defining scope (preserving lexical
 * scoping and isolating recursive calls), type-checks and binds parameters,
 * executes the body, and catches ReturnSignal to yield the returned Value.
 */
class FunctionCall : public Expression {
 public:
  /**
   * @brief Creates a function call expression.
   * @param fnName Name of the function to call.
   * @param callArgs Argument expressions in call order.
   */
  FunctionCall(const std::string& fnName, std::vector<ExprPtr> callArgs);

  /**
   * @brief Invokes the function and returns its typed result.
   * @param env The caller's environment.
   * @return The Value returned by the function's @c pitstop statement.
   * @throws DriveError if the function is undefined, argument count or types
   *         mismatch parameters, or the function exits without hitting
   *         @c pitstop.
   */
  Value interpret(Environment& env) const override;

 private:
  std::string name;           ///< target function name
  std::vector<ExprPtr> args;  ///< argument expressions
};

#endif  // FUNCTION_CALL_H_INCLUDED
