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
  */
class LoanTest : public ::testing::Test{
protected:
  Loan loan;
  
  bool compare(ld a, ld b, ld tolerance=0.01){
    return std::fabs(a - b) < tolerance;
  }
};

/**
* @brief Test default constructor initializes to zero
*/
TEST_F(LoanTest, DefaultConstructor){
  EXPECT_EQ(loan.getAmount(), 0.0);
  EXPECT_EQ(loan.getInterestRate(), 0.0);
  EXPECT_EQ(loan.getYears(), 0.0);
}

/**
* @brief Test setters and getters with valid values
*/
TEST_F(LoanTest, SettersGetters){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_EQ(loan.getAmount(), 10000.0);
  EXPECT_EQ(loan.getInterestRate(), 5.0);
  EXPECT_EQ(loan.getYears(), 10);
}

/**
* @brief Test validation returns true for valid parameters
*/
TEST_F(LoanTest, isValidTrue){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_TRUE(loan.isValid());
}

/**
* @brief Test that negative amount throws exception
*/
TEST_F(LoanTest, NegativeAmountThrowsException){
  EXPECT_THROW(loan.setAmount(-10000.0), std::invalid_argument);
}

/**
* @brief Test that negative years throws exception
*/
TEST_F(LoanTest, NegativeYearsThrowsException){
  EXPECT_THROW(loan.setYears(-10), std::invalid_argument);
}

/**
* @brief Test that negative interest rate throws exception
*/
TEST_F(LoanTest, NegativeRateThrowsException){
  EXPECT_THROW(loan.setInterestRate(-5.0), std::invalid_argument);
}

/**
* @brief Test validation returns false for zero amount
*/
TEST_F(LoanTest, isValidFalseZeroAmount){
  loan.setInterestRate(5.0);
  loan.setYears(10);

  EXPECT_FALSE(loan.isValid());
}

/**
* @brief Test validation returns false for zero years
*/
TEST_F(LoanTest, isValidFalseZeroYears){
  loan.setAmount(10000.0);
  loan.setInterestRate(5.0);

  EXPECT_FALSE(loan.isValid());
}

/**
* @brief Test validation accepts zero interest rate
*/
TEST_F(LoanTest, isValidTrueZeroInterestRate){
  loan.setAmount(10000.0);
  loan.setInterestRate(0.0);
  loan.setYears(10);

  EXPECT_TRUE(loan.isValid());
}

/**
* @brief Test EMI calculation with zero interest
*/
TEST_F(LoanTest, CalculateEMIZeroInterestRate){
  loan.setAmount(12000.0);
  loan.setInterestRate(0.0);
  loan.setYears(5.0);
  loan.compute();

  EXPECT_TRUE(compare(loan.getEMI(), 200.0));
  EXPECT_TRUE(compare(loan.getTotalPayment(), 12000.0));
  EXPECT_TRUE(compare(loan.getTotalInterest(), 0.0));
}

/**
* @brief Test EMI calculation with standard interest
*/
TEST_F(LoanTest, CalculateEMINonZeroInterestRate){
  loan.setAmount(10000.0);
  loan.setInterestRate(12.0);
  loan.setYears(5.0);
  loan.compute();

  EXPECT_TRUE(compare(loan.getEMI(), 222.44, 1.0));
  EXPECT_TRUE(compare(loan.getTotalPayment(), 13346.4, 10.0));
  EXPECT_TRUE(compare(loan.getTotalInterest(), 3346.4, 10.0));
}

/**
* @brief Test EMI calculation with high interest
*/
TEST_F(LoanTest, CalculateEMIHighInterestRate){
  loan.setAmount(502300.3);
  loan.setInterestRate(25.0);
  loan.setYears(3.5);
  loan.compute();

  EXPECT_GT(loan.getEMI(), 0.0);
  EXPECT_TRUE(compare(loan.getTotalPayment(), loan.getEMI() * 42, 0.1));
  EXPECT_TRUE(compare(loan.getTotalInterest(), loan.getTotalPayment() - 502300.3, 0.1));
}

/**
* @brief Test EMI calculation with small amount
*/
TEST_F(LoanTest, CalculateEMISmallLoanAmount){
  loan.setAmount(500.0);
  loan.setInterestRate(10.0);
  loan.setYears(1.0);
  loan.compute();

  EXPECT_GT(loan.getEMI(), 0.0);
  EXPECT_TRUE(compare(loan.getTotalPayment(), loan.getEMI() * 12, 0.01));
  EXPECT_TRUE(compare(loan.getTotalInterest(), loan.getTotalPayment() - 500.0, 0.01));
}

/**
* @brief Test loading valid config file
*/
TEST_F(LoanTest, LoadConfigSuccess){
  EXPECT_NO_THROW(loan.loadConfig("../config.txt")); 
}

/**
* @brief Test loading non-existent file throws exception
*/
TEST_F(LoanTest, LoadConfigFileNotFound){
  EXPECT_THROW(loan.loadConfig("non_existing_config.txt"), std::runtime_error);
}

/**
* @brief Test total interest calculation consistency
*/
TEST_F(LoanTest, TotalInterestCalculation){
  loan.setAmount(15000.0);
  loan.setInterestRate(7.5);
  loan.setYears(4.0);
  loan.compute();

  ld calculatedTotalInterest = loan.getTotalPayment() - loan.getAmount();
  EXPECT_TRUE(compare(loan.getTotalInterest(), calculatedTotalInterest));
}
