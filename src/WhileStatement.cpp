

#include "WhileStatement.h"

#include <utility>


#include "Environment.h"


WhileStatement::WhileStatement(ExprPtr condition, std::vector<StmtPtr> body)
    : condition(std::move(condition)), body(std::move(body)) {}

void WhileStatement::execute(Environment& env) const {
  while (condition->interpret(env).asBool()) {
    Environment iterationEnv(&env);
    for (const auto& statement : body) {
      statement->execute(iterationEnv);
    }
  }
}
