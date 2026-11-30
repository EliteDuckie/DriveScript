/**
 * @file Program.cpp
 * @brief Implementation of Program.
 */
#include "Program.h"

#include <utility>
#include <vector>

Program::Program(std::vector<StmtPtr> s) : statements(std::move(s)) {}

void Program::run(Environment& env) const {
  for (const auto& stmt : statements) {
    stmt->execute(env);
  }
}
