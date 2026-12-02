

#ifndef STRING_LENGTH_H_INCLUDED
#define STRING_LENGTH_H_INCLUDED

#include "Expression.h"
#include "Value.h"


class StringLength : public Expression {
 public:
 
  explicit StringLength(ExprPtr operand);

  Value interpret(Environment& env) const override;

 private:
  ExprPtr operand;
};

#endif
