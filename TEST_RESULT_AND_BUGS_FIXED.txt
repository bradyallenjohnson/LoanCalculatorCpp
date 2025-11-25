// Loan Calculator - test k results

// test case 1: home k loan calculation
// Inputs were: 
// Loan Amount were input by -a command: $300,000
// Interest Rate were input by -i command: 9% per year  
// Loan duration were set by -n command: 240 months (20 years)

// Expected Output:
// Monthly Payment around $2,698 - $2,700

// What i got:
// Monthly Payment: $2,698.89

// Status: PASS

// test case 2: car ki loan calculation  
// Inputs were:
// Loan Amount: $500,000
// Interest Rate: 8% per year
// Loan Term: 60 months (5 years)

// Expected Output:
// Monthly Payment around $10,100 - $10,150

// What i got Output:
// Monthly Payment: $10,136.73

// Status: PASS

// TEST CASE # 3: personal loan ki calculation
// Inputs were:
// Loan Amount: $100,000
// Interest Rate: 15% per year
// Loan Term: 36 months (3 years)

// Expected Output:
// Monthly Payment around $3,450 - $3,500

// What i got Output:
// Monthly Payment: $3,467.75

// Status: PASS


// Bugs Found and Fixed

// Bug 1: Header Files were missing.
// Problem: `CmdLineParser.h` file missing
// Solution: Created complete header file implementation

// Bug 2: Compilation Errors  
// Problem: `g++` couldn't find source files
// Solution: Used correct include paths and file structure

// Bug 3: Incorrect EMI Formula
// Problem: Original formula had calculation errors
// Solution: Implemented standard EMI formula: