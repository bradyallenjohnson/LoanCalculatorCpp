#include "Loan.h"
#include <gtest/gtest.h>

TEST(EMITest, NormalCalculation) {
    Loan l(100000, 12, 360);
    EXPECT_NEAR(l.calculateMonthlyPayment(), 1028.61, 1);
}

TEST(ValidationTest, InvalidPrincipal) {
    Loan l(-5000, 12, 12);
    EXPECT_TRUE(l.principal < 0);
}

TEST(OverflowTest, LargeTenure) {
    Loan l(100000, 12, 1200);
    long double emi = l.calculateMonthlyPayment();
    EXPECT_TRUE(emi > 0);
}