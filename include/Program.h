/**
 * @file Program.h
 * @brief Root of the AST: a whole DriveScript program.
 */
#ifndef PROGRAM_H_INCLUDED
#define PROGRAM_H_INCLUDED

#include <vector>

#include "Statement.h"

/**
 * @brief A whole program: a list of statements run in order.
 *        Grammar: @c program
 */
class Program {
 public:
  /**
   * @brief Creates a program.
   * @param s The program's statements, in order.
   */
  explicit Program(std::vector<StmtPtr> s);

  /**
   * @brief Runs every statement in order.
   * @param env The program's environment.
   * @throws DriveError if a top-level @c pitstop is executed outside a function
   *         or if any statement fails at runtime.
   */
  void run(Environment& env) const;

 private:
  std::vector<StmtPtr> statements;  ///< the program's statements
};

#endif  // PROGRAM_H_INCLUDED
