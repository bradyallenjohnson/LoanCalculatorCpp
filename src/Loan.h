#ifndef LOAN_H
#define LOAN_H

using ld= long double;

#include<string>
#include<unordered_map>

class Loan{
 private:
   std::unordered_map<std::string, ld> data;
 public:

    // constructor
    Loan();
    
    // setters
    void setAmount(ld amount);
    void setInterestRate(ld rate);
    void setYears(ld years);

    // getters
    ld getAmount() const;
    ld getInterestRate() const;
    ld getYears() const;

    // calculations
    void compute();

    // results
    ld getEMI() const;
    ld getTotalPayment() const;
    ld getTotalInterest() const;

    // validation
    bool isValid() const;

    // load data fron file
    void loadConfig(const std::string& file);
};

#endif
