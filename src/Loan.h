#ifndef LOAN_H
#define LOAN_H

using ld= long double;

#include<string>
#include<unordered_map>

/**
  * @class Loan
  * @brief Calculate EMI for Loans
*/
class Loan{
 private:
   std::unordered_map<std::string, ld> data;  ///< stores loan data and results
 public:
  /**
  * @brief Default Constructor
  */
    Loan();
    
  /**
  * @brief Set Loan Amount
  * @param amount Principal Amount
  */
    void setAmount(ld amount);
  /**
  * @brief Set Interest Rate
  * @param rate Annual Interest Rate in percentage
  */
    void setInterestRate(ld rate);
  /**
  * @brief Set Loan Duration
  * @param years Duration in years
  */
    void setYears(ld years);

  /** 
  * @brief Get Loan Amount
  * @return Principal Amount
  */
    ld getAmount() const;
  /**
  * @brief Get Interest Rate
  * @return Annual Interest rate
  */ 
    ld getInterestRate() const;
  /**
  * @brief Get Loan Duration
  * @return Duration in years
  */
    ld getYears() const;

  /**
  * @brief Compute EMI and results
  */
    void compute();

  /**
   * @brief Get monthly EMI
  * @return Monthly EMI
  */
    ld getEMI() const;
  /**
  * @brief Get Total Payment
  * @return Total amount paid
  */
    ld getTotalPayment() const;
  /**
  * @brief Get Total Interest
  * @return Total interest paid
  */
    ld getTotalInterest() const;

  /**
  * @brief Validate loan parameters
  * @return true if valid, false otherwise
  */
    bool isValid() const;

  /**
  * @brief Load loan parameters from file
  * @param file Path to config file
  */
    void loadConfig(const std::string& file);
};

#endif
