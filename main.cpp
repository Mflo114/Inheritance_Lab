/*

Name: Marcos Flores
Date: 2/23/2026
Purpose: It runs the bank account program
Assignment: Lab Activities: Inheritance

*/


#include <iostream>
#include <vector>
#include <limits>
#include "BankAccount.h"

using namespace std;

// Helper function
double getValidatedAmount(const string& prompt) {
    double amount;
    while (true) {
        cout << prompt;
        if (cin >> amount) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return amount;
        } else {
            cout << "That's the wrong input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {


    vector<BankAccount*> accounts;

    int userInput;

    // Main menu
    do {
        cout << "--> Bank Account Management <--" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Deposit" << endl;
        cout << "3. Withdraw" << endl;
        cout << "4. Display All Accounts" << endl;
        cout << "5. Exit" << endl;
        cout << "Choose a number: ";
        cin >> userInput;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (userInput) {

        case 1: {


            BankAccount newAcc = BankAccount::createAccountFromInput();
            accounts.push_back(new BankAccount(newAcc));

            cout << "Account created successfully!" << endl;
            break;
        }

        case 2: {
            string accNum;
            cout << "Enter account number to deposit into: ";
            getline(cin, accNum);

            bool found = false;

            for (auto acc : accounts) {   // The pointer iteration
                if (acc->getAccountNumber() == accNum) {

                    double amount = getValidatedAmount("Enter deposit amount: ");

                    *acc += amount;   // dereference pointer

                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "Account not found!" << endl;

            break;
        }

        case 3: {
            string accNum;
            cout << "Enter account number to withdraw from: ";
            getline(cin, accNum);

            bool found = false;

            for (auto acc : accounts) {   // pointer iteration
                if (acc->getAccountNumber() == accNum) {

                    double amount = getValidatedAmount("Enter withdrawal amount: ");

                    acc->withdraw(amount);   // A polymorphic call

                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "Account not found!" << endl;

            break;
        }

        case 4:
            if (accounts.empty()) {
                cout << "No accounts to display." << endl;
            } else {
                for (auto acc : accounts) {   // pointer iteration
                    BankAccount::printAccount(*acc);   // dereference
                    cout << "----------------------" << endl;
                }
            }
            break;

        case 5:
            cout << "Quitting the program. See you later!" << endl;
            break;

        default:
            cout << "Wrong choice. Try again." << endl;
        }

    } while (userInput != 5);

    // It prevent memory leaks
    for (auto acc : accounts) {
        delete acc;
    }

    return 0;
}