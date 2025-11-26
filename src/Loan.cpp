#include "Loan.h"
#include <iostream>
#include <fstream>
using namespace std;

/**
 * @file Loan.cpp
 * @brief Implementation of the Loan class methods.
 *
 * Contains definitions for constructor, configuration reader,
 * validation, and calculation logic for loan EMI.
 */

/**
 * @brief Constructs a Loan object with given parameters.
 * @param amount Loan principal
 * @param rate Annual interest rate (%)
 * @param years Loan tenure in years
 */
Loan::Loan(long double amount, long double rate, long double years)
    : loan_amount(amount), interest_rate(rate), number_of_years(years) {}

/**
 * @brief Reads default loan values from a configuration file.
 *
 * If user input is skipped (amount <= 0, rate < 0, years <= 0),
 * values are loaded from the config file.
 *
 * @param filename Path to configuration file (e.g., "config.txt").
 */
void Loan::readConfig(const string& filename) {
    ifstream config(filename);
    if (config.is_open()) {
        string key;
        long double value;
        while (config >> key >> value) {
            if (key == "loan_amount" && loan_amount <= 0) loan_amount = value;
            else if (key == "interest_rate" && interest_rate < 0) interest_rate = value;
            else if (key == "number_of_years" && number_of_years <= 0) number_of_years = value;
        }
        config.close();
    }
}

/**
 * @brief Validates loan parameters.
 * @return true if loan_amount > 0, interest_rate >= 0, and number_of_years > 0
 * @return false otherwise
 */
bool Loan::isValid() const {
    return (loan_amount > 0 && interest_rate >= 0 && number_of_years > 0);
}

/**
 * @brief Performs loan calculations.
 *
 * Computes total payable amount, total interest, and monthly installment.
 *
 * @param total_amount Output total amount payable
 * @param total_interest Output total interest payable
 * @param monthly_amount Output monthly installment
 */
void Loan::calculate(long double& total_amount,
                     long double& total_interest,
                     long double& monthly_amount) const {
    long double months = number_of_years * 12.0L;
    total_amount = (number_of_years * loan_amount) +
                   (number_of_years * loan_amount * (interest_rate / 100.0L));
    monthly_amount = total_amount / months;
    total_interest = total_amount - (number_of_years * loan_amount);
}
