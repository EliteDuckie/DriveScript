/**
 * @file IfStatement.cpp
 * @brief Implementation of IfStatement.
 */
#include "IfStatement.h"

#include <cstddef>
#include <utility>
#include <vector>

IfStatement::IfStatement(std::vector<ExprPtr> conds,
                         std::vector<std::vector<StmtPtr>> bodies,
                         std::vector<StmtPtr> elseStmts)
    : conditions(std::move(conds)),
      bodies(std::move(bodies)),
      elseBody(std::move(elseStmts)) {}

void IfStatement::execute(Environment& env) const {
  for (size_t i = 0; i < conditions.size(); ++i) {
    if (conditions[i]->interpret(env).asBool()) {
      for (const auto& stmt : bodies[i]) {
        stmt->execute(env);
      }
      return;
    }
  }
  for (const auto& stmt : elseBody) {
    stmt->execute(env);
  }
}
