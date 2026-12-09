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
 * Each EBNF rule maps to one parsing method in precedence order.
 */
class Parser {
 public:
  /**
   * @brief Creates a parser.
   * @param t Tokens produced by the Lexer.
   */
  explicit Parser(std::vector<Token> t);

  /**
   * @brief Parses a whole program wrapped in StartEngine / TurnOffEngine.
   * @return The program's AST.
   * @throws DriveError on a syntax error.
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
   * @throws DriveError if the current token has a different type.
   */
  const Token& expect(TokenType type, const std::string& what);

  /**
   * @brief Checks whether a token represents a DriveScript type keyword.
   * @param type Token kind to test.
   * @return true for car (IntType), bus (BoolType), or train (StringType).
   */
  static bool isTypeToken(TokenType type);

  /**
   * @brief Parses one statement.
   * @return The statement's AST node.
   * @throws DriveError on a syntax error.
   */
  StmtPtr parseStatement();

  /**
   * @brief Parses a brace-delimited block of statements.
   * @return The list of statements inside the block.
   * @throws DriveError if braces are missing or unclosed.
   */
  std::vector<StmtPtr> parseBlock();

  /**
   * @brief Parses an intersection / detour intersection / detour conditional.
   * @return The IfStatement AST node.
   * @throws DriveError on a syntax error.
   */
  StmtPtr parseIfStatement();

  /**
   * @brief Parses a function definition (mechanic).
   * @return The FunctionDef AST node.
   * @throws DriveError on a syntax error.
   */
  StmtPtr parseFunctionDef();

  /**
   * @brief Parses a return statement (pitstop).
   * @return The ReturnStatement AST node.
   * @throws DriveError on a syntax error.
   */
  StmtPtr parseReturnStatement();



  /**
   * @brief Parses a while loop statement (cruise_while).
   * @return The WhileStatement AST node.
   * @throws DriveError on a syntax error.
   */
  StmtPtr parseWhileStatement();

  /**
   * @brief Parses a full expression (entry point for precedence chain).
   * @return The expression's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseExpression();

  /**
   * @brief Parses logical OR (split).
   * @return The expression's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseLogicOr();

  /**
   * @brief Parses logical AND (merge).
   * @return The expression's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseLogicAnd();

  /**
   * @brief Parses equality comparisons (same_lane, diff_lane).
   * @return The expression's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseEquality();

  /**
   * @brief Parses ordering comparisons (slower_than, faster_than, etc.).
   * @return The expression's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseRelational();

  /**
   * @brief Parses addition, string concatenation, and subtraction.
   * @return The expression's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseAdditive();

  /**
   * @brief Parses multiplication, division, and modulus.
   * @return The term's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseTerm();

  /**
   * @brief Parses unary operators (brake, yield).
   * @return The unary expression's AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseUnary();

  /**
   * @brief Parses a literal, call, variable, mileage, seat access, or grouped
   *        expression.
   * @return The factor's AST node.
   * @throws DriveError if no valid operand is found.
   */
  ExprPtr parseFactor();

  /**
   * @brief Parses the argument list of a function call after its name.
   * @param name Already-consumed function identifier.
   * @return The FunctionCall AST node.
   * @throws DriveError on a syntax error.
   */
  ExprPtr parseFunctionCall(const std::string& name);
};

#endif  // PARSER_H_INCLUDED
