// loan.hpp

#pragma once

/**
 * @brief Calculates the total amount to be paid on a loan.
 *
 * @param loanAmount Principal amount of the loan.
 * @param annualRate Annual interest rate in percentage.
 * @param years Number of years for the loan.
 * @return Total amount including interest.
 */
long double calculateTotalAmount(long double loanAmount, long double annualRate, long double years);

/**
 * @brief Calculates the monthly payment based on total amount.
 *
 * @param totalAmount Total amount including interest.
 * @param years Number of years.
 * @return Monthly payment amount.
 */
long double calculateMonthlyAmount(long double totalAmount, long double years);
