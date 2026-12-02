#ifndef STRING_CHARACTER_H_INCLUDED
#define STRING_CHARACTER_H_INCLUDED

#include <string>

#include "Expression.h"
#include "Value.h"

class StringCharacter : public Expression {
 public:
 
  StringCharacter(const std::string& name, ExprPtr index);

  Value interpret(Environment& env) const override;

 private:
  std::string name;
  ExprPtr index;
};

#endif