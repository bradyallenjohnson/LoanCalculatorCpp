/**
* @file main.cpp
* @author Ramzan
* @brief Main program to interact with Loan EMI Calculator
*/
#include<iostream>
#include<string>
#include"Loan.h"

using namespace std;
using ld= long double;

/**
* @brief Displays the menu options
*/
void menu(){
  cout<<"\n================ Loan EMI Calculator ================\n";
  cout<<"1. Enter values manually\n";
  cout<<"2. Load Config from File\n";
  cout<<"3. Compute EMI\n";
  cout<<"4. Show Results\n";
  cout<<"5. Clear Screen\n";
  cout<<"6. Exit\n";
  cout<<"=====================================================\n";
}

/**
* @brief Displays the loan details
* @param loan Loan object containing the details
*/
void details(const Loan &loan){
  cout<<"\n===== Loan EMI Details =====\n";
  cout<<"Loan Amount: "<<loan.getAmount()<<"\n";
  cout<<"Annual Interest Rate: "<<loan.getInterestRate()<<"%\n";
  cout<<"Loan Tenure: "<<loan.getYears()<<" years\n";
  cout<<"Monthly EMI: "<<loan.getEMI()<<"\n";
  cout<<"Total Payment: "<<loan.getTotalPayment()<<"\n";
  cout<<"Total Interest: "<<loan.getTotalInterest()<<"\n";
  cout<<"=============================\n\n";
}

/**
* @brief Main function to run the Loan EMI Calculator program
* @return 0 on successful execution
*/
int main(){
  Loan loan;
  int choice;

  do{
    menu();
    cout<<"Enter your choice: ";
    try{
      cin>>choice;
    }
    catch(...){
      cout<<"Invalid input. Please enter a number between 1 and 5.\n";
      choice=0;
    }

    switch(choice){
      case 1:{
        
        ld amount, rate, years;
        try{
          cout<<"Enter Loan Amount: ";
          cin>>amount;
          loan.setAmount(amount);

          cout<<"Enter Annual Interest Rate (in %): ";
          cin>>rate;
          loan.setInterestRate(rate);

          cout<<"Enter Loan Tenure (in years): ";
          cin>>years;
          loan.setYears(years);
        }
        catch(...){
          cout<<"Invalid input. Please enter numeric values.\n";
        }
        break;
      }
      case 2:{
        try{
          loan.loadConfig("../config.txt");
          cout<<"Configuration loaded successfully from file.\n";
        }
        catch(const std::runtime_error &r){
          cout<<"Error: "<<r.what()<<"\n";
        }
        break;
      }
      case 3:{
        if(!loan.isValid()){
          cout<<"Invalid loan parameters. Please enter valid values.\n";
        }
        else{
          loan.compute();
          cout<<"EMI Computation completed successfully.\n";
        }
        break;
      }
      case 4:{
        if(!loan.isValid()){
          cout<<"Invalid loan parameters. Please enter valid values and compute EMI first.\n";
        }
        else{
          details(loan);
         }
        break;
      }
      case 5:{
        #ifdef _WIN32
          system("cls");
        #else
          system("clear");
        #endif
        break;
      }
      case 6:{
        cout<<"\nExiting the program. Goodbye!\n";
        break;
      }
    }
  }while(choice!=6);

  return 0;
}
