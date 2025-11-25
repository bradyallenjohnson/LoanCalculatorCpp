#include "loan.hpp"

long double calculateTotalAmount(long double principal, long double rate, long double years)
{
    return (years * principal) + (years * principal * (rate / 100.0));
}

long double calculateMonthlyAmount(long double totalAmount, long double years)
{
    return totalAmount / (years * 12);
}
