/**
* @file unit_test.cpp
* @author Ramzan
* @brief Unit tests for Loan class using Google Test framework
*/
#include<gtest/gtest.h>
#include<cmath>
#include "../src/Loan.h"

using ld = long double;

/**
  * @class LoanTest
  * @brief Test fixture for Loan class tests
  * @details Provides a common setup for Loan object and comparison for each test
  */
class LoanTest : public ::testing::Test{
protected:
  Loan loan;  ///< Loan object for testing
  /**
    * @brief Compares two long double values within a specified tolerance
    * @param a First value
    * @param b Second value
    * @param tolerance Acceptable difference between the two values (default: 0.01)
    * @return true if values are within tolerance, false otherwise
    */
  bool compare(ld a, ld b, ld tolerance=0.01){
    return std::fabs(a - b) < tolerance;
  }
};

/**
* @brief Test for default constructor of Loan class
*/
 TEST_F(LoanTest, DefultConstructor){
  EXPECT_EQ(loan.getAmount(), 0.0);
  EXPECT_EQ(loan.getInterestRate(), 0.0);
  EXPECT_EQ(loan.getYears(), 0.0);
}

/**
* @brief Test for setters and getters of Loan class
*/
TEST_F(LoanTest, SettersGetters){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_EQ(loan.getAmount(), 10000.0);
  EXPECT_EQ(loan.getInterestRate(), 5.0);
  EXPECT_EQ(loan.getYears(), 10);
};

/**
* @brief Test for validation of a valid loan
*/
TEST_F(LoanTest, isValidTrue){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_TRUE(loan.isValid());
};

/**
* @brief Test validation returns false for negative amount 
*/
TEST_F(LoanTest, isValidFalseNegativeAmount){
  loan.setAmount(-10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_FALSE(loan.isValid());
}

/**
* @brief Test validation returns false for negative years 
*/
TEST_F(LoanTest, isValidFalseNegativeYears){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(-10);

  EXPECT_FALSE(loan.isValid());
};

/**
* @brief Test validation returns true for zero interest rate 
*/
TEST_F(LoanTest, isValidTrueZeroInterestRate){
  loan.setAmount(10000.0);
  loan.setInterestRate(0.0);
  loan.setYears(10);

 EXPECT_TRUE(loan.isValid());
};

/**
* @brief Test EMI calculation with zero interest rate 
*/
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

/**
* @brief Test EMI calculation with non-zero interest rate
*/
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

/**
 * @brief Test EMI calculation with high interest rate
*/
TEST_F(LoanTest, CalculateEMIHighInterestRate){
  loan.setAmount(502300.3);
  loan.setInterestRate(25.0);
  loan.setYears(3.5);
  loan.compute();

  EXPECT_GT(loan.getEMI(), 0.0);
  EXPECT_TRUE(compare(loan.getTotalPayment(), loan.getEMI() * 42, 0.1)); // 3.5 years * 12 months = 42 months
  EXPECT_TRUE(compare(loan.getTotalInterest(), loan.getTotalPayment() - 502300.3, 0.1)); // Total Interest
};

/**
* @brief Test EMI calculation with small loan amount
*/
TEST_F(LoanTest, CalculateEMISmallLoanAmount){
  loan.setAmount(500.0);
  loan.setInterestRate(10.0);
  loan.setYears(1.0);
  loan.compute();

  EXPECT_GT(loan.getEMI(), 0.0);
  EXPECT_TRUE(compare(loan.getTotalPayment(), loan.getEMI() * 12, 0.01)); // 1 year * 12 months = 12 months
  EXPECT_TRUE(compare(loan.getTotalInterest(), loan.getTotalPayment() - 500.0, 0.01)); // Total Interest
};

/**
* @brief Test loading configuration from a valid file
*/
TEST_F(LoanTest, LoadConfigSuccess){
  EXPECT_NO_THROW(loan.loadConfig("../config.txt")); 
};

/**
* @brief Test loading configuration from a non-existing file
*/
TEST_F(LoanTest, LoadConfigFileNotFound){
  EXPECT_THROW(loan.loadConfig("non_existing_config.txt"), std::runtime_error);
};

/**
* @brief Test total interest calculation
*/
TEST_F(LoanTest, TotalInterestCalculation){
  loan.setAmount(15000.0);
  loan.setInterestRate(7.5);
  loan.setYears(4.0);
  loan.compute();

  ld calculatedTotalInterest = loan.getTotalPayment() - loan.getAmount();
  EXPECT_TRUE(compare(loan.getTotalInterest(), calculatedTotalInterest));
};
