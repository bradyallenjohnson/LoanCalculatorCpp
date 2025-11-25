#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "loan.hpp"
#include "utils.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    long double loanAmount, interestRate, numberOfYears, totalAmount, monthlyAmount;
    string s = "";

    // Check for command-line arguments
    if(argc == 4)
    {
        // Convert command-line arguments to numbers
        loanAmount = stringToLongDouble(argv[1]);
        validate(loanAmount, "loan amount");

        interestRate = stringToLongDouble(argv[2]);
        validate(interestRate, "interest rate");

        numberOfYears = stringToLongDouble(argv[3]);
        validate(numberOfYears, "number of years");
    }
    else if(argc == 1) // No arguments, use interactive input
    {
        cout << "Enter the loan amount: ";
        getline(cin, s);
        loanAmount = stringToLongDouble(s);
        validate(loanAmount, "loan amount");
        cout << endl;

        cout << "Enter the interest rate: ";
        getline(cin, s);
        interestRate = stringToLongDouble(s);
        validate(interestRate, "interest rate");
        cout << endl;

        cout << "The number of years: ";
        getline(cin, s);
        numberOfYears = stringToLongDouble(s);
        validate(numberOfYears, "number of years");
        cout << endl;
    }
    else 
    {
        cout << "Usage: " << argv[0] << " <loan_amount> <interest_rate> <years>" << endl;
        return 1;
    }

    // Optional: file example if needed
    ifstream in("config.txt"); 
    if(in.is_open())
    {
        // You can read configuration values here if desired
        in.close();
    }

    // Calculate amounts
    totalAmount = calculateTotalAmount(loanAmount, interestRate, numberOfYears);
    monthlyAmount = calculateMonthlyAmount(totalAmount, numberOfYears);

    // Set 2 decimal places for money values
    cout << fixed << setprecision(2);

    // Output results
    cout << "Total amount to be paid: " << totalAmount << endl;
    cout << "Total interest: " << totalAmount - (numberOfYears * loanAmount) << endl;
    cout << "Monthly amount to be paid: " << monthlyAmount << endl;

    return 0;
}
