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
   * Whitespace is skipped, and @c bumperSticker starts a comment that runs to
   * the end of the line.
   * @return The tokens, ending with an EndOfFile token.
   * @throws DriveError if an unrecognized character or unterminated string is
   *         found.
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
   * @brief Reads a double-quoted string literal.
   * @return A String token containing the unquoted text.
   * @throws DriveError if the string is not closed before newline or EOF.
   */
  Token readString();

  /**
   * @brief Reads a word and decides whether it is a keyword or an identifier.
   * @return The matching keyword, Comment, or Identifier token.
   */
  Token readWord();

  /**
   * @brief Reads a single-character punctuation mark.
   * @return The matching token.
   * @throws DriveError if the character is not part of the language.
   */
  Token readSymbol();
};

#endif  // LEXER_H_INCLUDED
