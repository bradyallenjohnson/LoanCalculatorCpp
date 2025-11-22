#ifndef LOAN_H
#define LOAN_H

#include <string>
#include <stdexcept>

class LoanCalculator {
private:
    double amount;
    double interest;
    double payment;
    int periodTotal;
    int periodElapsed;
    double initialPayment;
    double openingFee;
    double openingPercent;

    void validateInputs() const;

public:
    LoanCalculator();
    
    // Setters
    void setAmount(double amt);
    void setInterest(double intr);
    void setPayment(double pmt);
    void setPeriodTotal(int period);
    void setPeriodElapsed(int period);
    void setInitialPayment(double pmt);
    void setOpeningFee(double fee);
    void setOpeningPercent(double percent);

    // Getters
    double getPeriodTotal() const;
    double getOpeningPercent() const;
    double getOpeningFee() const;

    // Calculation methods
    double calculatePayment();
    std::string toString() const;
};

#endif