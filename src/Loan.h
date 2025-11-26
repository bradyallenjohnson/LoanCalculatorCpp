#ifndef LOAN_H
#define LOAN_H

#include <string>

class Loan {
private:
    long double loan_amount;
    long double interest_rate;
    long double number_of_years;

public:
    Loan(long double amount = 0.0L, long double rate = 0.0L, long double years = 0.0L);

    // Read defaults from config.txt if values are skipped
    void readConfig(const std::string& filename);

    // Validate inputs
    bool isValid() const;

    // Perform calculations
    void calculate(long double& total_amount,
                   long double& total_interest,
                   long double& monthly_amount) const;

    // Accessors
    long double getAmount() const { return loan_amount; }
    long double getRate() const { return interest_rate; }
    long double getYears() const { return number_of_years; }

    // Mutators
    void setAmount(long double amount) { loan_amount = amount; }
    void setRate(long double rate) { interest_rate = rate; }
    void setYears(long double years) { number_of_years = years; }
};

#endif
