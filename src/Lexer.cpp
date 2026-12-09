/**
 * @file Lexer.cpp
 * @brief Implementation of Lexer.
 */
#include "Lexer.h"

#include <cctype>
#include <map>
#include <string>
#include <vector>

#include "DriveError.h"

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
    // Handle backslash escape sequences (\n, \t, and literal escaped chars),
    // without allowing a trailing backslash to swallow a newline.
    if (src[pos] == '\\' && pos + 1 < src.size() && src[pos + 1] != '\n') {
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
    throw DriveError("Out of Gas: Syntax error: unterminated string literal");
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

  static const std::map<std::string, TokenType> kKeywords = {
      {"car", TokenType::IntType},
      {"bus", TokenType::BoolType},
      {"train", TokenType::StringType},
      {"mileage", TokenType::Mileage},
      {"green-light", TokenType::TrueLiteral},
      {"red-light", TokenType::FalseLiteral},
      {"accelerate", TokenType::Plus},
      {"brake", TokenType::Minus},
      {"up-shift", TokenType::Multiply},
      {"down-shift", TokenType::Divide},
      {"neutral", TokenType::Modulo},
      {"same_lane", TokenType::EqualEqual},
      {"diff_lane", TokenType::NotEqual},
      {"slower_than", TokenType::Less},
      {"faster_than", TokenType::Greater},
      {"slower_match", TokenType::LessEqual},
      {"faster_match", TokenType::GreaterEqual},
      {"merge", TokenType::And},
      {"split", TokenType::Or},
      {"yield", TokenType::Not},
      {"intersection", TokenType::If},
      {"detour", TokenType::Else},
      {"mechanic", TokenType::Mechanic},
      {"pitstop", TokenType::Pitstop},
      {"transport", TokenType::Equals},
      {"radio", TokenType::Print},
      {"StartEngine", TokenType::Start},
      {"TurnOffEngine", TokenType::Stop},
      {"cruise_while", TokenType::While},
      {"seat", TokenType::Seat},
  };

  auto it = kKeywords.find(word);
  if (it != kKeywords.end()) {
    return {it->second, word};
  }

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
      throw DriveError(std::string(
          "Engine Failure: unexpected character '") + c + "'");
  }
}
