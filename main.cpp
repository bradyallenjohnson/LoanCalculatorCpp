#include <iostream>
#include <string>
#include <cmath>
#include <map>
#include <iomanip>
#include <sstream>

using namespace std;

// Simple command-line parser
class SimpleParser {
private:
    map<string, string> args;
    
public:
    void parse(int argc, char** argv) {
        for(int i = 1; i < argc; i++) {
            string arg = argv[i];
            if(i + 1 < argc && argv[i + 1][0] != '-') {
                args[arg] = argv[i + 1];
                i++;
            } else {
                args[arg] = "true"; // flag without value
            }
        }
    }
    
    bool has(const string& key) const {
        return args.find(key) != args.end();
    }
    
    string get(const string& key, string defaultValue = "") const {
        auto it = args.find(key);
        if(it != args.end()) return it->second;
        return defaultValue;
    }
    
    double getDouble(const string& key, double defaultValue = 0.0) const {
        auto it = args.find(key);
        if(it != args.end() && it->second != "true") {
            try { return stod(it->second); } 
            catch(...) { return defaultValue; }
        }
        return defaultValue;
    }
    
    int getInt(const string& key, int defaultValue = 0) const {
        auto it = args.find(key);
        if(it != args.end() && it->second != "true") {
            try { return stoi(it->second); } 
            catch(...) { return defaultValue; }
        }
        return defaultValue;
    }
};

// Simple Loan Calculator (based on the original)
class LoanCalculator {
private:

    void validateInputs() const {
        if (amount < 0) throw invalid_argument("Loan amount cannot be negative");
        if (interest < 0) throw invalid_argument("Interest rate cannot be negative");
        if (periodTotal <= 0) throw invalid_argument("Loan period must be positive");
        if (initialPayment < 0) throw invalid_argument("Initial payment cannot be negative");
        if (openingFee < 0) throw invalid_argument("Opening fee cannot be negative");
        if (openingPercent < 0) throw invalid_argument("Opening percent cannot be negative");
        
        if (initialPayment >= amount) throw invalid_argument("Initial payment cannot be greater than loan amount");
    }

public:
    double calculatePayment() {
        // Validate inputs first
        validateInputs();
        
        // Handle zero interest case
        if (interest == 0.0) {
            double actualAmount = amount - initialPayment;
            actualAmount = actualAmount + openingFee + (actualAmount * (openingPercent / 100.0));
            return actualAmount / periodTotal;  // Simple division for zero interest
        }
        
        double monthlyRate = interest / 100.0 / 12.0;
        double actualAmount = amount - initialPayment;
        actualAmount = actualAmount + openingFee + (actualAmount * (openingPercent / 100.0));
        
        double numerator = actualAmount * monthlyRate * pow(1 + monthlyRate, periodTotal);
        double denominator = pow(1 + monthlyRate, periodTotal) - 1;
        
        return numerator / denominator;
    }

    double amount;
    double interest;
    double payment;
    int periodTotal;
    int periodElapsed;
    double initialPayment;
    double openingFee;
    double openingPercent;

public:
    
    LoanCalculator() : 
        amount(0), interest(0), payment(0), periodTotal(0), 
        periodElapsed(0), initialPayment(0), openingFee(0), openingPercent(0) {}

    // Setters
    void setAmount(double amt) { amount = amt; }
    void setInterest(double intr) { interest = intr; }
    void setPayment(double pmt) { payment = pmt; }
    void setPeriodTotal(int period) { periodTotal = period; }
    void setPeriodElapsed(int period) { periodElapsed = period; }
    void setInitialPayment(double pmt) { initialPayment = pmt; }
    void setOpeningFee(double fee) { openingFee = fee; }
    void setOpeningPercent(double percent) { openingPercent = percent; }

    // Getters
    double getPeriodTotal() const { return periodTotal; }
    double getOpeningPercent() const { return openingPercent; }
    double getOpeningFee() const { return openingFee; }

    // BUG 1: No input validation
    // BUG 2: Uses float instead of double (potential precision issues)
    double calculatePayment() {
        double monthlyRate = interest / 100.0 / 12.0;
        double actualAmount = amount - initialPayment;
        actualAmount = actualAmount + openingFee + (actualAmount * (openingPercent / 100.0));
        
        // BUG 3: Potential division by zero if monthlyRate = 0
        double numerator = actualAmount * monthlyRate * pow(1 + monthlyRate, periodTotal);
        double denominator = pow(1 + monthlyRate, periodTotal) - 1;
        
        return numerator / denominator;
    }
    
    // Other calculation methods can be added here later
    string toString() const {
        stringstream ss;
        ss << "Loan Amount: " << amount << endl;
        ss << "Interest Rate: " << interest << "%" << endl;
        ss << "Loan Period: " << periodTotal << " months" << endl;
        if(initialPayment != 0) ss << "Initial Payment: " << initialPayment << endl;
        if(openingFee != 0) ss << "Opening Fee: " << openingFee << endl;
        if(openingPercent != 0) ss << "Opening Percent: " << openingPercent << "%" << endl;
        return ss.str();
    }
};

void printUsage() {
    cout << "Simple Loan Calculator" << endl;
    cout << "Usage: calc -cp -a <amount> -i <interest> -n <period>" << endl;
    cout << "Example: calc -cp -a 100000 -i 12 -n 360" << endl;
    cout << "Options:" << endl;
    cout << "  -cp    Calculate monthly payment" << endl;
    cout << "  -a     Loan amount" << endl;
    cout << "  -i     Yearly interest rate" << endl;
    cout << "  -n     Loan period in months" << endl;
    cout << "  -ai    Initial payment (optional)" << endl;
    cout << "  -of    Opening fee (optional)" << endl;
    cout << "  -op    Opening percent (optional)" << endl;
}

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