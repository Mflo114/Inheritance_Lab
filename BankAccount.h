/*

Name: Marcos Flores
Date: 2/23/2026
Purpose: This defines the BankAccount class structure
Assignment: Lab Activities: Inheritance

*/

#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <string>
using namespace std;

class BankAccount {
private:
    string accountNumber;
    string* accountHolderName;   // The Dynamic Rule of Three
    double balance;

protected:
    // This gives derived classes access to balance
    double& accessBalance() { return balance; }

public:
    BankAccount();
    BankAccount(string accNum, string accHolder, double bal);

    // The Rule of Three
    BankAccount(const BankAccount& other);
    BankAccount& operator=(const BankAccount& other);

    virtual ~BankAccount();   // A virtual destructor

    // Accessors setup
    string getAccountNumber() const;
    string getAccountHolderName() const;
    double getBalance() const;

    // The virtual withdraw for polymorphism
    virtual void withdraw(double amount);

    // Operator overloads
    BankAccount& operator+=(double amount);
    BankAccount& operator-=(double amount);

    // Comparisons
    bool operator==(const BankAccount& other) const;
    bool operator<(const BankAccount& other) const;
    bool operator>(const BankAccount& other) const;

    // Static utility functions
    static void printAccount(const BankAccount& account);
    static BankAccount createAccountFromInput();
};




// CheckingAccount (Inheritance)

class CheckingAccount : public BankAccount {
private:
    double transactionFee;

public:
    CheckingAccount(string accNum, string accHolder, double bal, double fee);
    void withdraw(double amount) override;
};




// SavingsAccount


class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(string accNum, string accHolder, double bal, double rate);
    void withdraw(double amount) override;
    void calculateInterest();
};

#endif