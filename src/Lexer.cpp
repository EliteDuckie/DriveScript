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
    }else if (std::isdigit(c)) {
      tokens.push_back(readNumber());
    } else if (std::isalpha(c)) {
      Token temp = readWord();
      if(temp.type != TokenType::Comment)
        tokens.push_back(temp);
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

Token Lexer::readWord() {
  size_t start = pos;
  while (pos < src.size() &&
         (std::isalnum(static_cast<unsigned char>(src[pos])) ||
          src[pos] == '_' || src[pos] == '-')) {
    ++pos;
  }
  std::string word = src.substr(start, pos - start);

  if (word == "bumperSticker") {  // comment: skip to end of line
    while (pos < src.size() && src[pos] != '\n') {
      ++pos;
    }
    return {TokenType::Comment, word};
  }

  if (word == "car") {
    return {TokenType::IntType, word};
  }
  if (word == "bus") {
    return {TokenType::BoolType, word};
  }
  if (word == "train") {
    return {TokenType::StringType, word};
  }
  
  if (word == "accelerate") {
    return {TokenType::Plus, word};
  }
  if (word == "brake") {
    return {TokenType::Minus, word};
  }
  if (word == "up-shift") {
    return {TokenType::Multiply, word};
  }
  if (word == "down-shift") {
    return {TokenType::Divide, word};
  }

  if (word == "transport") {
    return {TokenType::Equals, word};
  }


  if (word == "radio") {
    return {TokenType::Print, word};
  }

  if (word == "StartEngine") {
    return {TokenType::Start, word};
  }
  if (word == "TurnOffEngine") {
    return {TokenType::Stop, word};
  }


  return {TokenType::Identifier, word};
}

Token Lexer::readSymbol() {
  char c = src[pos++];
  switch (c) {
    case '(': return {TokenType::LParen, "("};
    case ')': return {TokenType::RParen, ")"};
    case '!': return {TokenType::Exclamation, "!"};
    default:
      throw CalcError(std::string
        ("Engine Failure: unexpected character '") + c + "'");
  }
}


//rules: var names must start with an alphabetic character
  //we allow hypen and underscore in identifiers


//error ideas:
  //car crash
  //out of gas
  //lost your keys
  //engine failure