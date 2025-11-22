#include <iostream>
#include <iomanip>
#include "Loan.h"
#include "Utils.h"

using namespace std;

int main(int argc, char** argv) {
    if(argc < 2) {
        printUsage();
        return 1;
    }

    SimpleParser parser;
    parser.parse(argc, argv);

    LoanCalculator calc;
    
    // Set values from command line
    calc.setAmount(parser.getDouble("-a"));
    calc.setInterest(parser.getDouble("-i"));
    calc.setPeriodTotal(parser.getInt("-n"));
    calc.setInitialPayment(parser.getDouble("-ai"));
    calc.setOpeningFee(parser.getDouble("-of"));
    calc.setOpeningPercent(parser.getDouble("-op"));

    try {
        cout << fixed << setprecision(2);
        
        if(parser.has("-cp")) {
            double payment = calc.calculatePayment();
            cout << "=== LOAN CALCULATION RESULTS ===" << endl;
            cout << calc.toString();
            cout << "Monthly Payment: " << payment << endl;
            cout << "Total Amount Paid: " << (payment * calc.getPeriodTotal()) << endl;
        } else {
            cout << "Please specify calculation type (-cp for payment calculation)" << endl;
            printUsage();
        }
    }
    catch(const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}