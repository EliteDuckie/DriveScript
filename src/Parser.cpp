/**
 * @file Parser.cpp
 * @brief Implementation of Parser.
 */
#include "Parser.h"

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Assignment.h"
#include "BinaryOperation.h"
#include "BoolLiteral.h"
#include "DriveError.h"
#include "Declaration.h"
#include "FunctionCall.h"
#include "FunctionDef.h"
#include "IfStatement.h"
#include "LogicalNot.h"
#include "Negation.h"
#include "NumberLiteral.h"
#include "PrintStatement.h"
#include "ReturnStatement.h"
#include "StringLength.h"
#include "StringCharacter.h"
#include "StringLiteral.h"
#include "VariableReference.h"
#include "WhileStatement.h"

Parser::Parser(std::vector<Token> t) : tokens(std::move(t)) {}

Program Parser::parseProgram() {
  std::vector<StmtPtr> statements;

  expect(TokenType::Start, "StartEngine");

  while (peek().type != TokenType::Stop) {
    if (peek().type == TokenType::EndOfFile) {
      throw DriveError("Out of Gas: Syntax error: expected TurnOffEngine");
    }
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
    throw DriveError("Out of Gas: Syntax error: expected " + what +
                    " but found '" + peek().text + "'");
  }
  return advance();
}

bool Parser::isTypeToken(TokenType type) {
  return type == TokenType::IntType || type == TokenType::BoolType ||
         type == TokenType::StringType;
}

std::vector<StmtPtr> Parser::parseBlock() {
  expect(TokenType::LBrace, "'{'");
  std::vector<StmtPtr> stmts;
  while (peek().type != TokenType::RBrace) {
    if (peek().type == TokenType::EndOfFile ||
        peek().type == TokenType::Stop) {
      throw DriveError("Out of Gas: Syntax error: expected '}' to close block");
    }
    stmts.push_back(parseStatement());
  }
  expect(TokenType::RBrace, "'}'");
  return stmts;
}

StmtPtr Parser::parseIfStatement() {
  expect(TokenType::If, "intersection");
  std::vector<ExprPtr> conditions;
  std::vector<std::vector<StmtPtr>> bodies;
  std::vector<StmtPtr> elseBody;

  conditions.push_back(parseExpression());
  bodies.push_back(parseBlock());

  while (peek().type == TokenType::Else) {
    advance();  // consume "detour"
    if (peek().type == TokenType::If) {
      advance();  // consume "intersection" (else-if)
      conditions.push_back(parseExpression());
      bodies.push_back(parseBlock());
    } else {
      elseBody = parseBlock();
      break;
    }
  }

  return std::make_unique<IfStatement>(std::move(conditions),
                                       std::move(bodies),
                                       std::move(elseBody));
}

StmtPtr Parser::parseWhileStatement() {
  expect(TokenType::While, "cruise_while");
  ExprPtr condition = parseExpression();
  std::vector<StmtPtr> body = parseBlock();
  return std::make_unique<WhileStatement>(std::move(condition),
                                          std::move(body));
}

StmtPtr Parser::parseFunctionDef() {
  expect(TokenType::Mechanic, "mechanic");
  std::string name = expect(TokenType::Identifier, "a function name").text;
  expect(TokenType::LParen, "'('");

  std::vector<Parameter> params;
  if (peek().type != TokenType::RParen) {
    // Parse one typed parameter ("type identifier") cleanly for reuse below.
    auto parseParam = [this]() {
      if (!isTypeToken(peek().type)) {
        throw DriveError("Out of Gas: Syntax error: expected a parameter type "
                        "but found '" + peek().text + "'");
      }
      TokenType paramType = advance().type;
      std::string paramName =
          expect(TokenType::Identifier, "a parameter name").text;
      return Parameter{paramType, paramName};
    };
    // Parse the first parameter, then zero or more comma-delimited parameters.
    params.push_back(parseParam());
    while (peek().type == TokenType::Comma) {
      advance();
      params.push_back(parseParam());
    }
  }

  expect(TokenType::RParen, "')'");
  std::vector<StmtPtr> body = parseBlock();
  return std::make_unique<FunctionDef>(name, std::move(params),
                                       std::move(body));
}

StmtPtr Parser::parseReturnStatement() {
  expect(TokenType::Pitstop, "pitstop");
  ExprPtr value = parseExpression();
  expect(TokenType::Exclamation, "'!'");
  return std::make_unique<ReturnStatement>(std::move(value));
}

StmtPtr Parser::parseStatement() {
  if (isTypeToken(peek().type)) {
    Token token = advance();
    std::string name = expect(TokenType::Identifier, "a variable name").text;
    expect(TokenType::Equals, "transport");
    ExprPtr value = parseExpression();
    expect(TokenType::Exclamation, "'!'");
    return std::make_unique<Declaration>(name, std::move(value), token.type);
  }
  if (peek().type == TokenType::Print) {
    advance();
    ExprPtr value = parseExpression();
    expect(TokenType::Exclamation, "'!'");
    return std::make_unique<PrintStatement>(std::move(value));
  }
  if (peek().type == TokenType::If) {
    return parseIfStatement();
  }
  if (peek().type == TokenType::Mechanic) {
    return parseFunctionDef();
  }
  if (peek().type == TokenType::Pitstop) {
    return parseReturnStatement();
  }
  if (peek().type == TokenType::Identifier) {
    std::string name = advance().text;
    expect(TokenType::Equals, "transport");
    ExprPtr value = parseExpression();
    expect(TokenType::Exclamation, "'!'");
    return std::make_unique<Assignment>(name, std::move(value));
  }
  if (peek().type == TokenType::While) {
    return parseWhileStatement();
  }
  throw DriveError("Out of Gas: Syntax error: unexpected '" + peek().text +
                  "' at start of statement");
}

