#include<gtest/gtest.h>
#include "../src/loan.hpp"
#include "../src/utils.hpp"
#include <stdexcept> // for std::runtime_error

// ------------------------
// Normal EMI Calculation
// ------------------------
TEST(LoanTest, NormalEMICalculation)
{
    long double loanAmount = 100000;
    long double interestRate = 10;
    long double numberOfYears = 5;

    long double totalAmount = calculateTotalAmount(loanAmount, interestRate, numberOfYears);
    long double monthlyAmount = calculateMonthlyAmount(totalAmount, numberOfYears);

    EXPECT_NEAR(totalAmount, 150000.0, 0.01); // 100000 + 50,000 interest
    EXPECT_NEAR(monthlyAmount, 2500.0, 0.01); // 150000 / 60 months
}

// ------------------------
// Invalid Input Handling
// ------------------------
TEST(LoanTest, InvalidInputHandling)
{
    long double negativeLoan = -50000;
    EXPECT_THROW(validate(negativeLoan, "loan amount"), std::runtime_error);

    long double negativeRate = -10;
    EXPECT_THROW(validate(negativeRate, "interest rate"), std::runtime_error);

    long double negativeYears = -3;
    EXPECT_THROW(validate(negativeYears, "number of years"), std::runtime_error);
}

// ------------------------
// Large Tenure Calculation
// ------------------------
TEST(LoanTest, LargeTenure)
{
    long double loanAmount = 1000000;
    long double interestRate = 5;
    long double numberOfYears = 1000; // very large tenure

    long double totalAmount = calculateTotalAmount(loanAmount, interestRate, numberOfYears);
    long double monthlyAmount = calculateMonthlyAmount(totalAmount, numberOfYears);

    EXPECT_GT(totalAmount, 0);
    EXPECT_GT(monthlyAmount, 0);
}

// ------------------------
// Main for running tests
// ------------------------
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
