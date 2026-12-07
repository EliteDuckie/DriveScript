/**
 * @file CalcError.h
 * @brief Exception type for errors in the user's DriveScript program.
 */
#ifndef CALC_ERROR_H_INCLUDED
#define CALC_ERROR_H_INCLUDED

#include <stdexcept>
#include <string>

/**
 * @brief Error in the user's program (bad syntax, undeclared variable,
 *        division by zero).
 *
 * main() catches it and prints the message, so the interpreter never crashes
 * with an unhandled C++ exception.
 */
class CalcError : public std::runtime_error {
 public:
  /**
   * @brief Creates an error.
   * @param message Description shown to the user.
   */
  explicit CalcError(const std::string& message);
};

#endif  // CALC_ERROR_H_INCLUDED
