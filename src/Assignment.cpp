/**
 * @file Assignment.cpp
 * @brief Implementation of Assignment.
 */
#include "Assignment.h"

#include <string>
#include <utility>

#include "Environment.h"

Assignment::Assignment(const std::string& n, ExprPtr e)
    : name(n), value(std::move(e)) {}

void Assignment::execute(Environment& env) const {
  env.assign(name, value->interpret(env));
}
