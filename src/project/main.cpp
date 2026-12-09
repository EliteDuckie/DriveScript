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
   program = “StartEngine”, { statement | comment }, “TurnOffEngine” ;
   statement = declaration | assignment | print | if_statement | while_statement
               | for_statement | function_def | return_statement ;
   declaration = type, identifier, “transport”, expression, “!” ; 
   assignment = identifier, “transport”, expression, “!” ;
   print = “radio”, expression, “!” ;
   type = “bus” | “car” | “train” ;
   boolean = “green-light” | “red-light” ;
   string = ‘“‘, { string_character }, ‘“‘ ;
   number = digit, { digit } ;
   identifier = letter, { letter | digit | “_”} ;
   expression = logical_expression ;
   logical_expression = relational_expression, { logical_operator,
                        relational_expression } ;
   logical_operator = “split” | “merge” ;
   relational_expression = arithmetic_expression, [ relational_operator,
                           arithmetic_expression ] ;
   relational_operator = "same_lane" | "diff_lane" | "slower_than" |
                          "faster_than" | "slower_match" | "faster_match" ; 
   arithmetic_expression = term, { (“accelerate” | “brake”), term };
   term = factor, { (“up-shift” | “down-shift” | “neutral”), factor } ;
   factor = number | boolean | string | identifier | “(“, expression, “)” |
            “brake”, factor | “yield”, factor | function_call | string_len |
            string_char ;
   if_statement = “intersection”, expression, block, { else_if_statement },
                  [ “detour”, block ];
   else_if_statement = “detour”, “intersection”, expression, block ;
   block = “{“ , { statement  | comment }, “}” ;
   while_statement = “cruise_while”, expression, block ;
   for_statement = “lap”, expression, “times”, block ;
   function_def = "mechanic", identifier, “(“, [parameter_list], “)”, block ; 
   parameter_list = type, identifier, { ",", type, identifier } ; 
   function_call = identifier, “(“, [argument_list], “)” ; 
   argument_list = expression, { ",", expression } ; 
   return_statement = "pitstop", expression, "!" ; 
   string_len = "mileage", “(“, expression, “)” ;
   string_char = identifier, "seat", "[", expression, "]" ; 
   comment = “bumper sticker”, { any_character_except_newline } ;
   digit = “0” | “1” | … | “9” ;
   letter = “A” | “B” | … | “Z” | “a” | “b” | … | “z” ;
   string_character = any_character_except_quote_or_newline ;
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

#include "DriveError.h"
#include "Environment.h"
#include "Lexer.h"
#include "Parser.h"
#include "Program.h"

/**
 * @brief Reads an entire file into a string.
 * @param path File to read.
 * @return The file's contents.
 * @throws DriveError if the file cannot be opened.
 */
static std::string readFile(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    throw DriveError("Cannot open file '" + path + "'");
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
  } catch (const DriveError& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  } catch (const std::exception& e) {
    std::cerr << "Error: Internal error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
