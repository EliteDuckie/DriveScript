/**
 * @file Parser.h
 * @brief Stage 2 of the interpreter: builds the AST from the tokens.
 */
#ifndef PARSER_H_INCLUDED
#define PARSER_H_INCLUDED

#include <string>
#include <vector>

#include "Expression.h"
#include "Program.h"
#include "Statement.h"
#include "Token.h"

/**
 * @brief Builds the AST from the tokens using recursive descent.
 *
 * There is one method per EBNF rule, and each method's body follows its rule:
 * @c {...} becomes a while loop, @c | becomes an if/else on the current
 * token, and a terminal becomes a call to expect().
 */
class Parser {
 public:
  /**
   * @brief Creates a parser.
   * @param t Tokens produced by the Lexer.
   */
  explicit Parser(std::vector<Token> t);

  /**
   * @brief Parses a whole program. Rule: <tt>program = { statement } ;</tt>
   * @return The program's AST.
   * @throws CalcError on a syntax error.
   */
  Program parseProgram();

 private:
  std::vector<Token> tokens;  ///< the token stream
  size_t pos = 0;             ///< index of the current token

  /**
   * @brief Looks at the current token without consuming it.
   * @return The current token.
   */
  const Token& peek() const;

  /**
   * @brief Consumes the current token.
   * @return The token that was consumed.
   */
  const Token& advance();

  /**
   * @brief Consumes the current token if it has the expected type.
   * @param type The token type required here.
   * @param what Description of what was expected, for the error message.
   * @return The token that was consumed.
   * @throws CalcError if the current token has a different type.
   */
  const Token& expect(TokenType type, const std::string& what);

  /**
   * @brief Parses one statement.
   *        Rule: <tt>statement = declaration | assignment | print ;</tt>
   * @return The statement's AST node.
   * @throws CalcError on a syntax error.
   */
  StmtPtr parseStatement();

  /**
   * @brief Parses addition and subtraction.
   *        Rule: <tt>expression = term, { ( "+" | "-" ), term } ;</tt>
   *
   * Building the tree inside the loop makes the operators left-associative.
   * @return The expression's AST node.
   */
  ExprPtr parseExpression();

  /**
   * @brief Parses multiplication and division.
   *        Rule: <tt>term = factor, { ( "*" | "/" ), factor } ;</tt>
   *
   * Because parseExpression() calls parseTerm(), * and / bind tighter than
   * + and -.
   * @return The term's AST node.
   */
  ExprPtr parseTerm();

  /**
   * @brief Parses a single operand.
   *        Rule: <tt>factor = number | identifier | "(", expression, ")"
   *        | "-", factor ;</tt>
   * @return The factor's AST node.
   * @throws CalcError if no valid operand is found.
   */
  ExprPtr parseFactor();
};

#endif  // PARSER_H_INCLUDED
