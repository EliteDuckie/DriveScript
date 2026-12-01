/**
 * @file Declaration.cpp
 * @brief Implementation of Declaration.
 */
#include "Declaration.h"

#include <string>
#include <utility>

#include "Environment.h"

Declaration::Declaration(const std::string& n, ExprPtr e, TokenType t)
    : name(n), init(std::move(e)), type(t) {}

void Declaration::execute(Environment& env) const {
  env.define(name, init->interpret(env), type);
}
