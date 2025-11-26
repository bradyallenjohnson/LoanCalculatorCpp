#include <iostream>
#include "Loan.h"
using namespace std ;

int main() {
	
    long double amount = 0.0L, rate = 0.0L, years = 0.0L ;

    cout << "\n Enter the loan amount (or 0 to skip): ";
    cin >> amount ;

    cout << " Enter the interest rate (%) (or -1 to skip): ";
    cin >> rate ;

    cout << " Enter the number of years (or 0 to skip): ";
    cin >> years ;

    Loan loan (amount, rate, years);

    // Read default values from config.txt if skipped
    
    loan.readConfig ("config.txt") ;

    // Validating inputs
    
    if (!loan.isValid()) {
    	
        cerr << "\n Error: Invalid input values." << endl ;
        return 1 ;
    }

    // Performing calculations
    
    long double total_amount, total_interest, monthly_amount ;
    loan.calculate (total_amount, total_interest, monthly_amount) ;

    // Fix formatting
    
    cout.setf (ios::fixed) ;
    cout.precision (2) ;

    cout << "\n Total amount to be paid: "   << total_amount ;
    cout << "\n Total interest: "            << total_interest ;
    cout << "\n Monthly amount to be paid: " << monthly_amount << endl ;

    return 0;
}
