/**
 * @file FunctionDef.cpp
 * @brief Implementation of FunctionDef.
 */
#include "FunctionDef.h"

#include <string>
#include <utility>
#include <vector>

#include "Environment.h"

FunctionDef::FunctionDef(const std::string& fnName,
                         std::vector<Parameter> fnParams,
                         std::vector<StmtPtr> fnBody)
    : name(fnName), params(std::move(fnParams)), body(std::move(fnBody)) {}

void FunctionDef::execute(Environment& env) const {
  env.defineFunction(name, this);
}

const std::string& FunctionDef::getName() const {
  return name;
}

const std::vector<Parameter>& FunctionDef::getParams() const {
  return params;
}

const std::vector<StmtPtr>& FunctionDef::getBody() const {
  return body;
}
