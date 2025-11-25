#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include "Loan.h"

using namespace std;

int main(int argc, char** argv)
{
    long double amount = 0;
    long double interest = 0;
    long double months = 0;

    // Default values (loaded from config.txt)
    long double defaultAmount = 100000;
    long double defaultInterest = 10;
    int defaultMonths = 360;

    // ------------------------------
    // Load defaults from config.txt
    // ------------------------------
    ifstream cfg("config.txt");
    if (cfg)
    {
        string key;
        char eq;
        long double val;

        while (cfg >> key >> eq >> val)
        {
            if (eq != '=') continue;

            if (key == "default_amount") defaultAmount = val;
            else if (key == "default_interest") defaultInterest = val;
            else if (key == "default_tenure") defaultMonths = (int)val;
        }
    }

    // ------------------------------
    // If no arguments → interactive
    // ------------------------------
    if (argc == 1)
    {
        cout << "=== Loan Calculator (Console Mode) ===\n";

        cout << "Enter loan amount (default " << defaultAmount << "): ";
        cin >> amount;
        if (!cin) amount = defaultAmount;

        cout << "Enter yearly interest % (default " << defaultInterest << "): ";
        cin >> interest;
        if (!cin) interest = defaultInterest;

        cout << "Enter number of months (default " << defaultMonths << "): ";
        cin >> months;
        if (!cin) months = defaultMonths;
    }
    else
    {
        // ------------------------------
        // Simple command-line parser
        // ------------------------------
        for (int i = 1; i < argc; i++)
        {
            string arg = argv[i];

            if (arg == "-a" && i + 1 < argc)
                amount = stold(argv[++i]);
            else if (arg == "-i" && i + 1 < argc)
                interest = stold(argv[++i]);
            else if (arg == "-n" && i + 1 < argc)
                months = stold(argv[++i]);
        }

        // Apply defaults if needed
        if (amount <= 0) amount = defaultAmount;
        if (interest <= 0) interest = defaultInterest;
        if (months <= 0) months = defaultMonths;
    }

    try
    {
        Loan loan(amount, interest, months);
        long double emi = loan.calculateMonthlyPayment();

        cout << "\n===== Loan EMI Result =====\n";
        cout << "Amount:            " << amount << endl;
        cout << "Interest (yearly): " << interest << "%" << endl;
        cout << "Months:            " << months << endl;
        cout << "---------------------------\n";
        cout << "Monthly Payment:   " << (double)emi << endl;
        cout << "Total Payable:     " << (double)(emi * months) << endl;
        cout << "===========================\n";

    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
