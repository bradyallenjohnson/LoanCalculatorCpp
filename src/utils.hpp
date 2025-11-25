// utils.hpp

#pragma once
#include <string>

/**
 * @brief Validates that a numeric input is positive.
 *
 * @param n Reference to the number to validate.
 * @param name Name of the input (used in error messages).
 * @throws std::runtime_error if n < 0
 */
void validate(long double& n, const std::string& name);

/**
 * @brief Converts string to long double safely.
 *
 * @param s Input string.
 * @return Converted long double.
 * @throws std::invalid_argument if string cannot be converted.
 */
long double stringToLongDouble(const std::string& s);
