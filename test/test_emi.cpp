#include "Loan.h"
#include <gtest/gtest.h>

TEST(EMITest, NormalCalculation) {
    Loan l(100000, 12, 360);
    EXPECT_NEAR(l.calculateMonthlyPayment(), 1028.61, 1);
}

TEST(ValidationTest, InvalidPrincipal) {
    EXPECT_THROW(Loan(-5000, 12, 12), std::invalid_argument);
}

TEST(OverflowTest, LargeTenure) {
    Loan l(100000, 12, 1200);
    EXPECT_GT(l.calculateMonthlyPayment(), 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
