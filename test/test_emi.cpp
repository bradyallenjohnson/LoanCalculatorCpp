#include <gtest/gtest.h>
#include "LoanCalculator.h"
#include <cmath>

const float EPSILON = 1e-2;

TEST(LoanCalculatorTest, NormalEMICalculation) {
    LoanCalculator loan;
    loan.setAmount(3500);
    loan.setInterest(6);
    loan.setPeriodTotal(36);

    float payment = loan.calculatePayment();
    float i = 0.06 / 12.0;
    float expected = i*3500 / (1 - pow(1+i, -36));
    EXPECT_NEAR(payment, expected, EPSILON);
}

TEST(LoanCalculatorTest, InvalidInputHandling) {
    LoanCalculator loan;

    loan.setAmount(-1000);
    loan.setInterest(5);
    loan.setPeriodTotal(12);
    float payment1 = loan.calculatePayment();
    EXPECT_TRUE(payment1 <= 0);

    loan.reset();
    loan.setAmount(1200);
    loan.setInterest(0);
    loan.setPeriodTotal(12);
    float payment2 = loan.calculatePayment();
    EXPECT_NEAR(payment2, 100, EPSILON);
}

TEST(LoanCalculatorTest, LargeTenureCalculation) {
    LoanCalculator loan;
    loan.setAmount(50000);
    loan.setInterest(7);
    loan.setPeriodTotal(360);

    float payment = loan.calculatePayment();
    EXPECT_GT(payment, 0);
    float balance = loan.calculateLoanBalance();
    EXPECT_GT(balance, 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}