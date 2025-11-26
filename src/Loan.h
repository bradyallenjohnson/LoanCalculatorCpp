#ifndef LOAN_H
#define LOAN_H

#include <string>

/**
 * @class Loan
 * @brief Represents a loan with amount, interest rate, and tenure.
 *
 * This class provides methods to read loan parameters from a config file,
 * validate them, and perform EMI calculations including total amount,
 * total interest, and monthly installment.
 */
class Loan {
private:
    long double loan_amount;      ///< Principal loan amount
    long double interest_rate;    ///< Annual interest rate in percentage
    long double number_of_years;  ///< Loan tenure in years

public:
    /**
     * @brief Construct a new Loan object.
     * @param amount Loan principal (defaults to 0.0 if skipped)
     * @param rate Annual interest rate (%) (defaults to 0.0 if skipped)
     * @param years Loan tenure in years (defaults to 0.0 if skipped)
     */
    Loan(long double amount = 0.0L, long double rate = 0.0L, long double years = 0.0L);

    /**
     * @brief Read default values from a configuration file.
     *
     * If the user skips inputs (amount <= 0, rate < 0, years <= 0),
     * values are loaded from the given config file.
     *
     * @param filename Path to the configuration file (e.g., "config.txt").
     */
    void readConfig(const std::string& filename);

    /**
     * @brief Validate loan parameters.
     * @return true if loan_amount > 0, interest_rate >= 0, and number_of_years > 0.
     * @return false otherwise.
     */
    bool isValid() const;

    /**
     * @brief Perform loan calculations.
     *
     * Computes total payable amount, total interest, and monthly installment.
     *
     * @param total_amount Output total amount payable over the loan tenure.
     * @param total_interest Output total interest payable.
     * @param monthly_amount Output monthly installment amount.
     */
    void calculate(long double& total_amount,
                   long double& total_interest,
                   long double& monthly_amount) const;

    /**
     * @brief Get the loan amount.
     * @return Loan principal.
     */
    long double getAmount() const { return loan_amount; }

    /**
     * @brief Get the interest rate.
     * @return Annual interest rate (%).
     */
    long double getRate() const { return interest_rate; }

    /**
     * @brief Get the loan tenure.
     * @return Number of years.
     */
    long double getYears() const { return number_of_years; }

    /**
     * @brief Set the loan amount.
     * @param amount New loan principal.
     */
    void setAmount(long double amount) { loan_amount = amount; }

    /**
     * @brief Set the interest rate.
     * @param rate New annual interest rate (%).
     */
    void setRate(long double rate) { interest_rate = rate; }

    /**
     * @brief Set the loan tenure.
     * @param years New number of years.
     */
    void setYears(long double years) { number_of_years = years; }
};

#endif
