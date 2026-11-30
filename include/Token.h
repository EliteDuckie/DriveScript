/**
 * @file Token.h
 * @brief Token types produced by the Lexer and consumed by the Parser.
 */
#ifndef TOKEN_H_INCLUDED
#define TOKEN_H_INCLUDED

#include <string>

/** @brief The kinds of token the lexer can produce. */
enum class TokenType {
  Number,      ///< integer literal, e.g. 42
  Identifier,  ///< variable name, e.g. width
  IntType,      ///< keyword "car"
  BoolType,      ///< keyword "bus"
  StringType,      ///< keyword "train"
  Print,       ///< keyword "radio"
  Plus,        ///< "accelerate"
  Minus,       ///< "brake"
  Multiply,        ///< "up-shift"
  Divide,       ///< "down-shift"
  Equals,      ///< "transport" (assignment '=')
  LParen,      ///< "("
  RParen,      ///< ")"
  Exclamation,   ///< "!" (end of expression)
  Start,        ///< keyword "StartEngine" marks beginning of program
  Stop,         ///<  keyword "TurnOffEngine" marks end of program
  EndOfFile,    ///< marks the end of the token stream

  Comment       ///< temporary token to be returned by readWord in Lexer
};

/** @brief One token: its kind and the exact text it came from. */
struct Token {
  TokenType type;    ///< kind of token
  std::string text;  ///< source text of the token
};

#endif  // TOKEN_H_INCLUDED
