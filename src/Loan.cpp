#include "Loan.h"
#include <cmath>
#include<fstream>
#include<sstream>
#include<stdexcept>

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

void Loan::setAmount(ld amount){
  data["amount"] = amount;
}
void Loan::setInterestRate(ld rate){
  data.at("interest_rate") = rate;
}
void Loan::setYears(ld years){
  data["years"] = years;
}

ld Loan::getAmount() const{
  return data.at("amount");
}
ld Loan::getInterestRate() const{
  return data.at("interest_rate");
}
ld Loan::getYears() const{
  return data.at("years");
}

void Loan::compute(){
  ld principal = data.at("amount");
  ld annual_rate = data["interest_rate"];
  ld years = data.at("years");

  ld rate_per_month= (annual_rate/12.0L)/100.0L;
  ld no_of_months = years * 12.0L;

  data["monthly_rate"] = rate_per_month;
  data["months"] = no_of_months;

  // EMI Calculation
  
  // no interest case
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

ld Loan::getEMI() const{
  return data.at("emi");
}
ld Loan::getTotalPayment() const{
  return data.at("total_payment");
}
ld Loan::getTotalInterest() const{
  return data.at("total_interest");
}

bool Loan::isValid() const{
  return (data.at("amount") > 0.0) && (data.at("interest_rate") >= 0.0) && (data.at("years") > 0.0);
}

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
