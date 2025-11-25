#include<gtest/gtest.h>
#include<cmath>
#include "../src/Loan.h"

using ld = long double;

class LoanTest : public ::testing::Test{
protected:
  Loan loan;
  // compare function to compare two doubles with a tolerance
  bool compare(ld a, ld b, ld tolerance=0.01){
    return std::fabs(a - b) < tolerance;
  }
};

// Test 1: Test constructor(all to 0)
 TEST_F(LoanTest, DefultConstructor){
  EXPECT_EQ(loan.getAmount(), 0.0);
  EXPECT_EQ(loan.getInterestRate(), 0.0);
  EXPECT_EQ(loan.getYears(), 0.0);
}

// Test 2: Test with setters and getters
TEST_F(LoanTest, SettersGetters){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_EQ(loan.getAmount(), 10000.0);
  EXPECT_EQ(loan.getInterestRate(), 5.0);
  EXPECT_EQ(loan.getYears(), 10);
};

// Test 3: Validation Test of loan
TEST_F(LoanTest, isValidTrue){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_TRUE(loan.isValid());
};

// Test 4: Validation Test of loan with negative amount 
TEST_F(LoanTest, isValidFalseNegativeAmount){
  loan.setAmount(-10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_FALSE(loan.isValid());
}

// Test 5: Validation Test of loan with Negative years
TEST_F(LoanTest, isValidFalseNegativeYears){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(-10);

  EXPECT_FALSE(loan.isValid());
};

// Test 6: Validation Test with 0 interest rate
TEST_F(LoanTest, isValidTrueZeroInterestRate){
  loan.setAmount(10000.0);
  loan.setInterestRate(0.0);
  loan.setYears(10);

 EXPECT_TRUE(loan.isValid());
};

// Test 7: Test EMI calculation with 0 interest rate 
TEST_F(LoanTest, CalculateEMIZeroInterestRate){
  loan.setAmount(12000.0);
  loan.setInterestRate(0.0);
  loan.setYears(5.0);
  loan.compute();

  // EMI = Principal / (Years * 12) = 12000 / (5 * 12) = 200.0
  // Total Payment = Principal = 12000.0
  // Total Interest = 0.0

  EXPECT_TRUE(compare(loan.getEMI(), 200.0));
  EXPECT_TRUE(compare(loan.getTotalPayment(), 12000.0));
  EXPECT_TRUE(compare(loan.getTotalInterest(), 0.0));
};

// Test 8: Test EMI calculation with non-zero interest rate 
TEST_F(LoanTest, CalculateEMINonZeroInterestRate){
  loan.setAmount(10000.0);
  loan.setInterestRate(12.0);
  loan.setYears(5.0);
  loan.compute();

  // 10000 principal, 12% annual interest, 5 years = EMI: 222.44, Total Payment: 13346.4, Total Interest: 3346.4

  EXPECT_TRUE(compare(loan.getEMI(), 222.44, 1.0));
  EXPECT_TRUE(compare(loan.getTotalPayment(), 13346.4, 10.0));
  EXPECT_TRUE(compare(loan.getTotalInterest(), 3346.4, 10.0));
};

// Test 9 : Test EMI calculation with high interest rate
TEST_F(LoanTest, CalculateEMIHighInterestRate){
  loan.setAmount(502300.3);
  loan.setInterestRate(25.0);
  loan.setYears(3.5);
  loan.compute();

  EXPECT_GT(loan.getEMI(), 0.0);
  EXPECT_TRUE(compare(loan.getTotalPayment(), loan.getEMI() * 42, 0.1)); // 3.5 years * 12 months = 42 months
  EXPECT_TRUE(compare(loan.getTotalInterest(), loan.getTotalPayment() - 502300.3, 0.1)); // Total Interest
};

// Test 10: Test EMI calculation with small loan amount
TEST_F(LoanTest, CalculateEMISmallLoanAmount){
  loan.setAmount(500.0);
  loan.setInterestRate(10.0);
  loan.setYears(1.0);
  loan.compute();

  EXPECT_GT(loan.getEMI(), 0.0);
  EXPECT_TRUE(compare(loan.getTotalPayment(), loan.getEMI() * 12, 0.01)); // 1 year * 12 months = 12 months
  EXPECT_TRUE(compare(loan.getTotalInterest(), loan.getTotalPayment() - 500.0, 0.01)); // Total Interest
};

// Test 11: Test with loading from config file
TEST_F(LoanTest, LoadConfigSuccess){
  EXPECT_NO_THROW(loan.loadConfig("../config.txt")); 
};

// Test 12: Test with loading from non-existing config file
TEST_F(LoanTest, LoadConfigFileNotFound){
  EXPECT_THROW(loan.loadConfig("non_existing_config.txt"), std::runtime_error);
};

// TEST 13: Test that total interest 
TEST_F(LoanTest, TotalInterestCalculation){
  loan.setAmount(15000.0);
  loan.setInterestRate(7.5);
  loan.setYears(4.0);
  loan.compute();

  ld calculatedTotalInterest = loan.getTotalPayment() - loan.getAmount();
  EXPECT_TRUE(compare(loan.getTotalInterest(), calculatedTotalInterest));
};
