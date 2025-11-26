/**
* @file Loan.cpp
* @author Ramzan
* @brief Implementation of Loan class for EMI calculation
*/
#include "Loan.h"
#include <cmath>
#include<fstream>
#include<sstream>
#include<stdexcept>

/**
 * @brief Default Constructor
 */
Loan::Loan(){
  data["amount"] = 0.0;
  data["interest_rate"] = 0.0;
  data["years"] = 0.0;
  data["monthly_rate"] = 0.0;
  data["months"] = 0.0;
  data["emi"] = 0.0;
  data["total_payment"] = 0.0;
  data["total_interest"] = 0.0;
}

/**
 * @brief Set the loan amount
 */
void Loan::setAmount(ld amount){
  if(amount < 0.0L || std::isnan(amount) || std::isinf(amount)){
    throw std::invalid_argument("Amount cannot be negative");
  }
  data.at("amount") = amount;
}

/**
 * @brief Set the interest rate
 */
void Loan::setInterestRate(ld rate){
  if(rate < 0.0L || std::isnan(rate) || std::isinf(rate)){
    throw std::invalid_argument("Interest rate cannot be negative");
  }
  data["interest_rate"] = rate;
}

/**
 * @brief Set the loan duration in years
 */
void Loan::setYears(ld years){
  if(years <= 0.0L || std::isnan(years) || std::isinf(years)){
    throw std::invalid_argument("Years must be greater than zero");
  }
  data.at("years") = years;
}

/**
 * @brief Get the loan amount
 */
ld Loan::getAmount() const{
  return data.at("amount");
}

/**
 * @brief Get the interest rate
 */
ld Loan::getInterestRate() const{
  return data.at("interest_rate");
}

/**
 * @brief Get the loan duration in years
 */
ld Loan::getYears() const{
  return data.at("years");
}

/**
* @brief Compute EMI and related values
* @details Uses the standard EMI formula to compute monthly EMI, total payment, and total interest.
*/
void Loan::compute(){
  ld principal = data.at("amount");
  ld annual_rate = data["interest_rate"];
  ld years = data.at("years");

  ld rate_per_month= (annual_rate/12.0L)/100.0L;
  ld no_of_months = years * 12.0L;

  data["monthly_rate"] = rate_per_month;
  data["months"] = no_of_months;

  // EMI Calculation
  
  // no interest case (0)
  if(rate_per_month==0.0L){
    ld emi= principal/no_of_months;
    data["emi"] = emi;
    data["total_payment"] = emi * no_of_months; // or total payment 
    data["total_interest"] = 0.0L;
    return;
  }

  // emi formula
  ld pw= std::pow(1.0L + rate_per_month, no_of_months);
  ld emi= (principal * rate_per_month * pw) / (pw - 1.0L);

  ld total_payment= emi * no_of_months;
  ld total_interest= total_payment - principal;

  data["emi"] = emi;
  data["total_payment"] = total_payment;
  data["total_interest"] = total_interest;
}

/**
 * @brief Get the monthly EMI
 */
ld Loan::getEMI() const{
  return data.at("emi");
}

/**
 * @brief Get the total payment
 */
ld Loan::getTotalPayment() const{
  return data.at("total_payment");
}

/**
 * @brief Get the total interest
 */
ld Loan::getTotalInterest() const{
  return data.at("total_interest");
}

/**
 * @brief Validate loan parameters
 * @return true if amount > 0, interest_rate >= 0, years > 0
 */
bool Loan::isValid() const{
  return (data.at("amount") > 0.0) && (data.at("interest_rate") >= 0.0) && (data.at("years") > 0.0);
}

/**
 * @brief Load loan configuration from a file
 * @param file Path to the configuration file
 * @throws runtime_error if file cannot be opened
 * @details The configuration file should have lines in the format:
 */
void Loan::loadConfig(const std::string& file){
  std::ifstream file1(file);
  if(!file1.is_open()){
    throw std::runtime_error("Could not open file: " + file);
  }

  std::string key, eq, line;
  ld value;
  while(std::getline(file1, line)){
    std::stringstream ss(line);
    ss>>key>>eq>>value;

    if(eq != "=") continue;
    if(key == "amount") setAmount(value);
    else if(key == "interest_rate") setInterestRate(value);
    else if(key == "years") setYears(value);
  }
} 
