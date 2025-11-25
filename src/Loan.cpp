#include "Loan.h"
#include <cstdint>

typedef unsigned long long ull;

ull calculateTotalAmount(ull loan_amount, ull interest_rate, ull years) {
    double interest = years * loan_amount * (interest_rate / 100.0);
    return (years * loan_amount) + interest;
}

ull calculateMonthlyAmount(ull total_amount, ull years) {
    return total_amount / (years * 12);
}
