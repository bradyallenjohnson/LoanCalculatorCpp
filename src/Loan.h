#ifndef LOAN_H
#define LOAN_H

class Loan {
public:
    long double principal;
    long double annualInterestRate;
    long double months;

    Loan(long double p, long double rate, long double n);

    long double calculateMonthlyPayment();
};

#endif
