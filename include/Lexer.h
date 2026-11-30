/**
 * @file Lexer.h
 * @brief Stage 1 of the interpreter: turns source text into tokens.
 */
#ifndef LEXER_H_INCLUDED
#define LEXER_H_INCLUDED

#include <string>
#include <vector>

#include "Token.h"

/** @brief Converts source text into a sequence of tokens. */
class Lexer {
 public:
  /**
   * @brief Creates a lexer over a program.
   * @param source The complete text of the program.
   */
  explicit Lexer(const std::string& source);

  /**
   * @brief Scans the whole source.
   *
   * Whitespace is skipped, and a @c # starts a comment that runs to the end
   * of the line.
   * @return The tokens, ending with an EndOfFile token.
   * @throws CalcError if an unrecognized character is found.
   */
  std::vector<Token> tokenize();

 private:
  std::string src;  ///< the program text
  size_t pos = 0;   ///< index of the next character to examine

  /**
   * @brief Reads a run of digits.
   * @return A Number token.
   */
  Token readNumber();

  /**
   * @brief Reads a word and decides whether it is a keyword or an identifier.
   * @return A Let, Print or Identifier token.
   */
  Token readWord();

  /**
   * @brief Reads a single-character operator or punctuation mark.
   * @return The matching token.
   * @throws CalcError if the character is not part of the language.
   */
  Token readSymbol();
};

#endif  // LEXER_H_INCLUDED
