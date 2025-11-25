#include "Loan.h"
#include <gtest/gtest.h>

// Test normal EMI
TEST(EMI_Normal, Basic) {
    Loan loan(100000, 12, 360);
    EXPECT_NEAR((double)loan.monthlyEMI(), 1028.61, 1.0); // updated value
}


// Test invalid inputs
TEST(InvalidInput, NegativeValues) {
    EXPECT_FALSE(Loan::isValidPrincipal(-100));
    EXPECT_FALSE(Loan::isValidInterest(-5));
    EXPECT_FALSE(Loan::isValidTenure(0));
}

// Test large tenure
TEST(LargeTenure, NoOverflow) {
    Loan loan(1000000, 1, 100000);
    EXPECT_GT((double)loan.monthlyEMI(), 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
