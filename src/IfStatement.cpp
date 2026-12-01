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
      // Create a child scope per branch so block-local declarations do not
      // overwrite or leak into enclosing scopes.
      Environment blockEnv(&env);
      for (const auto& stmt : bodies[i]) {
        stmt->execute(blockEnv);
      }
      return;
    }
  }
  if (!elseBody.empty()) {
    // Isolate detour (else) branch declarations in their own child scope.
    Environment blockEnv(&env);
    for (const auto& stmt : elseBody) {
      stmt->execute(blockEnv);
    }
  }
}
