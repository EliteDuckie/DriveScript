/**
 * @file DriveError.h
 * @brief Exception type for errors in the user's DriveScript program.
 */
#ifndef DRIVE_ERROR_H_INCLUDED
#define DRIVE_ERROR_H_INCLUDED

#include <stdexcept>
#include <string>

/**
 * @brief Error in the user's program (bad syntax, undeclared variable,
 *        division by zero).
 *
 * main() catches it and prints the message, so the interpreter never crashes
 * with an unhandled C++ exception.
 */
class DriveError : public std::runtime_error {
 public:
  /**
   * @brief Creates an error.
   * @param message Description shown to the user.
   */
  explicit DriveError(const std::string& message);
};

#endif  // DRIVE_ERROR_H_INCLUDED
