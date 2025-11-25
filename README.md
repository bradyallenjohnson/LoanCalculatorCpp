Legacy Loan Calculator (Improved Version)

This repository is created for Software Engineering Assignment 2.
The purpose of this project is to improve a legacy C++ loan/EMI calculator by fixing bugs, refactoring the codebase, adding input validation, preventing overflow, adding unit tests, and generating Doxygen documentation.

Build Instructions
Build on Linux / Mac / WSL
cd src
g++ -std=c++11 *.cpp -o calc

Build on Windows (MinGW)
cd src
g++ -std=c++11 *.cpp -o calc.exe

Run Instructions

Example command:

./calc -cp -a 100000 -i 12 -n 360


Command-line arguments:

-cp : compute EMI

-a : loan amount

-i : annual interest rate (%)

-n : number of months (loan tenure)

Project Structure
legacy-calc-2009/
├── src/
│   ├── main.cpp
│   ├── Loan.cpp
│   └── Loan.h
├── test/
│   └── test_emi.cpp
├── config.txt
├── docs/
├── Doxyfile
├── README.md
└── REPORT.pdf
