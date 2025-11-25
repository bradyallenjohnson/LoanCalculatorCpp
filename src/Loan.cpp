#include "Loan.h"
#include <cmath>

Loan::Loan(long double p, long double rate, long double n){

	principal = p;
	annualInterestRate = rate;
	months = n;

}

long double Loan::calculateMonthlyPayment(){
    

	long double monthlyRate = annualInterestRate/1200.0;
	long double top = principal * monthlyRate * pow(1+monthlyRate, months);
	long double bottom = pow(1+monthlyRate, months) - 1;
	return top / bottom;

}