/**
 * @file Statement.h
 * @brief Abstract base class for AST nodes that perform an action.
 *
 * Statements are the second family of Interpreter-pattern nodes. Each
 * implements execute() by evaluating its child expressions and acting on
 * the result.
 */
#ifndef STATEMENT_H_INCLUDED
#define STATEMENT_H_INCLUDED

#include <memory>

class Environment;

/** @brief Abstract base for every AST node that performs an action. */
class Statement {
 public:
  virtual ~Statement() = default;

  /**
   * @brief Performs this statement.
   * @param env The environment in which to read and write variables.
   */
  virtual void execute(Environment& env) const = 0;
};

/** @brief Owning pointer to a statement node. */
using StmtPtr = std::unique_ptr<Statement>;

#endif  // STATEMENT_H_INCLUDED
