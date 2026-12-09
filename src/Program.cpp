/**
 * @file Program.cpp
 * @brief Implementation of Program.
 */
#include "Program.h"

#include <utility>
#include <vector>

#include "DriveError.h"
#include "ReturnStatement.h"

Program::Program(std::vector<StmtPtr> s) : statements(std::move(s)) {}

void Program::run(Environment& env) const {
  try {
    for (const auto& stmt : statements) {
      stmt->execute(env);
    }
  } catch (const ReturnSignal&) {
    throw DriveError("Car Crash: pitstop used outside of a function");
  }
}
