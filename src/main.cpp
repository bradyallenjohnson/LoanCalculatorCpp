#include <iostream>
#include <cmath>
#include <string>
#include "LoanCalculator.h" 

using namespace std;

bool isValidInput(long double amount, long double interest, int months) {
       cout << "DEBUG: Checking amount=" << amount << endl; // Temporary
    if (amount <= 0) {
        cout << "Error: Loan amount must be positive" << endl;
        return false;
    }
    if (interest < 0 || interest > 100) {
        cout << "Error: Interest rate must be between 0 and 100" << endl;
        return false;
    }
    if (months <= 0 || months > 600) {
        cout << "Error: Loan term must be between 1 and 600 months" << endl;
        return false;
    }
    return true;
}

int main(int argc, char *argv[]) {
    LoanCalculator calculator;
    long double amount = 0, interest = 0;
    int months = 0;

    // Command line parsing
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "-a" && i + 1 < argc) {
            amount = stod(argv[++i]);
        } else if (arg == "-i" && i + 1 < argc) {
            interest = stod(argv[++i]);
        } else if (arg == "-n" && i + 1 < argc) {
            months = stoi(argv[++i]);
        }
    }

    if (!isValidInput(amount, interest, months)) {
        return 1;
    }

    calculator.setAmount(amount);
    calculator.setInterest(interest);
    calculator.setPeriodTotal(months);
    
    long double payment = calculator.calculatePayment();

    cout << "Loan Amount: $" << amount << endl;
    cout << "Annual Interest Rate: " << interest << "%" << endl;
    cout << "Loan Term: " << months << " months" << endl;
    cout << "Monthly Payment: $" << payment << endl;

    return 0;
}