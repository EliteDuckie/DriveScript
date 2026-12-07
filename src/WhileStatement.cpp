/**
 * @file WhileStatement.cpp
 * @brief Implementation of WhileStatement.
 */
#include "WhileStatement.h"

#include <utility>
#include <vector>

#include "Environment.h"

WhileStatement::WhileStatement(ExprPtr condition, std::vector<StmtPtr> body)
    : condition(std::move(condition)), body(std::move(body)) {}

void WhileStatement::execute(Environment& env) const {
  while (condition->interpret(env).asBool()) {
    // Isolate per-iteration declarations so loop locals do not leak or
    // collide across iterations.
    Environment iterationEnv(&env);
    for (const auto& statement : body) {
      statement->execute(iterationEnv);
    }
  }
}
