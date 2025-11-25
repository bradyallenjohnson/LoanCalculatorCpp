#include "Utils.h"
#include <iostream>

using namespace std;

void SimpleParser::parse(int argc, char** argv) {
    for(int i = 1; i < argc; i++) {
        string arg = argv[i];
        if(i + 1 < argc && argv[i + 1][0] != '-') {
            args[arg] = argv[i + 1];
            i++;
        } else {
            args[arg] = "true";
        }
    }
}

bool SimpleParser::has(const string& key) const {
    return args.find(key) != args.end();
}

string SimpleParser::get(const string& key, string defaultValue) const {
    auto it = args.find(key);
    if(it != args.end()) return it->second;
    return defaultValue;
}

double SimpleParser::getDouble(const string& key, double defaultValue) const {
    auto it = args.find(key);
    if(it != args.end() && it->second != "true") {
        try { return stod(it->second); } 
        catch(...) { return defaultValue; }
    }
    return defaultValue;
}

int SimpleParser::getInt(const string& key, int defaultValue) const {
    auto it = args.find(key);
    if(it != args.end() && it->second != "true") {
        try { return stoi(it->second); } 
        catch(...) { return defaultValue; }
    }
    return defaultValue;
}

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