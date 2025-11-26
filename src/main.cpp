#include <iostream>
#include "Loan.h"
using namespace std;

/**
 * @file main.cpp
 * @brief Entry point for the Legacy Loan Calculator application.
 *
 * This file handles user input, initializes the Loan object,
 * validates parameters, performs calculations, and displays results.
 */

/**
 * @brief Main function of the Loan Calculator.
 *
 * Prompts the user for loan amount, interest rate, and tenure.
 * If values are skipped, defaults are read from config.txt.
 * Validates inputs, performs calculations, and prints results.
 *
 * @return int Returns 0 on success, 1 if invalid input is detected.
 */
int main() {
    long double amount = 0.0L, rate = 0.0L, years = 0.0L;

    cout << "\n Enter the loan amount (or 0 to skip): ";
    cin >> amount;

    cout << " Enter the interest rate (%) (or -1 to skip): ";
    cin >> rate;

    cout << " Enter the number of years (or 0 to skip): ";
    cin >> years;

    Loan loan(amount, rate, years);

    /// Read default values from config.txt if skipped
    loan.readConfig("config.txt");

    /// Validate inputs
    if (!loan.isValid()) {
        cerr << "\n Error: Invalid input values." << endl;
        return 1;
    }

    /// Perform calculations
    long double total_amount, total_interest, monthly_amount;
    loan.calculate(total_amount, total_interest, monthly_amount);

    /// Format output
    cout.setf(ios::fixed);
    cout.precision(2);

    cout << "\n Total amount to be paid: "   << total_amount;
    cout << "\n Total interest: "            << total_interest;
    cout << "\n Monthly amount to be paid: " << monthly_amount << endl;

    return 0;
}
