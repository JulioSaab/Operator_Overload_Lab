/**
 * Name: Julio Saab
 * Class:MCSCI-272
 * Date:10/2/25
 * @file main.cpp
 * @brief Demonstrates operator overloading and static functions in BankAccount.
 */

#include <iostream>
#include <vector>
#include <limits>
#include "BankAccount.h"

using namespace std;

void showMenu() {
    cout << "\n===== Operator Overload Bank System =====\n";
    cout << "1. Create New Account\n";
    cout << "2. View All Accounts\n";
    cout << "3. Deposit Funds (+= Operator)\n";
    cout << "4. Withdraw Funds (-= Operator)\n";
    cout << "5. Compare Two Accounts (==, <, >)\n";
    cout << "6. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    vector<BankAccount> accounts;
    int choice;

    do {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 1) {
            BankAccount newAcc = BankAccount::createAccountFromInput();
            accounts.push_back(newAcc);
            cout << "Account created successfully!\n";

        } else if (choice == 2) {
            if (accounts.empty()) {
                cout << "No accounts available.\n";
            } else {
                for (const auto& acc : accounts) {
                    BankAccount::printAccount(acc);
                }
            }

        } else if (choice == 3) {
            string num;
            double amount;
            cout << "Enter account number: ";
            cin >> num;

            bool found = false;
            for (auto& acc : accounts) {
                if (acc.getAccountNumber() == num) {
                    cout << "Enter deposit amount: ";
                    cin >> amount;
                    acc += amount;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Account not found.\n";

        } else if (choice == 4) {
            string num;
            double amount;
            cout << "Enter account number: ";
            cin >> num;

            bool found = false;
            for (auto& acc : accounts) {
                if (acc.getAccountNumber() == num) {
                    cout << "Enter withdrawal amount: ";
                    cin >> amount;
                    acc -= amount;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Account not found.\n";

        } else if (choice == 5) {
            if (accounts.size() < 2) {
                cout << "Need at least two accounts to compare.\n";
            } else {
                string num1, num2;
                cout << "Enter first account number: ";
                cin >> num1;
                cout << "Enter second account number: ";
                cin >> num2;

                BankAccount *a = nullptr, *b = nullptr;
                for (auto& acc : accounts) {
                    if (acc.getAccountNumber() == num1) a = &acc;
                    if (acc.getAccountNumber() == num2) b = &acc;
                }

                if (a && b) {
                    if (*a == *b)
                        cout << "Accounts have the SAME account number.\n";
                    else if (*a < *b)
                        cout << "First account has a LOWER balance.\n";
                    else if (*a > *b)
                        cout << "First account has a HIGHER balance.\n";
                    else
                        cout << "Accounts are different.\n";
                } else {
                    cout << "One or both accounts not found.\n";
                }
            }

        } else if (choice == 6) {
            cout << "Exiting program. Goodbye!\n";
        } else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}
