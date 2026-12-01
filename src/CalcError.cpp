/**
 * @file CalcError.cpp
 * @brief Implementation of CalcError.
 */
#include "CalcError.h"

#include <string>

CalcError::CalcError(const std::string& message)
    : std::runtime_error(message) {}
