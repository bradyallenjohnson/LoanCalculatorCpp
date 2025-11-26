#ifndef LOANCALCULATOR_H_INCLUDED
#define LOANCALCULATOR_H_INCLUDED

/*
Formulas from: http://oakroadsystems.com/math/loan.htm

Loan balance after n payments have been made:
  B_n = A*(1+i)^n - (P/i)*((1+i)^n - 1)


Payment amount on a loan:
  P = i*A / (1 - (1+i)^-N)


Number of payments on a loan: (You can use any logarithm base, as long as both logs use the same base.)
                              Aunt Sally offers to lend you $3500 at 6% for that new home theater system you want.
                              If you pay her back $100 a month, how long will it take?
                              Solution:  6% per year is 0.5% per month, or 0.005. P = 100 and A = 3500. N = 38.57
  N = -log(1-i*A/P) / log(1+i)


Original loan amount:
  A = (P/i)*(1 - (1+i)^-N)


Interest Rate:
  i = (((1 + P/A)^(1/q) - 1 )^q - 1)  NOTICE: This is an approximate not an exact solution
  where q = log(1+1/N) / log(2)


Variables:
A   	the loan amount (the principal sum) or initial investment
B_n or Bn   	(pronounced B sub n) the balance after n payments have been made. After the last payment has been made, B_N is zero.)
i   	the interest rate per period, not per year
      (For instance, if the loan payments are made monthly and the interest rate is 9%, then i = 9%/12 = 0.75% = 0.0075.)
n   	the number of time periods elapsed at any given point
N   	the total number of payments for the entire loan or investment
P   	the amount of each equal payment
*/

#include <string>
#include <stdexcept>  // FIX: needed for validation exceptions
#include <fstream>    // FIX: needed for config file support

class LoanCalculator
{
public:
  LoanCalculator();
  ~LoanCalculator() {}

  //
  // Setters and Getters
  //

  /**
   * Total loan amount A
   */
  inline void setAmount(float A) {
      if (A <= 0) throw std::invalid_argument("Loan amount must be positive");  // FIX
      amount_ = A; 
      amountSet_ = true; 
  }
  inline float getAmount() const { return amount_; }

  /**
   * Initial down payment
   */
  inline void setInitialPayment(float initialA)  { 
      if (initialA < 0) throw std::invalid_argument("Initial payment cannot be negative"); // FIX
      initialPayment_ = initialA; 
  }
  inline float getInitialPayment() const { return initialPayment_; }

  /**
   * Yearly interest rate i as in 6.75
   */
  void setInterest(float i) { 
      if (i <= 0) throw std::invalid_argument("Interest rate must be positive"); // FIX
      interest_ = i; 
      interestPeriodic_ = i/100.0/12.0; 
      interestSet_ = true; 
  }
  inline float getInterest() const         { return interest_; }
  inline float getPeriodicInterest() const { return interestPeriodic_; }

  void setPayment(float P) { 
      if (P <= 0) throw std::invalid_argument("Monthly payment must be positive"); // FIX
      payment_ = P; 
      paymentSet_ = true; 
  }
  inline float getPayment() const { return payment_; }

  // FIX: Use long double for periods to avoid overflow
  void setPeriodTotal(long double N) {
      if (N <= 0) throw std::invalid_argument("Total period must be positive");
      periodTotal_ = N;
      periodTotalSet_ = true;
  }
  inline long double getPeriodTotal() const { return periodTotal_; }

  void setPeriodElapsed(long double n) {
      if (n < 0) throw std::invalid_argument("Elapsed period cannot be negative");
      periodElapsed_ = n; 
      periodElapsedSet_ = true; 
  }
  inline long double getPeriodElapsed() const { return periodElapsed_; }

  inline void setOpeningFee(float fee) { 
      if (fee < 0) throw std::invalid_argument("Opening fee cannot be negative"); // FIX
      openingFee_ = fee; 
  }
  inline float getOpeningFee() const   { return openingFee_; }

  inline void setOpeningPercent(float percent) { 
      if (percent < 0) throw std::invalid_argument("Opening percent cannot be negative"); // FIX
      openingPercent_ = percent; 
  }
  inline float getOpeningPercent() const { return openingPercent_; }

  inline void reset() {
    amount_ = initialPayment_ = interest_ = interestPeriodic_ = payment_ = openingFee_ = openingPercent_ = 0.0;
    periodTotal_ = periodElapsed_ = 0;
    amountSet_ = interestSet_ = paymentSet_ = periodTotalSet_ = periodElapsedSet_ = false;
  }

  //
  // The actual calculation methods
  //

  float calculateLoanBalance();
  float calculatePayment();
  float calculateNumberPayments();
  float calculateLoanAmount();
  float calculateInterestRate();
  float calculateEffectiveInterestRate();

  std::string toString();

  // FIX: new method for reading config.txt
  void loadConfig(const std::string& filename);

private:
  float amount_;
  bool amountSet_;

  float initialPayment_;

  float interest_;          
  float interestPeriodic_;  
  bool interestSet_;

  float payment_;       
  bool paymentSet_;

  long double periodTotal_;      // FIX: was int
  bool periodTotalSet_;

  long double periodElapsed_;    // FIX: was int
  bool periodElapsedSet_;

  float openingFee_;
  float openingPercent_;
};

#endif // LOANCALCULATOR_H_INCLUDED
