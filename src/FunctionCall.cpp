/**
 * @file FunctionCall.cpp
 * @brief Implementation of FunctionCall.
 */
#include "FunctionCall.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "DriveError.h"
#include "Environment.h"
#include "FunctionDef.h"
#include "ReturnStatement.h"
#include "Value.h"

FunctionCall::FunctionCall(const std::string& fnName,
                           std::vector<ExprPtr> callArgs)
    : name(fnName), args(std::move(callArgs)) {}

Value FunctionCall::interpret(Environment& env) const {
  const FunctionDef* fn = env.getFunction(name);
  Environment* definingScope = env.getFunctionScope(name);
  const auto& params = fn->getParams();

  if (args.size() != params.size()) {
    throw DriveError("Car Crash: Function '" + fn->getName() + "' expects " +
                    std::to_string(params.size()) + " argument(s), got " +
                    std::to_string(args.size()));
  }

  // Evaluate arguments in the caller's environment before entering the callee
  // scope so expressions like factorial(n brake 1) read the caller's variables.
  std::vector<Value> argValues;
  argValues.reserve(args.size());
  for (const auto& arg : args) {
    argValues.push_back(arg->interpret(env));
  }

  // Parent the fresh call frame to the defining scope rather than the caller's
  // local scope so recursive calls stay isolated from one another.
  Environment callEnv(definingScope);
  for (size_t i = 0; i < params.size(); ++i) {
    callEnv.define(params[i].name, argValues[i], params[i].type);
  }

  try {
    for (const auto& stmt : fn->getBody()) {
      stmt->execute(callEnv);
    }
  } catch (const ReturnSignal& signal) {
    return signal.value;
  }

  throw DriveError("Car Crash: Function '" + fn->getName() +
                  "' exited without a pitstop return");
}
