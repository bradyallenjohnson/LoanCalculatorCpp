/**
 * @file Loan.h
 * @brief Loan class and validation functions.
 */

/**
 * @class Loan
 * @brief Represents a loan and calculates monthly EMI.
 */
class Loan {
    long double principal;     /**< Principal amount of loan */
    long double interestRate;  /**< Annual interest rate in % */
    long long tenure;          /**< Tenure in months */
public:
    /**
     * @brief Construct a new Loan object
     * @param p Principal amount
     * @param r Annual interest rate
     * @param t Tenure in months
     */
    Loan(long double p, long double r, long long t);

    /**
     * @brief Calculate monthly EMI
     * @return Monthly EMI
     */
    long double monthlyEMI() const;

    /**
     * @brief Validate principal
     * @param p Principal
     * @return true if principal > 0
     */
    static bool isValidPrincipal(long double p);

    /**
     * @brief Validate interest rate
     * @param r Interest rate
     * @return true if interest rate >= 0
     */
    static bool isValidInterest(long double r);

    /**
     * @brief Validate tenure
     * @param t Tenure in months
     * @return true if tenure > 0
     */
    static bool isValidTenure(long long t);
};
