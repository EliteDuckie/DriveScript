/**
 * @file main.cpp
 * @brief Entry point for the DriveScript interpreter.
 *
 * DriveScript is a driving-themed domain-specific language implemented as a
 * three-stage tree-walk interpreter (Lexer -> Parser -> Evaluator) using the
 * Interpreter design pattern. It supports typed values (car/int, bus/bool,
 * train/string), arithmetic, modulus, relational and logical operators, string
 * operations, block-scoped conditionals, while loops, and recursive functions.
 *
 * @par Grammar (EBNF)
 * @verbatim
   program      = "StartEngine", { statement }, "TurnOffEngine" ;
   statement    = declaration | assignment | print | if_statement
                | while_statement | function_def | return_statement ;
   declaration  = type, identifier, "transport", expression, "!" ;
   assignment   = identifier, "transport", expression, "!" ;
   print        = "radio", expression, "!" ;
   type         = "car" | "bus" | "train" ;
   if_statement = "intersection", expression, block,
                  { "detour", "intersection", expression, block },
                  [ "detour", block ] ;
   while_statement = "cruise_while", expression, block ;
   block        = "{", { statement }, "}" ;
   function_def = "mechanic", identifier, "(", [ param_list ], ")", block ;
   param_list   = type, identifier, { ",", type, identifier } ;
   return_statement = "pitstop", expression, "!" ;
   expression   = logic_or ;
   logic_or     = logic_and, { "split", logic_and } ;
   logic_and    = equality, { "merge", equality } ;
   equality     = relational, { ( "same_lane" | "diff_lane" ), relational } ;
   relational   = additive, { ( "slower_than" | "faster_than"
                  | "slower_match" | "faster_match" ), additive } ;
   additive     = term, { ( "accelerate" | "brake" ), term } ;
   term         = unary, { ( "up-shift" | "down-shift" | "neutral" ), unary } ;
   unary        = ( "brake" | "yield" ), unary | factor ;
   factor       = number | string | boolean | string_len | function_call
                | string_char | identifier | "(", expression, ")" ;
   string_len   = "mileage", "(", expression, ")" ;
   string_char  = identifier, "seat", "[", expression, "]" ;
   function_call = identifier, "(", [ expression, { ",", expression } ], ")" ;
   boolean      = "green-light" | "red-light" ;
   comment      = "bumperSticker", { any character except newline } ;
   @endverbatim
 *
 * Precedence (highest to lowest): unary (brake/yield) > up-shift/down-shift/
 * neutral > accelerate/brake > relational > equality > merge > split.
 */
#include <exception>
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
int main(int argc, char** argv) {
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
  } catch (const std::exception& e) {
    std::cerr << "Error: Internal error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
