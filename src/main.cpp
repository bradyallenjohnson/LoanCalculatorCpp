#include <iostream>
#include "Loan.h"

using namespace std;

int main() {
    ull loan_amount, interest_rate, years;

    cout << "Enter loan amount: ";
    cin >> loan_amount;

    cout << "Enter interest rate: ";
    cin >> interest_rate;

    cout << "Enter years: ";
    cin >> years;

    ull total = calculateTotalAmount(loan_amount, interest_rate, years);
    ull monthly = calculateMonthlyAmount(total, years);

    cout << "\nTotal amount: " << total << endl;
    cout << "Total interest: " << total - (years * loan_amount) << endl;
    cout << "Monthly payment: " << monthly << endl;

    return 0;
}
