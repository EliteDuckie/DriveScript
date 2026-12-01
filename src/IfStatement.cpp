/**
 * @file IfStatement.cpp
 * @brief Implementation of IfStatement.
 */
#include "IfStatement.h"

#include <cstddef>
#include <utility>
#include <vector>

#include "Environment.h"

IfStatement::IfStatement(std::vector<ExprPtr> conds,
                         std::vector<std::vector<StmtPtr>> bodies,
                         std::vector<StmtPtr> elseStmts)
    : conditions(std::move(conds)),
      bodies(std::move(bodies)),
      elseBody(std::move(elseStmts)) {}

void IfStatement::execute(Environment& env) const {
  for (size_t i = 0; i < conditions.size(); ++i) {
    if (conditions[i]->interpret(env).asBool()) {
      Environment blockEnv(&env);
      for (const auto& stmt : bodies[i]) {
        stmt->execute(blockEnv);
      }
      return;
    }
  }
  if (!elseBody.empty()) {
    Environment blockEnv(&env);
    for (const auto& stmt : elseBody) {
      stmt->execute(blockEnv);
    }
  }
}
