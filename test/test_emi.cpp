/**
 * @file test_emi.cpp
 * @brief GoogleTest-compatible unit tests for LoanCalculator
 * @version 1.0
 */

#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <functional>
#include "Loan.h"

using namespace std;

// GoogleTest-like macros for compatibility
#define EXPECT_NEAR(val1, val2, abs_error) \
    if (abs((val1) - (val2)) > (abs_error)) { \
        cout << "FAIL: " << #val1 << " (" << (val1) << ") != " << #val2 << " (" << (val2) << ")" << endl; \
        return false; \
    }
#define EXPECT_THROW(statement, exception_type) \
    try { \
        statement; \
        cout << "FAIL: Expected " << #exception_type << " not thrown" << endl; \
        return false; \
    } catch (const exception_type&) { \
        /* Success - exception thrown as expected */ \
    }
#define EXPECT_GT(val1, val2) \
    if (!((val1) > (val2))) { \
        cout << "FAIL: " << #val1 << " (" << (val1) << ") <= " << #val2 << " (" << (val2) << ")" << endl; \
        return false; \
    }
#define EXPECT_FALSE(condition) \
    if ((condition)) { \
        cout << "FAIL: " << #condition << " is true" << endl; \
        return false; \
    }

// Test registry
class TestRegistry {
public:
    static TestRegistry& instance() {
        static TestRegistry registry;
        return registry;
    }
    
    void addTest(const string& name, function<bool()> test) {
        tests.push_back(make_pair(name, test));
    }
    
    int runAll() {
        cout << "=== RUNNING GOOGLETEST-COMPATIBLE TESTS ===" << endl;
        cout << "[==========] Running " << tests.size() << " tests" << endl;
        
        int passed = 0;
        for (size_t i = 0; i < tests.size(); ++i) {
            const string& name = tests[i].first;
            function<bool()>& test = tests[i].second;
            
            cout << "[ RUN      ] " << name << endl;
            if (test()) {
                cout << "[       OK ] " << name << endl;
                passed++;
            } else {
                cout << "[  FAILED  ] " << name << endl;
            }
        }
        
        cout << "[==========] " << tests.size() << " tests ran" << endl;
        cout << "[  PASSED  ] " << passed << " tests" << endl;
        if (passed < tests.size()) {
            cout << "[  FAILED  ] " << (tests.size() - passed) << " tests" << endl;
        }
        
        return (passed == tests.size()) ? 0 : 1;
    }

private:
    vector<pair<string, function<bool()>>> tests;
};

// Test registration macro
#define REGISTER_TEST(test_suite, test_name) \
    bool test_suite##_##test_name##_impl(); \
    struct test_suite##_##test_name##_registrar { \
        test_suite##_##test_name##_registrar() { \
            TestRegistry::instance().addTest(#test_suite "." #test_name, test_suite##_##test_name##_impl); \
        } \
    } test_suite##_##test_name##_instance; \
    bool test_suite##_##test_name##_impl()

// Test 1: Normal EMI calculation
REGISTER_TEST(LoanTest, NormalEMICalculation) {
    LoanCalculator calc;
    calc.setAmount(100000);
    calc.setInterest(12.0);
    calc.setPeriodTotal(360);
    
    double emi = calc.calculatePayment();
    EXPECT_NEAR(emi, 1028.61, 0.01);
    return true;
}

// Test 2: Invalid input handling (negative amount)
REGISTER_TEST(LoanTest, NegativeAmountThrowsException) {
    LoanCalculator calc;
    calc.setAmount(-50000);
    calc.setInterest(12.0);
    calc.setPeriodTotal(360);
    
    EXPECT_THROW(calc.calculatePayment(), invalid_argument);
    return true;
}

// Test 3: Large numbers without overflow
REGISTER_TEST(LoanTest, LargeNumbersNoOverflow) {
    LoanCalculator calc;
    calc.setAmount(10000000);
    calc.setInterest(15.0);
    calc.setPeriodTotal(600);
    
    double emi = calc.calculatePayment();
    EXPECT_GT(emi, 0);
    EXPECT_FALSE(isinf(emi));
    EXPECT_FALSE(isnan(emi));
    return true;
}

// Test 4: Zero interest calculation
REGISTER_TEST(LoanTest, ZeroInterestCalculation) {
    LoanCalculator calc;
    calc.setAmount(100000);
    calc.setInterest(0.0);
    calc.setPeriodTotal(360);
    
    double emi = calc.calculatePayment();
    EXPECT_NEAR(emi, 277.78, 0.01);
    return true;
}

int main() {
    return TestRegistry::instance().runAll();
}