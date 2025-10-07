#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <iostream>
#include <string>

/**
 * Name: Julio Saab
 * Class:MCSCI-272
 * Date:10/2/25
 * @class BankAccount
 * @brief Represents a bank account with operator overloading and static utilities.
 */
class BankAccount {
private:
    std::string* accountNumber;     ///< Dynamically allocated account number
    std::string* accountHolderName; ///< Dynamically allocated account holder name
    double balance;                 ///< Current account balance

public:
    // ===== Constructors and Destructor (Rule of Three) =====

    BankAccount(); // Default constructor
    BankAccount(const std::string& number, const std::string& holder, double initialBalance);
    BankAccount(const BankAccount& other);            // Copy constructor
    BankAccount& operator=(const BankAccount& other); // Copy assignment operator
    ~BankAccount();                                   // Destructor

    // ===== Operator Overloads =====

    // Arithmetic assignment
    BankAccount& operator+=(double amount); // Deposit
    BankAccount& operator-=(double amount); // Withdraw

    // Comparison
    bool operator==(const BankAccount& other) const; // Compare by account number
    bool operator<(const BankAccount& other) const;  // Compare by balance
    bool operator>(const BankAccount& other) const;  // Compare by balance

    // ===== Accessors and Mutators =====
    std::string getAccountNumber() const;
    std::string getAccountHolderName() const;
    double getBalance() const;
    void setAccountHolderName(const std::string& newName);

    // ===== Static Utility Functions =====
    static void printAccount(const BankAccount& account);
    static BankAccount createAccountFromInput();
};

#endif // BANKACCOUNT_H