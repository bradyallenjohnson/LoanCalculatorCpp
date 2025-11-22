#include <iostream>
#include <cmath>
#include <iomanip>
#include "Loan.h"

using namespace std;

void runTests() {
    LoanCalculator calc;
    int passed = 0;
    int total = 0;
    
    cout << "=== LOAN CALCULATOR UNIT TESTS ===" << endl << endl;
    
    // Test 1: Normal EMI calculation
    cout << "Test 1: Normal EMI calculation... ";
    calc.setAmount(100000);
    calc.setInterest(12.0);
    calc.setPeriodTotal(360);
    double emi = calc.calculatePayment();
    if (abs(emi - 1028.61) < 0.1) {
        cout << "PASSED" << endl;
        passed++;
    } else {
        cout << "FAILED (expected ~1028.61, got " << emi << ")" << endl;
    }
    total++;
    
    // Test 2: Negative amount validation
    cout << "Test 2: Negative amount validation... ";
    calc.setAmount(-50000);
    calc.setInterest(12.0);
    calc.setPeriodTotal(360);
    try {
        calc.calculatePayment();
        cout << "FAILED (should have thrown exception)" << endl;
    } catch (const exception& e) {
        cout << "PASSED" << endl;
        passed++;
    }
    total++;
    
    // Test 3: Zero interest calculation
    cout << "Test 3: Zero interest calculation... ";
    calc.setAmount(100000);
    calc.setInterest(0.0);
    calc.setPeriodTotal(360);
    emi = calc.calculatePayment();
    double expected = 100000.0 / 360.0;
    if (abs(emi - expected) < 0.01) {
        cout << "PASSED" << endl;
        passed++;
    } else {
        cout << "FAILED (expected " << expected << ", got " << emi << ")" << endl;
    }
    total++;
    
    // Test 4: Zero period validation
    cout << "Test 4: Zero period validation... ";
    calc.setAmount(100000);
    calc.setInterest(12.0);
    calc.setPeriodTotal(0);
    try {
        calc.calculatePayment();
        cout << "FAILED (should have thrown exception)" << endl;
    } catch (const exception& e) {
        cout << "PASSED" << endl;
        passed++;
    }
    total++;
    
    // Test 5: Large numbers without overflow
    cout << "Test 5: Large numbers calculation... ";
    calc.setAmount(10000000);
    calc.setInterest(15.0);
    calc.setPeriodTotal(600);
    emi = calc.calculatePayment();
    if (emi > 0 && !isinf(emi) && !isnan(emi)) {
        cout << "PASSED" << endl;
        passed++;
    } else {
        cout << "FAILED (got invalid value: " << emi << ")" << endl;
    }
    total++;
    
    cout << endl << "=== TEST RESULTS ===" << endl;
    cout << passed << "/" << total << " tests passed" << endl;
    cout << fixed << setprecision(1);
    cout << "Success rate: " << (passed * 100.0 / total) << "%" << endl;
}

int main() {
    try {
        runTests();
    } catch (const exception& e) {
        cerr << "Test runner error: " << e.what() << endl;
        return 1;
    }
    return 0;
}