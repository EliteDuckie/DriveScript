/**
 * @file Token.h
 * @brief Token types produced by the Lexer and consumed by the Parser.
 */
#ifndef TOKEN_H_INCLUDED
#define TOKEN_H_INCLUDED

#include <string>

/** @brief The kinds of token the lexer can produce. */
enum class TokenType {
  Number,        ///< integer literal, e.g. 42
  String,        ///< string literal, e.g. "Hello World"
  TrueLiteral,   ///< keyword "green-light"
  FalseLiteral,  ///< keyword "red-light"
  Identifier,    ///< variable name, e.g. width
  IntType,       ///< keyword "car"
  BoolType,      ///< keyword "bus"
  StringType,    ///< keyword "train"
  Mileage,       ///< keyword "mileage"
  Print,         ///< keyword "radio"
  Plus,          ///< "accelerate"
  Minus,         ///< "brake"
  Multiply,      ///< "up-shift"
  Divide,        ///< "down-shift"
  Modulo,        ///< "neutral"
  EqualEqual,    ///< "same_lane"
  NotEqual,      ///< "diff_lane"
  Less,          ///< "slower_than"
  Greater,       ///< "faster_than"
  LessEqual,     ///< "slower_match"
  GreaterEqual,  ///< "faster_match"
  And,           ///< "merge"
  Or,            ///< "split"
  Not,           ///< "yield"
  If,            ///< keyword "intersection"
  Else,          ///< keyword "detour"
  While,         ///< keyword "cruise_while"
  Seat,          ///< keyword "seat"
  LBracket,      ///< keyword "["
  RBracket,      ///< keyword "]"
  Mechanic,      ///< keyword "mechanic" (function definition)
  Pitstop,       ///< keyword "pitstop" (return)
  Equals,        ///< "transport" (assignment '=')
  LParen,        ///< "("
  RParen,        ///< ")"
  LBrace,        ///< "{"
  RBrace,        ///< "}"
  Comma,         ///< ","
  Exclamation,   ///< "!" (end of statement)
  Start,         ///< keyword "StartEngine" marks beginning of program
  Stop,          ///< keyword "TurnOffEngine" marks end of program
  EndOfFile,     ///< marks the end of the token stream
  Comment        ///< temporary token returned by readWord in Lexer
};

/** @brief One token: its kind and the exact text it came from. */
struct Token {
  TokenType type;    ///< kind of token
  std::string text;  ///< source text of the token
};

#endif  // TOKEN_H_INCLUDED
