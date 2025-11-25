#include "Loan.h"
#include <cmath>

Loan::Loan(long double p, long double r, long long t) {
    principal = p;
    interestRate = r;
    tenure = t; // in months
}

// Standard amortized EMI formula
long double Loan::monthlyEMI() const {
    if (interestRate == 0) return principal / tenure;
    long double r = interestRate / 12 / 100.0; // monthly interest
    long double emi = (principal * r * std::pow(1 + r, tenure)) / (std::pow(1 + r, tenure) - 1);
    return emi;
}

bool Loan::isValidPrincipal(long double p) { return p > 0; }
bool Loan::isValidInterest(long double r) { return r >= 0; }
bool Loan::isValidTenure(long long t) { return t > 0; }
