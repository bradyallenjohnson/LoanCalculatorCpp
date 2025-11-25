#ifndef LOAN_H
#define LOAN_H

using ull = unsigned long long;

ull calculateTotalAmount(ull loan_amount, ull interest_rate, ull years);
ull calculateMonthlyAmount(ull total_amount, ull years);

#endif
