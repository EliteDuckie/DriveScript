/**
 * @file VariableReference.cpp
 * @brief Implementation of VariableReference.
 */
#include "VariableReference.h"

#include <string>

#include "Environment.h"

VariableReference::VariableReference(const std::string& n) : name(n) {}

int64_t VariableReference::interpret(Environment& env) const {
  return env.lookup(name);
}
