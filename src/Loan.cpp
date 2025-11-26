#include "Loan.h"
#include <iostream>
#include <fstream>
using namespace std;

Loan::Loan(long double amount, long double rate, long double years)
    : loan_amount(amount), interest_rate(rate), number_of_years(years) {}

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

bool Loan::isValid() const {
    return (loan_amount > 0 && interest_rate >= 0 && number_of_years > 0);
}

void Loan::calculate(long double& total_amount,
                     long double& total_interest,
                     long double& monthly_amount) const {
    long double months = number_of_years * 12.0L;
    total_amount = (number_of_years * loan_amount) +
                   (number_of_years * loan_amount * (interest_rate / 100.0L));
    monthly_amount = total_amount / months;
    total_interest = total_amount - (number_of_years * loan_amount);
}
