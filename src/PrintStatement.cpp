/**
 * @file PrintStatement.cpp
 * @brief Implementation of PrintStatement.
 */
#include "PrintStatement.h"

#include <iostream>
#include <utility>

PrintStatement::PrintStatement(ExprPtr e) : expr(std::move(e)) {}

void PrintStatement::execute(Environment& env) const {
  std::cout << expr->interpret(env).toString() << '\n';
}
