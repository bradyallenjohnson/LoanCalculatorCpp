#include "Loan.h"
#include <cmath>
#include <sstream>
#include <iomanip>

using namespace std;

LoanCalculator::LoanCalculator() : 
    amount(0), interest(0), payment(0), periodTotal(0), 
    periodElapsed(0), initialPayment(0), openingFee(0), openingPercent(0) {}

void LoanCalculator::validateInputs() const {
    if (amount < 0) throw invalid_argument("Loan amount cannot be negative");
    if (interest < 0) throw invalid_argument("Interest rate cannot be negative");
    if (periodTotal <= 0) throw invalid_argument("Loan period must be positive");
    if (initialPayment < 0) throw invalid_argument("Initial payment cannot be negative");
    if (openingFee < 0) throw invalid_argument("Opening fee cannot be negative");
    if (openingPercent < 0) throw invalid_argument("Opening percent cannot be negative");
    
    if (initialPayment >= amount) throw invalid_argument("Initial payment cannot be greater than loan amount");
}

// Setters
void LoanCalculator::setAmount(double amt) { amount = amt; }
void LoanCalculator::setInterest(double intr) { interest = intr; }
void LoanCalculator::setPayment(double pmt) { payment = pmt; }
void LoanCalculator::setPeriodTotal(int period) { periodTotal = period; }
void LoanCalculator::setPeriodElapsed(int period) { periodElapsed = period; }
void LoanCalculator::setInitialPayment(double pmt) { initialPayment = pmt; }
void LoanCalculator::setOpeningFee(double fee) { openingFee = fee; }
void LoanCalculator::setOpeningPercent(double percent) { openingPercent = percent; }

// Getters
double LoanCalculator::getPeriodTotal() const { return periodTotal; }
double LoanCalculator::getOpeningPercent() const { return openingPercent; }
double LoanCalculator::getOpeningFee() const { return openingFee; }

double LoanCalculator::calculatePayment() {
    validateInputs();
    
    if (interest == 0.0) {
        double actualAmount = amount - initialPayment;
        actualAmount = actualAmount + openingFee + (actualAmount * (openingPercent / 100.0));
        return actualAmount / periodTotal;
    }
    
    double monthlyRate = interest / 100.0 / 12.0;
    double actualAmount = amount - initialPayment;
    actualAmount = actualAmount + openingFee + (actualAmount * (openingPercent / 100.0));
    
    double numerator = actualAmount * monthlyRate * pow(1 + monthlyRate, periodTotal);
    double denominator = pow(1 + monthlyRate, periodTotal) - 1;
    
    return numerator / denominator;
}

string LoanCalculator::toString() const {
    stringstream ss;
    ss << fixed << setprecision(2);
    ss << "Loan Amount: " << amount << endl;
    ss << "Interest Rate: " << interest << "%" << endl;
    ss << "Loan Period: " << periodTotal << " months" << endl;
    if(initialPayment != 0) ss << "Initial Payment: " << initialPayment << endl;
    if(openingFee != 0) ss << "Opening Fee: " << openingFee << endl;
    if(openingPercent != 0) ss << "Opening Percent: " << openingPercent << "%" << endl;
    return ss.str();
}