# 🏦 Loan EMI Calculator

A comprehensive C++ loan calculator that computes Equated Monthly Installments (EMI) with a clean object-oriented design, automated testing, and full documentation.
> Note: The QT_Legacy folder is not part of this project. 

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [What I Built & Configured](#what-i-built--configured)
- [Prerequisites](#prerequisites)
- [Building the Project](#building-the-project)
- [Running the Application](#running-the-application)
- [Running Tests](#running-tests)
- [Generated Documentation](#generated-documentation)

---

## 🎯 Overview

This project calculates monthly EMI payments for loans based on:
- Principal amount
- Annual interest rate
- Loan tenure (in years)

It features a menu-driven interface, file based configuration loading, comprehensive unit tests and auto-generated documentation.

---

## ✨ Features

- **Interactive Menu System** - Easy-to-use command-line interface
- **Manual Input** - Enter loan details directly via console
- **File Configuration** - Load loan parameters from a config file
- **Accurate Calculations** - Uses standard EMI formula with special handling for 0% interest
- **Input Validation** - Ensures all parameters are valid before computation
- **Comprehensive Testing** - 13 unit tests covering all functionality
- **Full Documentation** - Auto-generated with Doxygen
- **Built with CMake** - Easy build and dependency management
---

## 📁 Project Structure

```LoanEMICalculator/
├── CMakeLists.txt          # Root CMake configuration
├── config.txt              # Sample configuration file
├── Doxyfile                # Documentation generator config
├── README.md               # This file
├── .gitignore              # Git ignore rules
├── src/                    # Source code directory
│   ├── CMakeLists.txt      # Source-specific CMake config
│   ├── Loan.h              # Loan class header (with Doxygen comments)
│   ├── Loan.cpp            # Loan class implementation
│   └── main.cpp            # Main program entry point
├── test/                   # Unit tests directory
│   ├── CMakeLists.txt      # Test-specific CMake config
│   └── unit_test.cpp       # Google Test unit tests
├── build/                  # Build artifacts (generated, not in git)
│   ├── src/
│   │   └── loan_calculator # Compiled executable
│   └── test/
│       └── unit_test       # Test executable
└── docs/                   # Generated documentation (not in git)
    └── html/
        └── index.html      # Documentation entry point
```
---

## 🛠 What I Built & Configured

### 1. **Core Source Code (`src/`)**

#### 'Loan.h' - The Header File 
- Defined the 'Loan' class with private data storafe using 'std::unordered_map' 
- Public methods: setters, getters, compute, validation and file loading 
- Doxygen comments for documentation 

#### 'Loan.cpp' - The Implementation File
- Implemented all 'Loan' class methods
- **Constructor**: Initializes default values
- **Setters/Getters**: Manage principal, rate, tenure
- **computeEMI()**: Calculates EMI using the standard formula
- **validateInputs()**: Ensures all inputs are valid
- **loadFromFile()**: Reads parameters from a config file 

#### 'main.cpp' - The Application Entry Point
- Menu-driven interface for user interaction
- Options for manual input, file loading, EMI calculation, and exit
- Input validation and error handling
- Formatted output of EMI results

### 2. **Unit Tests (`test/`)**
- Used Google Test framework for testing
- Key tests:
  - Used text fixtures ('LoanTest') for setup
  - Created a 'compare()' helper for floating-point comparisons with tolerance
  - Tested both valid and invalid inputs
  - Verified EMI calculations against known values

#### 'unit_test.cpp' - Google Test implementation
Created 13 comprehensive tests covering:
1. **DefaultConstructor**
2. **SettersGetters**
3. **isValidTrue**
4. **isValidFalseNegativeAmount**
5. **isValidFalseNegativeYears**
6. **isValidTrueZeroInterestRate**
7. **CalculateEMIZeroInterestRate**
8. **CalculateEMINonZeroInterestRate**
9. **CalculateEMIHighInterestRate**
10. **CalculateEMISmallLoanAmount**
11. **LoadConfigSuccess**
12. **LoadConfigFileNotFound**
13. **TotalInterestCalculation**

### 3. **CMake Build System**

#### Root `CMakeLists.txt`
- Configured project name, C++ standard, and build types
- Set C++11 as the standard
- Exports compile commands for IDEs 
- Added subdirectories for source and tests 
- Configured testing with CTest 

#### `src/CMakeLists.txt`
- Defined the library target for the source files
- Set include directories

#### `test/CMakeLists.txt
- Finds and links Google Test library
- Defines the test executable and links it to the source library
- Includes CTest for running Tests
- Includes source directory so tests can access source headers

### 4. **Configuration File (`config.txt`)**
```
amount = 10000
interest_rate = 12
years = 5
```

**Format Rules:**
- Each line: `key = value`
- Supported keys: `amount`, `interest_rate`, `years`
- Values are parsed as doubles

### 5. **Documentation (`Doxyfile`)**

**What this does:**
- Configured Doxygen to generate HTML documentation
- Include private members and functions
- Generated HTML documentation in `docs/html/index.html` with diagrams
- Created class diagrams and call graphs for better understanding
- Excluded build directory from processing

**Documentation Comments Added:**
- Every class documented with 'class', 'brief', 'author'
- Each method documented with 'brief', 'param', 'return'
- File headers with 'file'

### 6. Git Configuration (`.gitignore`)
- Ignored build artifacts 
- Excludes IDE-specific configurations
- Prevents accidental commits
- Allows 'CMakeLists.txt' while ignoring generated .cmake files

---

## ⚙️ Prerequisites 
Before building, ensure you have:
```bash
# On Arch Linux
sudo pacman -S cmake gcc gtest graphviz doxygen

# On Ubuntu/Debian
sudo apt install cmake g++ libgtest-dev graphviz doxygen

# On macOS
brew install cmake googletest graphviz doxygen
```

**Required Tools:**
- CMake (3.10+): 
- C++ Compiler (g++/clang++)
- Google Test Library
- Doxygen
- Graphviz (for diagrams)

> Download these using commands:
```bash
# On Arch Linux
sudo pacman -S cmake gcc gtest graphviz doxygen
# On Ubuntu/Debian
sudo apt install cmake g++ libgtest-dev graphviz doxygen
# On macOS
brew install cmake googletest graphviz doxygen
```

---

## 🏗 Building the Project 
1. Clone the repository and navigate into it:
```bash
git clone https://github.com/ramzanbhutto/legacy-calc-2009.git 
cd legacy-calc-2009
```
2. Create and navigate to the build directory:    
```bash
mkdir build 
cd build
```
3. Run CMake to configure the project:   
```bash
cmake ..
```
**This will:**
- CMake reads all `CMakeLists.txt` files
- Detects compiler and required libraries
- Generates Makefiles

4. Compile the project:    
```bash
make
```
**This will:**
- Compiles `Loan.cpp` into object file
- Compiles `main.cpp` into object file
- Links them into `src/loan_calculator` executable
- Compiles `unit_test.cpp` with `Loan.cpp`
- Links with Google Test to create `test/unit_test` executable

### Step 5: Verify Build
```bash
ls -R
```

You should see:
```
build/
├── src/
│   └── loan_calculator    ✓ Main executable
└── test/
    └── unit_test          ✓ Test executable
```

---

## ▶️ Running the Application
From the `build` directory, run:
```bash
./src/loan_calculator
```
> Run from `build/` directory so the relative path `../config.txt` works correctly.
This launches the menu-driven EMI calculator.

### Sample Session
```

[ramzan@arch ~/legacy-calc-2009/build]$ ls
CMakeFiles  src  test  Testing  CMakeCache.txt  cmake_install.cmake  CTestTestfile.cmake  Makefile
[ramzan@arch ~/legacy-calc-2009/build]$ src/loan_calculator

================ Loan EMI Calculator ================
1. Enter values manually
2. Load Config from File
3. Compute EMI
4. Show Results
5. Exit
=====================================================
Enter your choice: 2
Configuration loaded successfully from file.

================ Loan EMI Calculator ================
1. Enter values manually
2. Load Config from File
3. Compute EMI
4. Show Results
5. Exit
=====================================================
Enter your choice: 3
EMI Computation completed successfully.

================ Loan EMI Calculator ================
1. Enter values manually
2. Load Config from File
3. Compute EMI
4. Show Results
5. Exit
=====================================================
Enter your choice: 4

===== Loan EMI Details =====
Loan Amount: 10000
Annual Interest Rate: 12%
Loan Tenure: 5 years
Monthly EMI: 222.444
Total Payment: 13346.7
Total Interest: 3346.67
=============================


================ Loan EMI Calculator ================
1. Enter values manually
2. Load Config from File
3. Compute EMI
4. Show Results
5. Exit
=====================================================
Enter your choice: 5
[ramzan@arch ~/legacy-calc-2009/build]$
```

---

## 🧪 Running Tests

### Run All Tests
```bash
cd ~/legacy-calc-2009/build
./test/unit_test
```

### Using CTest (Formatted Output)
```bash
cd ~/legacy-calc-2009/build
ctest --verbose
```

### Run Specific Test
```bash
./test/unit_test --gtest_filter=LoanTest.CalculateEMINonZeroInterestRate
```

### List All Tests
```bash
./test/unit_test --gtest_list_tests
```

### Expected Output
```

[ramzan@arch ~/legacy-calc-2009/build]$ test/unit_test
Running main() from /usr/src/debug/gtest/googletest-1.17.0/googletest/src/gtest_main.cc
[==========] Running 13 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 13 tests from LoanTest
[ RUN      ] LoanTest.DefultConstructor
[       OK ] LoanTest.DefultConstructor (0 ms)
[ RUN      ] LoanTest.SettersGetters
[       OK ] LoanTest.SettersGetters (0 ms)
[ RUN      ] LoanTest.isValidTrue
[       OK ] LoanTest.isValidTrue (0 ms)
[ RUN      ] LoanTest.isValidFalseNegativeAmount
[       OK ] LoanTest.isValidFalseNegativeAmount (0 ms)
[ RUN      ] LoanTest.isValidFalseNegativeYears
[       OK ] LoanTest.isValidFalseNegativeYears (0 ms)
[ RUN      ] LoanTest.isValidTrueZeroInterestRate
[       OK ] LoanTest.isValidTrueZeroInterestRate (0 ms)
[ RUN      ] LoanTest.CalculateEMIZeroInterestRate
[       OK ] LoanTest.CalculateEMIZeroInterestRate (0 ms)
[ RUN      ] LoanTest.CalculateEMINonZeroInterestRate
[       OK ] LoanTest.CalculateEMINonZeroInterestRate (0 ms)
[ RUN      ] LoanTest.CalculateEMIHighInterestRate
[       OK ] LoanTest.CalculateEMIHighInterestRate (0 ms)
[ RUN      ] LoanTest.CalculateEMISmallLoanAmount
[       OK ] LoanTest.CalculateEMISmallLoanAmount (0 ms)
[ RUN      ] LoanTest.LoadConfigSuccess
[       OK ] LoanTest.LoadConfigSuccess (0 ms)
[ RUN      ] LoanTest.LoadConfigFileNotFound
[       OK ] LoanTest.LoadConfigFileNotFound (0 ms)
[ RUN      ] LoanTest.TotalInterestCalculation
[       OK ] LoanTest.TotalInterestCalculation (0 ms)
[----------] 13 tests from LoanTest (0 ms total)

[----------] Global test environment tear-down
[==========] 13 tests from 1 test suite ran. (0 ms total)
[  PASSED  ] 13 tests.
[ramzan@arch ~/legacy-calc-2009/build]$
```

---

## 📚 Generated documentation
To generate the documentation, run Doxygen from the root directory:
```bash
doxygen Doxyfile
```
This creates HTML documentation in `docs/html/index.html`.
Open it in a web browser to explore:
```bash
xdg-open docs/html/index.html  # Linux
open docs/html/index.html      # macOS
start docs/html/index.html     # Windows
```

The documentation includes:
- **Main Page** - Project overview from README
- **Classes** - Full `Loan` class documentation
- **Files** - Documentation for each source file
- **Class Diagrams** - Visual representation of class structure
- **Call Graphs** - Which functions call which
- **Caller Graphs** - Which functions are called by which
- **Source Code** - Syntax-highlighted browsable source

