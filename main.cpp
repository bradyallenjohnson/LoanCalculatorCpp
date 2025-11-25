#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include "LoanCalculator.h"

// Function to print usage instructions
void printUsage() {
    std::cout << "Usage: ./calc -cp -a <amount> -i <annualRatePercent> -n <numMonths>" << std::endl;
}

// Function to parse arguments
bool parseArgs(int argc, char* argv[], double &amount, double &annualRate, int &months) {
    if (argc < 7) {
        printUsage();
        return false;
    }

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-a" && i + 1 < argc) {
            amount = std::atof(argv[++i]);
        } else if (arg == "-i" && i + 1 < argc) {
            annualRate = std::atof(argv[++i]);
        } else if (arg == "-n" && i + 1 < argc) {
            months = std::atoi(argv[++i]);
        }
    }
    return true;
}

// Function to compute monthly payment
double computePayment(double amount, double annualRate, int months) {
    double monthlyRate = annualRate / 12.0 / 100.0;
    if (monthlyRate == 0) {
        return amount / months;
    }
    return (amount * monthlyRate) / (1 - std::pow(1 + monthlyRate, -months));
}

int main(int argc, char* argv[]) {
    std::cout << "Legacy Loan Calculator (Console Version)" << std::endl;
    std::cout << "Processed by Roll No: 24P-3014" << std::endl;

    double amount = 0.0;
    double annualRate = 0.0;
    int months = 0;

    if (!parseArgs(argc, argv, amount, annualRate, months)) {
        return 1;
    }

    double payment = computePayment(amount, annualRate, months);

    std::cout.setf(std::ios::fixed);
    std::cout.precision(2);
    std::cout << "Monthly Payment: " << payment << std::endl;

    return 0;
}
