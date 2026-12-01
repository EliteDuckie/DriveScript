/**
 * @file ReturnStatement.cpp
 * @brief Implementation of ReturnStatement.
 */
#include "ReturnStatement.h"

#include <utility>

#include "Value.h"

ReturnStatement::ReturnStatement(ExprPtr e) : expr(std::move(e)) {}

void ReturnStatement::execute(Environment& env) const {
  Value result = expr->interpret(env);
  throw ReturnSignal{result};
}
