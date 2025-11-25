/**
 * @class Loan
 * @brief Represents a loan and calculates EMI, total payment, and interest.
 *
 * Stores principal, annual interest, and tenure in months.
 */
class Loan {
public:
    /**
     * @brief Construct a new Loan object
     * @param principal Loan amount (must be positive)
     * @param annualInterestPercent Annual interest rate in percent
     * @param tenureMonths Total loan tenure in months
     */
    Loan(long double principal, long double annualInterestPercent, long long tenureMonths);

    /**
     * @brief Calculate monthly EMI
     * @return long double Monthly payment
     */
    long double monthlyEMI() const;

    /**
     * @brief Calculate total payment over entire tenure
     * @return long double Total amount paid
     */
    long double totalPayment() const;

    /**
     * @brief Calculate total interest paid over tenure
     * @return long double Interest amount
     */
    long double totalInterest() const;

    /**
     * @brief Validate principal
     * @param p Amount to validate
     * @return true if valid, false otherwise
     */
    static bool isValidPrincipal(long double p);

    static bool isValidInterest(long double i);
    static bool isValidTenure(long long n);

private:
    long double principal_;
    long double annualInterestPercent_;
    long long tenureMonths_;
};
