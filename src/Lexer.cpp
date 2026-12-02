/**
 * @file Lexer.cpp
 * @brief Implementation of Lexer.
 */
#include "Lexer.h"

#include <cctype>
#include <string>
#include <vector>

#include "CalcError.h"

Lexer::Lexer(const std::string& source) : src(source) {}

std::vector<Token> Lexer::tokenize() {
  std::vector<Token> tokens;
  while (pos < src.size()) {
    unsigned char c = static_cast<unsigned char>(src[pos]);

    if (std::isspace(c)) {
      ++pos;
    } else if (std::isdigit(c)) {
      tokens.push_back(readNumber());
    } else if (c == '"') {
      tokens.push_back(readString());
    } else if (std::isalpha(c)) {
      Token temp = readWord();
      if (temp.type != TokenType::Comment) {
        tokens.push_back(temp);
      }
    } else {
      tokens.push_back(readSymbol());
    }
  }
  tokens.push_back({TokenType::EndOfFile, ""});
  return tokens;
}

Token Lexer::readNumber() {
  size_t start = pos;
  while (pos < src.size() &&
         std::isdigit(static_cast<unsigned char>(src[pos]))) {
    ++pos;
  }
  return {TokenType::Number, src.substr(start, pos - start)};
}

Token Lexer::readString() {
  ++pos;  // consume opening quote
  std::string value;
  while (pos < src.size() && src[pos] != '"' && src[pos] != '\n') {
    // Handle backslash escape sequences (\n, \t, and literal escaped chars).
    if (src[pos] == '\\' && pos + 1 < src.size()) {
      ++pos;
      if (src[pos] == 'n') {
        value.push_back('\n');
      } else if (src[pos] == 't') {
        value.push_back('\t');
      } else {
        value.push_back(src[pos]);
      }
      ++pos;
    } else {
      value.push_back(src[pos++]);
    }
  }
  if (pos >= src.size() || src[pos] != '"') {
    throw CalcError("Out of Gas: Syntax error: unterminated string literal");
  }
  ++pos;  // consume closing quote
  return {TokenType::String, value};
}

Token Lexer::readWord() {
  size_t start = pos;
  // Allow '-' and '_' inside words to match hyphenated/snake_case DriveScript
  // keywords (e.g. up-shift, green-light, same_lane) and identifiers.
  while (pos < src.size() &&
         (std::isalnum(static_cast<unsigned char>(src[pos])) ||
          src[pos] == '_' || src[pos] == '-')) {
    ++pos;
  }
  std::string word = src.substr(start, pos - start);

  if (word == "bumperSticker") {
    while (pos < src.size() && src[pos] != '\n') {
      ++pos;
    }
    return {TokenType::Comment, word};
  }
  if (word == "car") return {TokenType::IntType, word};
  if (word == "bus") return {TokenType::BoolType, word};
  if (word == "train") return {TokenType::StringType, word};
  if (word == "mileage") return {TokenType::Mileage, word};
  if (word == "green-light") return {TokenType::TrueLiteral, word};
  if (word == "red-light") return {TokenType::FalseLiteral, word};
  if (word == "accelerate") return {TokenType::Plus, word};
  if (word == "brake") return {TokenType::Minus, word};
  if (word == "up-shift") return {TokenType::Multiply, word};
  if (word == "down-shift") return {TokenType::Divide, word};
  if (word == "neutral") return {TokenType::Modulo, word};
  if (word == "same_lane") return {TokenType::EqualEqual, word};
  if (word == "diff_lane") return {TokenType::NotEqual, word};
  if (word == "slower_than") return {TokenType::Less, word};
  if (word == "faster_than") return {TokenType::Greater, word};
  if (word == "slower_match") return {TokenType::LessEqual, word};
  if (word == "faster_match") return {TokenType::GreaterEqual, word};
  if (word == "merge") return {TokenType::And, word};
  if (word == "split") return {TokenType::Or, word};
  if (word == "yield") return {TokenType::Not, word};
  if (word == "intersection") return {TokenType::If, word};
  if (word == "detour") return {TokenType::Else, word};
  if (word == "mechanic") return {TokenType::Mechanic, word};
  if (word == "pitstop") return {TokenType::Pitstop, word};
  if (word == "transport") return {TokenType::Equals, word};
  if (word == "radio") return {TokenType::Print, word};
  if (word == "StartEngine") return {TokenType::Start, word};
  if (word == "TurnOffEngine") return {TokenType::Stop, word};
  if (word == "cruise_while") return {TokenType::While, word};
  if (word == "seat") return {TokenType::Seat, word};

  return {TokenType::Identifier, word};
}

Token Lexer::readSymbol() {
  char c = src[pos++];
  switch (c) {
    case '(': return {TokenType::LParen, "("};
    case ')': return {TokenType::RParen, ")"};
    case '{': return {TokenType::LBrace, "{"};
    case '}': return {TokenType::RBrace, "}"};
    case '[': return {TokenType::LBracket, "["};
    case ']': return {TokenType::RBracket, "]"};
    case ',': return {TokenType::Comma, ","};
    case '!': return {TokenType::Exclamation, "!"};
    default:
      throw CalcError(std::string(
          "Engine Failure: unexpected character '") + c + "'");
  }
}
