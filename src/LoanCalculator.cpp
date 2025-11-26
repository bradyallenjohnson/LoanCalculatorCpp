#include <iostream>
#include <math.h>
#include <stdexcept>
#include <sstream>
#include <string>
#include <math.h>
#include <fstream>   // *** FIX ADDED ***

#include "LoanCalculator.h"

using namespace std;

LoanCalculator::LoanCalculator() :
  amountSet_(false),
  initialPayment_(0.0),
  interestSet_(false),
  paymentSet_(false),
  periodTotalSet_(false),
  periodElapsedSet_(false),
  openingFee_(0.0),
  openingPercent_(0.0)
{
    // *** FIX ADDED: Load config file ***
    try { loadConfig("config.txt"); }
    catch(...) { /* ignore if file missing */ }
}

//
// The actual calculation methods
//

/**
 * Loan balance after n payments have been made:
 *   B_n = A*(1+i)^n - (P/i)*((1+i)^n - 1)
 */
float LoanCalculator::calculateLoanBalance()
{
  if(!amountSet_ || !interestSet_ || !periodElapsedSet_ || !paymentSet_)
  {
    throw invalid_argument("Must set loan amount, interest, and elapsed period for this calculation" );
  }

  // *** FIX ADDED: input validation ***
  if (amount_ <= 0 || payment_ <= 0 || interestPeriodic_ <= 0)
      throw invalid_argument("Invalid input values for loan balance calculation.");

  return (amount_*pow((1+interestPeriodic_), periodElapsed_)) -
         (payment_/interestPeriodic_)*(pow((1+interestPeriodic_), periodElapsed_)-1);
}

/**
 * Payment amount on a loan:
 *   P = i*A / (1 - (1+i)^-N)
 */
float LoanCalculator::calculatePayment()
{
  if(!amountSet_ || !interestSet_ || !periodTotalSet_)
  {
    throw invalid_argument("Must set loan amount, interest, and total period for this calculation" );
  }

  // *** FIX ADDED: validation ***
  if (amount_ <= 0 || periodTotal_ <= 0 || interestPeriodic_ <= 0)
      throw invalid_argument("Invalid or negative values detected.");

  float totalAmount = amount_ - initialPayment_;
  totalAmount = totalAmount + openingFee_ + (totalAmount * (openingPercent_/100.0));

  return (interestPeriodic_*totalAmount) /
         (1 - pow((1+interestPeriodic_), (-1*periodTotal_)));
}

/**
 * Number of payments on a loan:
 *   N = -log(1-i*A/P) / log(1+i)
 */
float LoanCalculator::calculateNumberPayments()
{
  if(!amountSet_ || !interestSet_ || !paymentSet_)
  {
    throw invalid_argument("Must set loan amount, interest, and payment for this calculation" );
  }

  // *** FIX ADDED: validation ***
  if (amount_ <= 0 || payment_ <= 0 || interestPeriodic_ <= 0)
      throw invalid_argument("Invalid input values for number of payments.");

  // *** FIX ADDED: prevent overflow and domain errors ***
  long double x = 1.0L - (interestPeriodic_ * amount_ / payment_);
  if (x <= 0.0L)
      throw invalid_argument("Math domain error: log argument <= 0.");

  long double numerator = -1.0L * log(x);
  long double denominator = log(1.0L + interestPeriodic_);

  if (denominator == 0.0L)
      throw invalid_argument("Math error: log denominator cannot be zero.");

  return (float)(numerator / denominator);
}

/**
 * Original loan amount:
 *   A = (P/i)*(1 - (1+i)^-N)
 */
float LoanCalculator::calculateLoanAmount()
{
  if(!paymentSet_ || !interestSet_ || !periodTotalSet_)
  {
    throw invalid_argument("Must set payment, interest, and total period for this calculation" );
  }

  // *** FIX ADDED: validation ***
  if (payment_ <= 0 || interestPeriodic_ <= 0 || periodTotal_ <= 0)
      throw invalid_argument("Invalid input values for loan amount calculation.");

  return (payment_/interestPeriodic_) *
         (1 - pow((1+interestPeriodic_), (-1*periodTotal_)));
}

/**
 * Interest Rate:
 *   i = (((1 + P/A)^(1/q) - 1 )^q - 1)  NOTICE: This is an approximate not an exact solution
 */
float LoanCalculator::calculateInterestRate()
{
  if(!amountSet_ || !paymentSet_ || !periodTotalSet_)
  {
    throw invalid_argument("Must set amount, payment, and total period for this calculation" );
  }

  // *** FIX ADDED ***
  if (amount_ <= 0 || payment_ <= 0)
      throw invalid_argument("Invalid input values for interest calculation.");

  float q = log10(1.0 + 1.0/periodTotal_) / log10(2.0);
  float monthlyInterest = pow((pow((1.0 + payment_/amount_), 1.0/q) -1.0), q) -1.0;

  return monthlyInterest*12*100;
}

float LoanCalculator::calculateEffectiveInterestRate()
{
  if(!amountSet_ || !periodTotalSet_)
  {
    throw invalid_argument("Must set amount and total period for this calculation" );
  }

  float payment = calculatePayment();
  float totalAmount = amount_ - initialPayment_;

  float q = log10(1.0 + 1.0/periodTotal_) / log10(2.0);
  float monthlyInterest = pow((pow((1.0 + payment/totalAmount), 1.0/q) -1.0), q) -1.0;

  return monthlyInterest*12*100;
}

std::string LoanCalculator::toString()
{
  stringstream ss;

  if(amountSet_)
  {
    ss << "Initial Amount:      " << amount_ << "\n";
  }

  if(initialPayment_ != 0.0)
  {
    ss << "Initial Payment:     " << initialPayment_ << "\n";
    ss << "Actual Loan Amount:  " << (amount_ - initialPayment_) << "\n";
  }

  if(interestSet_)
  {
    ss << "Yearly Interest:     " << interest_ << "%\n";
  }

  if(paymentSet_)
  {
    ss << "Monthly payment:     " << payment_ << "\n";
  }

  if(periodTotalSet_)
  {
    ss << "Loan Period:         " << periodTotal_ << " months\n";
  }

  if(periodElapsedSet_)
  {
    ss << "Elapsed Period:      " << periodElapsed_ << " months\n";
  }

  if(openingFee_ != 0.0)
  {
      ss << "Opening Fee:       " << openingFee_ << "\n";
  }

  if(openingPercent_ != 0.0)
  {
    ss << "Opening Fee %:       " << openingPercent_ << "% = "
       << openingPercent_/100*(amount_ - initialPayment_) << "\n";
  }

  return ss.str();
}


// *** FIX ADDED: New method for reading configuration file ***
void LoanCalculator::loadConfig(const std::string& filename)
{
    ifstream file(filename);
    if (!file.is_open())
        return; // silently ignore

    file >> openingFee_;
    file >> openingPercent_;

    if (openingFee_ < 0 || openingPercent_ < 0)
        throw invalid_argument("Invalid negative values in config file.");
}
