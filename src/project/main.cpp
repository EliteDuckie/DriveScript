/**
 * @file main.cpp
 * @brief Entry point for the Calc starter interpreter.
 *
 * Calc is a worked example of the three stages every project interpreter
 * needs (lexer -> parser -> evaluator) and of the Interpreter design pattern.
 * It deliberately supports very little, so that your group's own language
 * is not already written for you. It has no conditionals, loops, functions,
 * strings or booleans. Adding those is your job.
 *
 * @par Grammar (EBNF)
 * @verbatim
   program     = { statement } ;
   statement   = declaration | assignment | print ;
   declaration = "let", identifier, "=", expression, ";" ;
   assignment  = identifier, "=", expression, ";" ;
   print       = "print", expression, ";" ;
   expression  = term, { ( "+" | "-" ), term } ;
   term        = factor, { ( "*" | "/" ), factor } ;
   factor      = number | identifier | "(", expression, ")" | "-", factor ;
   identifier  = letter, { letter | digit | "_" } ;
   number      = digit, { digit } ;
   comment     = "#", { any character except newline } ;   (ignored)
   @endverbatim
 *
 * Precedence: unary minus > * / > + - ; binary operators are
 * left-associative. All values are 64-bit integers.
 */
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "CalcError.h"
#include "Environment.h"
#include "Lexer.h"
#include "Parser.h"
#include "Program.h"

/**
 * @brief Reads an entire file into a string.
 * @param path File to read.
 * @return The file's contents.
 * @throws CalcError if the file cannot be opened.
 */
static std::string readFile(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    throw CalcError("Cannot open file '" + path + "'");
  }
  std::stringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

/**
 * @brief Entry point. Usage: <tt>calc \<source-file\></tt>
 * @param argc Number of command-line arguments.
 * @param argv Command-line arguments; argv[1] is the source file.
 * @return 0 on success, 1 on any error.
 */
int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <source-file>\n";
    return 1;
  }
  try {
    std::string source = readFile(argv[1]);
    std::vector<Token> tokens = Lexer(source).tokenize();  // stage 1
    Program program = Parser(tokens).parseProgram();       // stage 2
    Environment globals;
    program.run(globals);                                  // stage 3
  } catch (const CalcError& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
