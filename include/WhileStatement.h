


#ifndef WHILE_STATEMENT_H_INCLUDED
#define WHILE_STATEMENT_H_INCLUDED

#include <vector>

#include "Expression.h"
#include "Statement.h"

class WhileStatement : public Statement {
 public:
  WhileStatement(ExprPtr condition, std::vector<StmtPtr> body);
  void execute(Environment& env) const override;

 private:
  ExprPtr condition;
  std::vector<StmtPtr> body;
};

#endif 
