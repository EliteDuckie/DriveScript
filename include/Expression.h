/**
 * @file Expression.h
 * @brief Abstract base class for AST nodes that produce a value.
 *
 * This is the "AbstractExpression" role of the Interpreter pattern. Each
 * grammar rule that yields a value becomes a subclass that implements
 * interpret() by asking its child nodes to interpret themselves.
 */
#ifndef EXPRESSION_H_INCLUDED
#define EXPRESSION_H_INCLUDED

#include <memory>

#include "Value.h"

class Environment;

/** @brief Abstract base for every AST node that produces a value. */
class Expression {
 public:
  /** @brief Virtual destructor for polymorphic AST deletion. */
  virtual ~Expression() = default;

  /**
   * @brief Evaluates this expression.
   * @param env The environment in which to look up variables.
   * @return The typed value of the expression.
   * @throws DriveError on runtime evaluation errors (e.g. undeclared variable,
   *         type mismatch, division/modulo by zero, or invalid function call).
   */
  virtual Value interpret(Environment& env) const = 0;
};

/** @brief Owning pointer to an expression node. */
using ExprPtr = std::unique_ptr<Expression>;

#endif  // EXPRESSION_H_INCLUDED