ExprPtr Parser::parseExpression() {
  return parseLogicOr();
}

ExprPtr Parser::parseLogicOr() {
  ExprPtr left = parseLogicAnd();
  while (peek().type == TokenType::Or) {
    TokenType op = advance().type;
    ExprPtr right = parseLogicAnd();
    left = std::make_unique<BinaryOperation>(std::move(left), op,
                                             std::move(right));
  }
  return left;
}

ExprPtr Parser::parseLogicAnd() {
  ExprPtr left = parseEquality();
  while (peek().type == TokenType::And) {
    TokenType op = advance().type;
    ExprPtr right = parseEquality();
    left = std::make_unique<BinaryOperation>(std::move(left), op,
                                             std::move(right));
  }
  return left;
}

ExprPtr Parser::parseEquality() {
  ExprPtr left = parseRelational();
  while (peek().type == TokenType::EqualEqual ||
         peek().type == TokenType::NotEqual) {
    TokenType op = advance().type;
    ExprPtr right = parseRelational();
    left = std::make_unique<BinaryOperation>(std::move(left), op,
                                             std::move(right));
  }
  return left;
}

ExprPtr Parser::parseRelational() {
  ExprPtr left = parseAdditive();
  while (peek().type == TokenType::Less ||
         peek().type == TokenType::Greater ||
         peek().type == TokenType::LessEqual ||
         peek().type == TokenType::GreaterEqual) {
    TokenType op = advance().type;
    ExprPtr right = parseAdditive();
    left = std::make_unique<BinaryOperation>(std::move(left), op,
                                             std::move(right));
  }
  return left;
}

ExprPtr Parser::parseAdditive() {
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
  ExprPtr left = parseUnary();
  while (peek().type == TokenType::Multiply ||
         peek().type == TokenType::Divide ||
         peek().type == TokenType::Modulo) {
    TokenType op = advance().type;
    ExprPtr right = parseUnary();
    left = std::make_unique<BinaryOperation>(std::move(left), op,
                                             std::move(right));
  }
  return left;
}

ExprPtr Parser::parseUnary() {
  if (peek().type == TokenType::Minus) {
    advance();
    return std::make_unique<Negation>(parseUnary());
  }
  if (peek().type == TokenType::Not) {
    advance();
    return std::make_unique<LogicalNot>(parseUnary());
  }
  return parseFactor();
}

ExprPtr Parser::parseFactor() {
  const Token& t = peek();
  if (t.type == TokenType::Mileage) {
    advance();
    expect(TokenType::LParen, "'('");
    ExprPtr operand = parseExpression();
    expect(TokenType::RParen, "')'");
    return std::make_unique<StringLength>(std::move(operand));
  }
  if (t.type == TokenType::Number) {
    advance();
    try {
      int64_t val = std::stoll(t.text);
      return std::make_unique<NumberLiteral>(val);
    } catch (const std::out_of_range&) {
      throw DriveError("Out of Gas: Syntax error: integer literal out of "
                      "64-bit range: '" + t.text + "'");
    }
  }
  if (t.type == TokenType::String) {
    advance();
    return std::make_unique<StringLiteral>(t.text);
  }
  if (t.type == TokenType::TrueLiteral) {
    advance();
    return std::make_unique<BoolLiteral>(true);
  }
  if (t.type == TokenType::FalseLiteral) {
    advance();
    return std::make_unique<BoolLiteral>(false);
  }
  if (t.type == TokenType::Identifier) {
    // LL(1) lookahead: identifier followed by '(' is a function call.
    std::string name = advance().text;
    if (peek().type == TokenType::LParen) {
      return parseFunctionCall(name);
    }
    if (peek().type == TokenType::Seat) {
      advance();  // Consume "seat".
      expect(TokenType::LBracket, "'['");
      ExprPtr index = parseExpression();
      expect(TokenType::RBracket, "']'");
      return std::make_unique<StringCharacter>(name, std::move(index));
    }
    return std::make_unique<VariableReference>(name);
  }
  if (t.type == TokenType::LParen) {
    advance();
    ExprPtr inner = parseExpression();
    expect(TokenType::RParen, "')'");
    return inner;
  }
  throw DriveError("Out of Gas: Syntax error: expected a literal, variable or "
                  "'(' but found '" + t.text + "'");
}

ExprPtr Parser::parseFunctionCall(const std::string& name) {
  expect(TokenType::LParen, "'('");
  std::vector<ExprPtr> args;
  if (peek().type != TokenType::RParen) {
    args.push_back(parseExpression());
    while (peek().type == TokenType::Comma) {
      advance();
      args.push_back(parseExpression());
    }
  }
  expect(TokenType::RParen, "')'");
  return std::make_unique<FunctionCall>(name, std::move(args));
}
