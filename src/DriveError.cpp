/**
 * @file DriveError.cpp
 * @brief Implementation of DriveError.
 */
#include "DriveError.h"

#include <string>

DriveError::DriveError(const std::string& message)
    : std::runtime_error(message) {}
