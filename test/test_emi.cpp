#include <iostream>
#include <cmath>
#include "../src/Loan.h"

// Helper function to compare floating-point values

bool nearlyEqual (long double a, long double b, long double tolerance = 1e-2) {

    return std::fabs(a - b) < tolerance ;
}

int main() {

    int passed = 0, failed = 0 ;

    // Test 1: Normal EMI calculation
    {
        Loan loan (100000, 10, 1) ;                   // 1 year, 10% interest
        long double total, interest, monthly ;
        loan.calculate (total, interest, monthly) ;

        if (nearlyEqual(total, 110000.0) && nearlyEqual(interest, 10000.0) && nearlyEqual(monthly, 9166.67)) {

            std::cout << "\n Test 1: NormalCalculation -> PASSED ";
            passed++ ;
        } 
        else {

            std::cout << "\n Test 1: NormalCalculation -> FAILED ";
            failed++ ;
        }
    }

    // Test 2: Invalid input handling
    {
        Loan loan(-50000, -5, 0);                            // invalid inputs
        
        if (!loan.isValid()) {

            std::cout << "\n Test 2: InvalidInput -> PASSED ";
            passed++ ;
        } 
        else {

            std::cout << "\n Test 2: InvalidInput -> FAILED ";
            failed++ ;
        }
    }

    // Test 3: Large tenure calculation without overflow
    {
        Loan loan (1000, 5, 1000) ;                             // 1000 years
        long double total, interest, monthly ;
        loan.calculate (total, interest, monthly) ;

        if (total > 0 && monthly > 0) {

            std::cout << "\n Test 3: LargeTenure -> PASSED \n";
            passed++ ;
        } 
        else {

            std::cout << "\n Test 3: LargeTenure -> FAILED \n";
            failed++ ;
        }
    }

    return 0 ;
}
