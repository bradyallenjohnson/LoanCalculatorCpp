#include <iostream>
#include "Loan.h"

using namespace std;

int main() {
    long double loan_amount, interest_rate;
    long long years;

    cout << "Enter loan amount: ";
    cin >> loan_amount;

    cout << "Enter interest rate (%): ";
    cin >> interest_rate;

    cout << "Enter years: ";
    cin >> years;

    long long months = years * 12;
    Loan loan(loan_amount, interest_rate, months);

    long double monthly = loan.monthlyEMI();
    long double total = monthly * months;

    cout << "\nTotal amount: " << total << endl;
    cout << "Total interest: " << total - loan_amount << endl;
    cout << "Monthly payment: " << monthly << endl;

    return 0;
}
