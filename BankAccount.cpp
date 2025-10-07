/**
 * Name: Julio Saab
 * Class:MCSCI-272
 * Date:10/2/25
 */
#include "BankAccount.h"
#include <limits>

// ===== Default Constructor =====
BankAccount::BankAccount()
        : accountNumber(new std::string("")), accountHolderName(new std::string("")), balance(0.0) {}

// ===== Parameterized Constructor =====
BankAccount::BankAccount(const std::string& number, const std::string& holder, double initialBalance)
        : accountNumber(new std::string(number)), accountHolderName(new std::string(holder)), balance(initialBalance) {}

// ===== Copy Constructor =====
BankAccount::BankAccount(const BankAccount& other)
        : accountNumber(new std::string(*other.accountNumber)),
          accountHolderName(new std::string(*other.accountHolderName)),
          balance(other.balance) {}

// ===== Copy Assignment Operator =====
BankAccount& BankAccount::operator=(const BankAccount& other) {
    if (this != &other) {
        *accountNumber = *other.accountNumber;
        *accountHolderName = *other.accountHolderName;
        balance = other.balance;
    }
    return *this;
}

// ===== Destructor =====
BankAccount::~BankAccount() {
    delete accountNumber;
    delete accountHolderName;
}

// ===== Operator Overloads =====

// Deposit
BankAccount& BankAccount::operator+=(double amount) {
    if (amount > 0) {
        balance += amount;
        std::cout << "Deposited $" << amount << " successfully.\n";
    } else {
        std::cout << "Deposit amount must be positive.\n";
    }
    return *this;
}

// Withdraw
BankAccount& BankAccount::operator-=(double amount) {
    if (amount <= 0) {
        std::cout << "Withdrawal amount must be positive.\n";
    } else if (amount > balance) {
        std::cout << "Insufficient funds! Current balance: $" << balance << "\n";
    } else {
        balance -= amount;
        std::cout << "Withdrew $" << amount << " successfully.\n";
    }
    return *this;
}

// Compare by account number
bool BankAccount::operator==(const BankAccount& other) const {
    return *accountNumber == *other.accountNumber;
}

// Compare by balance
bool BankAccount::operator<(const BankAccount& other) const {
    return balance < other.balance;
}

bool BankAccount::operator>(const BankAccount& other) const {
    return balance > other.balance;
}

// ===== Getters and Setters =====
std::string BankAccount::getAccountNumber() const { return *accountNumber; }
std::string BankAccount::getAccountHolderName() const { return *accountHolderName; }
double BankAccount::getBalance() const { return balance; }

void BankAccount::setAccountHolderName(const std::string& newName) {
    *accountHolderName = newName;
}

// ===== Static Utility Functions =====
void BankAccount::printAccount(const BankAccount& account) {
    std::cout << "\n--- Account Details ---\n";
    std::cout << "Account Number: " << *account.accountNumber << "\n";
    std::cout << "Account Holder: " << *account.accountHolderName << "\n";
    std::cout << "Balance: $" << account.balance << "\n";
}

BankAccount BankAccount::createAccountFromInput() {
    std::string number, name;
    double initialBalance;

    std::cout << "Enter account number: ";
    std::cin >> number;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter account holder name: ";
    std::getline(std::cin, name);

    std::cout << "Enter initial balance: ";
    std::cin >> initialBalance;

    return BankAccount(number, name, initialBalance);
}
