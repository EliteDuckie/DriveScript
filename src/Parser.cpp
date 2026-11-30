/**
 * @file Parser.cpp
 * @brief Implementation of Parser.
 */
#include "Parser.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Assignment.h"
#include "BinaryOperation.h"
#include "CalcError.h"
#include "Declaration.h"
#include "Negation.h"
#include "NumberLiteral.h"
#include "PrintStatement.h"
#include "VariableReference.h"

Parser::Parser(std::vector<Token> t) : tokens(std::move(t)) {}

Program Parser::parseProgram() {
  std::vector<StmtPtr> statements;

  expect(TokenType::Start, "StartEngine");
  
  while (peek().type != TokenType::Stop) {
    if(peek().type == TokenType::EndOfFile)
      throw CalcError(std::string
        ("Car Crash: Syntax error: expected TurnOffEngine"));

    statements.push_back(parseStatement());
  }

  expect(TokenType::Stop, "TurnOffEngine");
  expect(TokenType::EndOfFile, "end of file");

  return Program(std::move(statements));
}

const Token& Parser::peek() const {
  return tokens[pos];
}

const Token& Parser::advance() {
  return tokens[pos++];
}

const Token& Parser::expect(TokenType type, const std::string& what) {
  if (peek().type != type) {
    throw CalcError("Car Crash: Syntax error: expected " + what + " but found '" +
                    peek().text + "'");
  }
  return advance();
}

StmtPtr Parser::parseStatement() {
  if (peek().type == TokenType::IntType ||
              peek().type == TokenType::BoolType ||
              peek().type == TokenType::StringType) {  // declaration
    Token token = advance();
    
    std::string name = expect(TokenType::Identifier, "a variable name").text;
    expect(TokenType::Equals, "transport");
    ExprPtr value = parseExpression();
    expect(TokenType::Exclamation, "'!'");
    return std::make_unique<Declaration>(name, std::move(value), token.type);
  }
  if (peek().type == TokenType::Print) {  // print
    advance();
    ExprPtr value = parseExpression();
    expect(TokenType::Exclamation, "'!'");
    return std::make_unique<PrintStatement>(std::move(value));
  }
  if (peek().type == TokenType::Identifier) {  // assignment
    std::string name = advance().text;
    expect(TokenType::Equals, "transport");
    ExprPtr value = parseExpression();
    expect(TokenType::Exclamation, "'!'");
    return std::make_unique<Assignment>(name, std::move(value));
  }
  throw CalcError("Car Crash: Syntax error: unexpected '" + peek().text +
                  "' at start of statement");
}

ExprPtr Parser::parseExpression() {
  ExprPtr left = parseTerm();
  while (peek().type == TokenType::Plus || peek().type == TokenType::Minus) {
    TokenType op = advance().type;
    ExprPtr right = parseTerm();
    left = std::make_unique<BinaryOperation>(std::move(left), op,
                                             std::move(right));
  }
  return left;
}

ExprPtr Parser::parseTerm() {
  ExprPtr left = parseFactor();
  while (peek().type == TokenType::Multiply || peek().type == TokenType::Divide) {
    TokenType op = advance().type;
    ExprPtr right = parseFactor();
    left = std::make_unique<BinaryOperation>(std::move(left), op,
                                             std::move(right));
  }
  return left;
}

ExprPtr Parser::parseFactor() {
  const Token& t = peek();
  if (t.type == TokenType::Number) {
    advance();
    return std::make_unique<NumberLiteral>(std::stoll(t.text));
  }
  if (t.type == TokenType::Identifier) {
    advance();
    return std::make_unique<VariableReference>(t.text);
  }
  if (t.type == TokenType::LParen) {
    advance();
    ExprPtr inner = parseExpression();
    expect(TokenType::RParen, "')'");
    return inner;
  }
  if (t.type == TokenType::Minus) {
    advance();
    return std::make_unique<Negation>(parseFactor());
  }
  throw CalcError("Syntax error: expected a number, variable or '(' but "
                  "found '" + t.text + "'");
}
