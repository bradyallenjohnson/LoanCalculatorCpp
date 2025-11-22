/**
 * @file Loan.h
 * @brief Header file for LoanCalculator class
 * @version 1.0
 * @date 2024
 */

#ifndef LOAN_H
#define LOAN_H

#include <string>
#include <stdexcept>

using namespace std;

/**
 * @class LoanCalculator
 * @brief Calculates loan EMI, interest, and other financial metrics
 * 
 * This class provides methods to calculate monthly payments (EMI),
 * loan balances, and other financial calculations for loans.
 * It includes input validation and handles edge cases like zero interest.
 */
class LoanCalculator {
private:
    double amount;          ///< Principal loan amount
    double interest;        ///< Yearly interest rate in percentage
    double payment;         ///< Monthly payment amount
    int periodTotal;        ///< Total loan period in months
    int periodElapsed;      ///< Number of payments made so far
    double initialPayment;  ///< Initial down payment
    double openingFee;      ///< Fixed opening fee
    double openingPercent;  ///< Opening fee as percentage of loan amount

    /**
     * @brief Validates all input parameters
     * @throws invalid_argument if any input is invalid
     */
    void validateInputs() const;

public:
    /**
     * @brief Default constructor
     */
    LoanCalculator();
    
    // Setters
    /**
     * @brief Set the loan amount
     * @param amt Loan amount (must be positive)
     */
    void setAmount(double amt);
    
    /**
     * @brief Set the yearly interest rate
     * @param intr Interest rate in percentage (e.g., 12.0 for 12%)
     */
    void setInterest(double intr);
    
    /**
     * @brief Set the monthly payment amount
     * @param pmt Monthly payment amount
     */
    void setPayment(double pmt);
    
    /**
     * @brief Set the total loan period
     * @param period Loan period in months (must be positive)
     */
    void setPeriodTotal(int period);
    
    void setPeriodElapsed(int period);
    void setInitialPayment(double pmt);
    void setOpeningFee(double fee);
    void setOpeningPercent(double percent);

    // Getters
    double getPeriodTotal() const;
    double getOpeningPercent() const;
    double getOpeningFee() const;

    /**
     * @brief Calculate monthly payment (EMI)
     * @return Monthly payment amount
     * @throws invalid_argument if inputs are invalid
     */
    double calculatePayment();
    
    /**
     * @brief Convert calculator state to string
     * @return Formatted string with all set values
     */
    string toString() const;
};

#endif